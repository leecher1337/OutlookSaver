#include "Sdk.h"
#include "ComUtils.h"
#include "Addin.h"
#include "AppEvents.h"
#include "OutlookUtils.h"
#include "DllMgr.h"
#include "MemMgr.h"

//  Outlook interface IDs
static const
IID DIID_ApplicationEvents = {
    0x0006304e, 
    0x0000, 0x0000,
    { 0xc0, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x46,
    }
};

const IID*
ApplicationEvents_GetIID(
    VOID
) {
    return &DIID_ApplicationEvents;
}

static
HRESULT
__stdcall
FAppEvents_QueryInterface(
    DApplicationEvents	*This,
    const IID           *riid, 
    void		        **ppv
) {
    //  check input object
    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_UNEXPECTED;
    }

    //  check output pointer validity
    _ASSERTE(ppv != NULL);	
    if(ppv == NULL) {
        return E_INVALIDARG;
    }
    *ppv = NULL;

    if(IID_IsEqual(riid, &IID_IUnknown)) {
        *ppv = (void *)((IUnknown *)This);
    }
    else if(IID_IsEqual(riid, &IID_IDispatch)) {
        *ppv = (void *)((IDispatch *)This);
    }
    else if(IID_IsEqual(riid, ApplicationEvents_GetIID())) {
        *ppv = (void *)((DApplicationEvents *)This);
    }

    if(*ppv != NULL) {
        IUnknown_AddRef((IUnknown *)(*ppv));
        return S_OK;
    }

    return E_NOINTERFACE;
}

static
ULONG
__stdcall
FAppEvents_AddRef(
    DApplicationEvents	*This
) {
    XAppEvents* pAppEvents = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    pAppEvents = IFace_GetStruct(XAppEvents, 
                             iAppEvents, 
                             This
                            );
    return ++pAppEvents->Ref;
}

static
ULONG
__stdcall
FAppEvents_Release(
    DApplicationEvents	*This
) {
    XAppEvents* pAppEvents = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    pAppEvents = IFace_GetStruct(XAppEvents, 
                             iAppEvents, 
                             This
                            );
    if(--pAppEvents->Ref == 0) {
        Allocator_FreeRef(&pAppEvents);
        return 0;
    }

    return pAppEvents->Ref;
}

static
HRESULT
__stdcall
FAppEvents_GetTypeInfoCount(
    DApplicationEvents	*This,
    UINT                *pctinfo
) {
    if(pctinfo != NULL) {
        *pctinfo = 0;
    }
    return S_OK;
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FAppEvents_GetTypeInfo(
    DApplicationEvents	*This,
    UINT                iTInfo,
    LCID                lcid,
    ITypeInfo           **ppTInfo
) {
    if(iTInfo != 0) {
        return DISP_E_BADINDEX;
    }
    if(ppTInfo != NULL) {
        *ppTInfo = NULL;
    }
    return TYPE_E_ELEMENTNOTFOUND;
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FAppEvents_GetIDsOfNames(
    DApplicationEvents	*This,
    REFIID              riid,
    LPOLESTR            *rgszNames,
    UINT                cNames,
    LCID                lcid,
    DISPID              *rgDispId
) {
    if(rgDispId != NULL) {
        UINT c;
        for(c = 0; c < cNames; c++) {
            rgDispId[c] = DISPID_UNKNOWN;
        }
    }

    return DISP_E_UNKNOWNNAME;
    UNREFERENCED_PARAMETER(riid);
    UNREFERENCED_PARAMETER(rgszNames);
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FAppEvents_Invoke(
    DApplicationEvents	*This,
    DISPID              dispIdMember,
    REFIID              riid,
    LCID                lcid,
    WORD                wFlags,
    DISPPARAMS          *pDispParams,
    VARIANT             *pVarResult,
    EXCEPINFO           *pExcepInfo,
    UINT                *puArgErr
) {
    XAppEvents* pAppEvents = NULL;

    if(This == NULL) {
        return E_NOTIMPL;
    }

    pAppEvents = IFace_GetStruct(XAppEvents, 
                                 iAppEvents, 
                                 This
                                );

    if(dispIdMember == DISPID_APPEVENTS_QUIT) {
        pAppEvents->OnQuit(pAppEvents);
    }

    return E_NOTIMPL;
    UNREFERENCED_PARAMETER(puArgErr);
    UNREFERENCED_PARAMETER(pExcepInfo);
    UNREFERENCED_PARAMETER(pVarResult);
    UNREFERENCED_PARAMETER(pDispParams);
    UNREFERENCED_PARAMETER(wFlags);
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(riid);
}


static
struct _DApplicationEventsVtbl
___ApplicationEventsVtbl = {
    &FAppEvents_QueryInterface,
    &FAppEvents_AddRef,
    &FAppEvents_Release,
    &FAppEvents_GetTypeInfoCount, 
    &FAppEvents_GetTypeInfo,
    &FAppEvents_GetIDsOfNames, 
    &FAppEvents_Invoke,
};

//  direct calls thru XAppEvents object
static
HRESULT
__stdcall
FXAppEvents_QueryInterface(
    XAppEvents          *pAppEvents,
    REFIID		        riid, 
    void		        **ppv
) {
    //  check input object
    _ASSERTE(pAppEvents != NULL);
    if(pAppEvents == NULL) {
        return E_UNEXPECTED;
    }

    return AppEvents_QueryInterface(&pAppEvents->iAppEvents, 
                                    riid, 
                                    ppv
                                   );
}

static
ULONG
__stdcall
FXAppEvents_AddRef(
    XAppEvents          *pAppEvents
) {
    //  check input object
    _ASSERTE(pAppEvents != NULL);
    if(pAppEvents == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    return AppEvents_AddRef(&pAppEvents->iAppEvents);
}

static
ULONG
__stdcall
FXAppEvents_Release(
    XAppEvents          *pAppEvents
) {
    //  check input object
    _ASSERTE(pAppEvents != NULL);
    if(pAppEvents == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    return AppEvents_Release(&pAppEvents->iAppEvents);
}

static
VOID
__stdcall
FXAppEvents_OnQuit(
    XAppEvents          *pAppEvents
) {
    //  check input object
    _ASSERTE(pAppEvents != NULL);
    if(pAppEvents == NULL) {
        return;
    }

    pAppEvents->pAddin->OnQuit(pAppEvents->pAddin);

    return;
}

HRESULT
NDAPI
XAppEvents_Create(
    XAddin          *pAddin, 
    XAppEvents      **ppAppEvents
) {
    XAppEvents *pAppEvents = NULL;

    _ASSERTE(ppAppEvents != NULL);	
    if(ppAppEvents == NULL) {
        return E_POINTER;
    }
    *ppAppEvents = NULL;

    Allocator_AllocRef(sizeof(XAppEvents), 
                       &pAppEvents
                      );
    if(pAppEvents == NULL) {
        return E_OUTOFMEMORY;
    }

    //  set vtable
    pAppEvents->iAppEvents.lpVtbl    = &___ApplicationEventsVtbl;

    pAppEvents->QueryInterface  = &FXAppEvents_QueryInterface;
    pAppEvents->AddRef          = &FXAppEvents_AddRef;
    pAppEvents->Release         = &FXAppEvents_Release;

    pAppEvents->OnQuit          = &FXAppEvents_OnQuit;

    //  initialize data members
    pAppEvents->Ref = 0;
    AppEvents_AddRef(&pAppEvents->iAppEvents);

    pAppEvents->CookieID = INVALID_ADVISE_COOKIE_ID;

    pAppEvents->pAddin = pAddin;

    *ppAppEvents = pAppEvents;
    return S_OK;
}

