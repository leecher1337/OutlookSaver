#include "Sdk.h"
#include "ComUtils.h"
#include "Factory.h"
#include "Addin.h"
#include "DllMgr.h"
#include "MemMgr.h"

static
HRESULT
__stdcall
FClassFactory_QueryInterface(
    IClassFactory	*This,
    const IID       *riid, 
    void			**ppv
) {
    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_UNEXPECTED;
    }

    _ASSERTE(ppv != NULL);	
    if(ppv == NULL) {
        return E_INVALIDARG;
    }
    *ppv = NULL;

    if(IID_IsEqual(riid, &IID_IUnknown)) {
        *ppv = (void *)((IUnknown *)This);
    }
    else if(IID_IsEqual(riid, &IID_IClassFactory)) {
        *ppv = (void *)((IClassFactory *)This);
    }

    if(*ppv != NULL) {
        IUnknown_AddRef((LPUNKNOWN)(*ppv));
        return S_OK;
    }

    return E_NOINTERFACE;
}

static
ULONG
__stdcall
FClassFactory_AddRef(
    IClassFactory	*This
) {
    XClassFactory* pCF = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    pCF = IFace_GetStruct(XClassFactory, 
                          iClassFactory, 
                          This
                         );
    _ASSERTE(pCF != NULL);
    if(pCF == NULL) {
        return 1;
    }

    return ++pCF->Ref;
}

static
ULONG
__stdcall
FClassFactory_Release(
    IClassFactory	*This
) {
    XClassFactory* pCF = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    //  get parent object
    pCF = IFace_GetStruct(XClassFactory, 
                          iClassFactory, 
                          This
                         );
    _ASSERTE(pCF != NULL);
    if(pCF == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    if(--pCF->Ref == 0) {
        Allocator_FreeRef(&pCF);
        return 0;
    }

    return pCF->Ref;
}

static
HRESULT
__stdcall
FClassFactory_CreateInstance(
    IClassFactory	*This,
    IUnknown        *punkOuter, 
    REFIID			riid, 
    void			**ppv
) {
    XAddin      *pAddin	    = NULL;
    HRESULT		hr			= S_OK;

    _ASSERTE(This != NULL);
    //  check input object
    if(This == NULL) {
        return E_UNEXPECTED;
    }

    //  check output pointer validity
    _ASSERTE(ppv != NULL);	
    if(ppv == NULL) {
        return E_INVALIDARG;
    }
    *ppv = NULL;

    //  check aggregate
    if(punkOuter != NULL) {
        return CLASS_E_NOAGGREGATION;
    }

    //  create the instance of the required object
    hr = XAddin_Create(&pAddin);
    if(FAILED(hr)) {
        return hr;
    }

    hr = pAddin->QueryInterface(pAddin, 
                                riid, 
                                ppv
                               );
    pAddin->Release(pAddin);

    return hr;
}

static
HRESULT
__stdcall
FClassFactory_LockServer(
    IClassFactory	*This,
    BOOL			fLock
) {
    HRESULT hr = E_FAIL;
    IUnknown* punkCF = NULL;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }
        hr = IClassFactory_QueryInterface(This, 
                                          &IID_IUnknown, 
                                          (void **)&punkCF
                                         );
        if(FAILED(hr)) {
            __leave;
        }
        hr = CoLockObjectExternal(punkCF, 
                                  fLock, 
                                  TRUE
                                 );
        if(FAILED(hr)) {
            __leave;
        }

        if(fLock) {
            DllMgr_AddLockRef(DllMgr_GetObject());
        }
        else {
            DllMgr_ReleaseLockRef(DllMgr_GetObject());
        }
    }
    __finally {
    }

    return hr;
}

static
struct IClassFactoryVtbl 
__IClassFactoryVtbl = {
    &FClassFactory_QueryInterface,
    &FClassFactory_AddRef,
    &FClassFactory_Release,
    &FClassFactory_CreateInstance,
    &FClassFactory_LockServer
};

HRESULT
NDAPI
XClassFactory_Create(
    struct XClassFactory** ppFactory
) {
    struct XClassFactory* pFactory = NULL;
    HRESULT hr = E_FAIL;

    __try {
        if(ppFactory == NULL) {
            hr = E_POINTER;
            __leave;
        }
        *ppFactory = NULL;

        Allocator_AllocRef(sizeof(XClassFactory), 
                           &pFactory
                          );
        if(pFactory == NULL) {
            hr = E_OUTOFMEMORY;
            __leave;
        }

        pFactory->iClassFactory.lpVtbl = &__IClassFactoryVtbl;
        pFactory->Ref = 0;

        IClassFactory_AddRef(&pFactory->iClassFactory);

        *ppFactory = pFactory;
        hr = S_OK;
    }
    __finally {
    }

    return hr;
}
