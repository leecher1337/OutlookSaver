#include "Sdk.h"
#include "ComUtils.h"
#include "Addin.h"
#include "ExplorersEvents.h"
#include "OutlookUtils.h"
#include "DllMgr.h"
#include "MemMgr.h"

//  Outlook interface IDs
static const
IID DIID_ExplorersEvents = {
    0x00063078, 
    0x0000, 0x0000,
    { 0xC0, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x46,
    }
};

const IID*
ExplorersEvents_GetIID(
    VOID
) {
    return &DIID_ExplorersEvents;
}

static
HRESULT
__stdcall
FExplorersEvents_QueryInterface(
    DExplorersEvents	*This,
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
    else if(IID_IsEqual(riid, ExplorersEvents_GetIID())) {
        *ppv = (void *)((DExplorersEvents *)This);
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
FExplorersEvents_AddRef(
    DExplorersEvents	*This
) {
    XExplorersEvents* pExplorersEvents = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    pExplorersEvents = IFace_GetStruct(XExplorersEvents, 
                             iExplorersEvents, 
                             This
                            );
    return ++pExplorersEvents->Ref;
}

static
ULONG
__stdcall
FExplorersEvents_Release(
    DExplorersEvents	*This
) {
    XExplorersEvents* pExplorersEvents = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    pExplorersEvents = IFace_GetStruct(XExplorersEvents, 
                             iExplorersEvents, 
                             This
                            );
    if(--pExplorersEvents->Ref == 0) {
        Allocator_FreeRef(&This);
        return 0;
    }

    return pExplorersEvents->Ref;
}

static
HRESULT
__stdcall
FExplorersEvents_GetTypeInfoCount(
    DExplorersEvents	*This,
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
FExplorersEvents_GetTypeInfo(
    DExplorersEvents	*This,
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
FExplorersEvents_GetIDsOfNames(
    DExplorersEvents	*This,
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
FExplorersEvents_Invoke(
    DExplorersEvents	*This,
    DISPID              dispIdMember,
    REFIID              riid,
    LCID                lcid,
    WORD                wFlags,
    DISPPARAMS          *pDispParams,
    VARIANT             *pVarResult,
    EXCEPINFO           *pExcepInfo,
    UINT                *puArgErr
) {
    XExplorersEvents* pExplorersEvents = NULL;

    if(This == NULL) {
        return E_NOTIMPL;
    }

    pExplorersEvents = IFace_GetStruct(XExplorersEvents, 
                                 iExplorersEvents, 
                                 This
                                );

    if(dispIdMember == DISPID_EXPLORERSEVENTS_NEWEXPLORER) {
        if(pDispParams != NULL) {
            if(pDispParams->cArgs == 1) {
                if(V_VT(&pDispParams->rgvarg[0]) == VT_DISPATCH) {
                    pExplorersEvents->OnNewExplorer(pExplorersEvents, 
                                                    V_DISPATCH(&pDispParams->rgvarg[0])
                                                   );
                }
            }
        }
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
struct _DExplorersEventsVtbl
___DExplorersEventsVtbl = {
    &FExplorersEvents_QueryInterface,
    &FExplorersEvents_AddRef,
    &FExplorersEvents_Release,
    &FExplorersEvents_GetTypeInfoCount, 
    &FExplorersEvents_GetTypeInfo,
    &FExplorersEvents_GetIDsOfNames, 
    &FExplorersEvents_Invoke,
};

//  direct calls thru XExplorersEvents object
static
HRESULT
__stdcall
FXExplorersEvents_QueryInterface(
    XExplorersEvents    *pExplorersEvents,
    REFIID		        riid, 
    void		        **ppv
) {
    //  check input object
    _ASSERTE(pExplorersEvents != NULL);
    if(pExplorersEvents == NULL) {
        return E_UNEXPECTED;
    }

    return ExplorersEvents_QueryInterface(&pExplorersEvents->iExplorersEvents, 
                                          riid,
                                          ppv
                                          );
}

static
ULONG
__stdcall
FXExplorersEvents_AddRef(
    XExplorersEvents    *pExplorersEvents
) {
    //  check input object
    _ASSERTE(pExplorersEvents != NULL);
    if(pExplorersEvents == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    return ExplorersEvents_AddRef(&pExplorersEvents->iExplorersEvents);
}

static
ULONG
__stdcall
FXExplorersEvents_Release(
    XExplorersEvents          *pExplorersEvents
) {
    //  check input object
    _ASSERTE(pExplorersEvents != NULL);
    if(pExplorersEvents == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    return ExplorersEvents_Release(&pExplorersEvents->iExplorersEvents);
}

static
VOID
__stdcall
FXExplorersEvents_OnNewExplorer(
    XExplorersEvents          *pExplorersEvents, 
    IDispatch                 *pNewExplorer
) {
    //  check input object
    _ASSERTE(pExplorersEvents != NULL);
    if(pExplorersEvents == NULL) {
        return;
    }

    pExplorersEvents->pAddin->OnNewExplorer(pExplorersEvents->pAddin, 
                                            pNewExplorer
                                            );

    return;
}

HRESULT
NDAPI
XExplorersEvents_Create(
    XAddin          *pAddin, 
    XExplorersEvents      **ppExplorersEvents
) {
    XExplorersEvents *pExplorersEvents = NULL;

    _ASSERTE(ppExplorersEvents != NULL);	
    if(ppExplorersEvents == NULL) {
        return E_POINTER;
    }
    *ppExplorersEvents = NULL;

    Allocator_AllocRef(sizeof(XExplorersEvents), 
                       &pExplorersEvents
                      );
    if(pExplorersEvents == NULL) {
        return E_OUTOFMEMORY;
    }

    //  set vtable
    pExplorersEvents->iExplorersEvents.lpVtbl    = &___DExplorersEventsVtbl;

    pExplorersEvents->QueryInterface  = &FXExplorersEvents_QueryInterface;
    pExplorersEvents->AddRef          = &FXExplorersEvents_AddRef;
    pExplorersEvents->Release         = &FXExplorersEvents_Release;

    pExplorersEvents->OnNewExplorer   = &FXExplorersEvents_OnNewExplorer;

    //  initialize data members
    pExplorersEvents->Ref = 0;
    ExplorersEvents_AddRef(&pExplorersEvents->iExplorersEvents);

    pExplorersEvents->CookieID = INVALID_ADVISE_COOKIE_ID;

    pExplorersEvents->pAddin = pAddin;

    *ppExplorersEvents = pExplorersEvents;
    return S_OK;
}

