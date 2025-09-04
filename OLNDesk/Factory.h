#ifndef Factory_H
#define Factory_H

    typedef struct XClassFactory XClassFactory;

    struct XClassFactory {
        IClassFactory   iClassFactory;

        //  data members
        ULONG	        Ref;
    };

    HRESULT
    NDAPI
    XClassFactory_Create(
        XClassFactory** ppFactory
    );

    //  macros
    #define ClassFactory_QueryInterface(pThis, riid, ppv) \
        ((((pThis)->lpVtbl)->QueryInterface)((pThis), (riid), (ppv)))
    #define ClassFactory_AddRef(pThis) \
        ((((pThis)->lpVtbl)->AddRef)(pThis))
    #define ClassFactory_Release(pThis) \
        ((((pThis)->lpVtbl)->Release)(pThis))
    #define ClassFactory_CreateInstance(pThis, punkOuter, riid, ppv) \
        ((((pThis)->lpVtbl)->CreateInstance)((pThis), (punkOuter), (riid), (ppv)))
    #define ClassFactory_LockServer(pThis, fLock) \
        ((((pThis)->lpVtbl)->LockServer)((pThis), (fLock)))

#endif  //  Factory_H
