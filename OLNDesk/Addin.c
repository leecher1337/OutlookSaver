#include "Sdk.h"
#include "ComUtils.h"
#include "DbgTrace.h"
#include "Addin.h"
#include "OutlookUtils.h"
#include "VariantUtils.h"
#include "StrUtils.h"
#include "DllMgr.h"
#include "MemMgr.h"
#include "StringMgr.h"
#include "RcUtils.h"

static const 
CLSID
IID_IAddin = { 
    0x25d1aa4b,
    0x59cc, 0x4fbc,
    { 0x85, 0xc4, 0xc4, 0x3d,
      0x0f, 0x79, 0xb0, 0x03
    } 
};

//
//  _IDTExtensibility2
//
static
HRESULT
__stdcall
FAddin_QueryInterface(
    _IDTExtensibility2	*This,
    const IID           *riid, 
    void		        **ppv
) {
    XAddin* pAddin = NULL;

    DTrace1(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->QueryInterface riid=%s", 
            IID_String(riid)
           );

    //  check input object
    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_UNEXPECTED;
    }

    pAddin = IFace_GetStruct(XAddin, 
                             iAddin, 
                             This
                            );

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
    else if(IID_IsEqual(riid, _IDTExtensibility2_GetIID())) {
        *ppv = (void *)((_IDTExtensibility2*)This);
    }
    else if(IID_IsEqual(riid, &IID_IAddin)) {
        *ppv = (void *)((_IDTExtensibility2*)This);
    }
    else if(IID_IsEqual(riid, IRibbonExtensibility_GetIID())) {
        *ppv = (void *)(&pAddin->iRibbonX);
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
FAddin_AddRef(
    _IDTExtensibility2	*This
) {
    XAddin* pAddin = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    pAddin = IFace_GetStruct(XAddin, 
                             iAddin, 
                             This
                            );
    DTrace1(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->AddRef pAddin->Ref=%ld", 
            pAddin->Ref + 1
           );
    return ++pAddin->Ref;
}

static
ULONG
__stdcall
FAddin_Release(
    _IDTExtensibility2	*This
) {
    XAddin* pAddin = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    pAddin = IFace_GetStruct(XAddin, 
                             iAddin, 
                             This
                            );
    DTrace1(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->Release pAddin->Ref=%ld", 
            pAddin->Ref - 1
           );
    if(--pAddin->Ref == 0) {
        if(pAddin->RibbonUI != NULL) {
            pAddin->RibbonUI->lpVtbl->Release(pAddin->RibbonUI);
            pAddin->RibbonUI = NULL;
        }

        if(pAddin->InspectorsEvents != NULL) {
            pAddin->InspectorsEvents->Release(pAddin->InspectorsEvents);
            pAddin->InspectorsEvents = NULL;
        }

        if(pAddin->ExplorersEvents != NULL) {
            pAddin->ExplorersEvents->Release(pAddin->ExplorersEvents);
            pAddin->ExplorersEvents = NULL;
        }

        if(pAddin->AppEvents != NULL) {
            pAddin->AppEvents->Release(pAddin->AppEvents);
            pAddin->AppEvents = NULL;
        }

        Allocator_FreeRef(&This);
        return 0;
    }

    return pAddin->Ref;
}

static
HRESULT
__stdcall
FAddin_GetTypeInfoCount(
    _IDTExtensibility2	*This,
    UINT                *pctinfo
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->GetTypeInfoCount"
           );

    if(pctinfo != NULL) {
        *pctinfo = 0;
    }
    return S_OK;
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FAddin_GetTypeInfo(
    _IDTExtensibility2	*This,
    UINT                iTInfo,
    LCID                lcid,
    ITypeInfo           **ppTInfo
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->GetTypeInfo"
           );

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
FAddin_GetIDsOfNames(
    _IDTExtensibility2	*This,
    REFIID              riid,
    LPOLESTR            *rgszNames,
    UINT                cNames,
    LCID                lcid,
    DISPID              *rgDispId
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->GetIDsOfNames"
           );

    if(rgDispId != NULL) {
        UINT c;
        for(c = 0; c < cNames; c++) {
            rgDispId[c] = DISPID_UNKNOWN;
        }
    }

    return DISP_E_UNKNOWNNAME;
    UNREFERENCED_PARAMETER(riid);
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(This);
    UNREFERENCED_PARAMETER(rgszNames);
}

static
HRESULT
__stdcall
FAddin_Invoke(
    _IDTExtensibility2	*This,
    DISPID              dispIdMember,
    REFIID              riid,
    LCID                lcid,
    WORD                wFlags,
    DISPPARAMS          *pDispParams,
    VARIANT             *pVarResult,
    EXCEPINFO           *pExcepInfo,
    UINT                *puArgErr
) {
    XAddin* pAddin = NULL;

    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->Invoke"
           );

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_NOTIMPL;
    }

    pAddin = IFace_GetStruct(XAddin, 
                             iAddin, 
                             This
                            );

    _ASSERTE(pAddin->ThreadID == GetCurrentThreadId());

    return E_NOTIMPL;
    UNREFERENCED_PARAMETER(puArgErr);
    UNREFERENCED_PARAMETER(pExcepInfo);
    UNREFERENCED_PARAMETER(pVarResult);
    UNREFERENCED_PARAMETER(wFlags);
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(riid);
    UNREFERENCED_PARAMETER(pDispParams);
    UNREFERENCED_PARAMETER(dispIdMember);
}

static
HRESULT
__stdcall
FAddin_OnConnection(
    _IDTExtensibility2	*This,
    IDispatch           *Application, 
    ext_ConnectMode     ConnectMode,
    IDispatch           *AddInInst,
    SAFEARRAY           **custom
) {
    XAddin      *pAddin         = NULL;
    
    BOOL        FastShutdown    = FALSE;
    LONG        MajorVersion    = OUTLOOK_MAJOR_VERSION_UNKNOWN;

    IDispatch   *pdispAddin     = NULL;
    HRESULT     hr              = S_FALSE;

    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->OnConnection"
           );

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            __leave;
        }
        pAddin = IFace_GetStruct(XAddin, iAddin, This);
        if(pAddin == NULL) {
            __leave;
        }

        //  thread where addin was created
        pAddin->ThreadID = GetCurrentThreadId();

        //  marshal addin's IUnknown in stream
        hr = IDTExtensibility2_QueryInterface(This, 
                                              &IID_IDispatch, 
                                              (void **)&pdispAddin
                                             );
        if(pdispAddin != NULL) {
            hr = CreateStreamOnHGlobal(NULL, TRUE, &pAddin->pstmAddin);
            if(pAddin->pstmAddin != NULL) {
                hr = CoMarshalInterface(pAddin->pstmAddin, 
                                        &IID_IDispatch, 
                                        (IUnknown *)pdispAddin, 
                                        MSHCTX_INPROC, 
                                        NULL, 
                                        MSHLFLAGS_TABLESTRONG
                                       );
                if(FAILED(hr)) {
                    // IStream_Release(pAddin->pstmAddin);
                    // pAddin->pstmAddin = NULL;
                    IFace_ReleaseRef(&pAddin->pstmAddin);
                }
                else {
                    LARGE_INTEGER li = {0};

                    hr = IStream_Seek(pAddin->pstmAddin, 
                                      li, 
                                      STREAM_SEEK_SET, 
                                      NULL
                                     );
                    pAddin->MTAAvailable = TRUE;
                }
            }

            IDispatch_Release(pdispAddin);
        }

        //  store connect mode
        pAddin->ConnectMode = ConnectMode;

        //  read major version
        if(Outlook_ReadMajorVersion(Application)) {
            if(Outlook_GetMajorVersion(&MajorVersion)) {
                pAddin->MajorVersion = MajorVersion;
            }
        }

        //  read addin fast shutdown behavior (depends on major version)
        if(Outlook_ReadAddinFastShutdownBehavior(Application)) {
            if(Outlook_GetAddinFastShutdown(&FastShutdown)) {
                pAddin->FastShutdown = FastShutdown;
            }
        }

        //  store Application object
        hr = IDispatch_QueryInterface(Application, 
                                      &IID_IDispatch, 
                                      (void **)&pAddin->Application
                                     );
        DllMgr_AddExtObjRef(DllMgr_GetObject(), 
                            pAddin->Application
                           );

        //  advise Application events
        {
            IConnectionPointContainer   *pCPC       = NULL;
            IConnectionPoint            *pCP        = NULL;
            DApplicationEvents          *pEvents    = NULL;
            DWORD                       CookieID    = INVALID_ADVISE_COOKIE_ID;
            IUnknown                    *punkEvents = NULL;

            __try {
                if(pAddin->Application == NULL) {
                    __leave;
                }

                hr = XAppEvents_Create(pAddin, &pAddin->AppEvents);
                if(FAILED(hr)) {
                    __leave;
                }
                hr = pAddin->AppEvents->QueryInterface(pAddin->AppEvents, 
                                                       ApplicationEvents_GetIID(), 
                                                       (void **)&pEvents
                                                      );
                if(pEvents == NULL) {
                    __leave;
                }

                hr = IDispatch_QueryInterface(pAddin->Application, 
                                              &IID_IConnectionPointContainer, 
                                              (void **)&pCPC
                                             );
                if(pCPC == NULL) {
                    __leave;
                }

                hr = IConnectionPointContainer_FindConnectionPoint(pCPC, 
                                                                   ApplicationEvents_GetIID(), 
                                                                   &pCP
                                                                  );
                if(pCP == NULL) {
                    __leave;
                }

                //  QI for addin IUnknown and Advise.
                hr = AppEvents_QueryInterface(pEvents, 
                                              &IID_IUnknown, 
                                              (void **)&punkEvents
                                             );
                if(punkEvents == NULL) {
                    __leave;
                }

                hr = IConnectionPoint_Advise(pCP, punkEvents, &CookieID);
                if(FAILED(hr)) {
                    __leave;
                }

                //pAddin->AppEventsCookieID = CookieID;
                pAddin->AppEvents->CookieID = CookieID;
            }
            __finally {
                if(pEvents != NULL) {
                    AppEvents_Release(pEvents);
                }
                if(punkEvents != NULL) {
                    IUnknown_Release(punkEvents);
                }
                if(pCP != NULL) {
                    IConnectionPoint_Release(pCP);
                }
                if(pCPC != NULL) {
                    IConnectionPointContainer_Release(pCPC);
                }
            }
        }

        //  store Explorers object
        hr = Outlook_GetProp_IDispatch(pAddin->Application, 
                                       L"Explorers", 
                                       &pAddin->Explorers
                                      );
        DllMgr_AddExtObjRef(DllMgr_GetObject(), 
                            pAddin->Explorers
                           );

        //  advise Explorers events
        if(pAddin->Explorers != NULL) {

            IConnectionPointContainer   *pCPC       = NULL;
            IConnectionPoint            *pCP        = NULL;
            DApplicationEvents          *pEvents    = NULL;
            DWORD                       CookieID    = INVALID_ADVISE_COOKIE_ID;
            IUnknown                    *punkEvents = NULL;

            __try {
                if(pAddin->Explorers == NULL) {
                    __leave;
                }

                hr = XExplorersEvents_Create(pAddin, 
                                             &pAddin->ExplorersEvents
                                            );
                if(FAILED(hr)) {
                    __leave;
                }
                hr = pAddin->ExplorersEvents->QueryInterface(pAddin->ExplorersEvents, 
                                                             ExplorersEvents_GetIID(), 
                                                             (void **)&pEvents
                                                            );
                if(pEvents == NULL) {
                    __leave;
                }

                hr = IDispatch_QueryInterface(pAddin->Explorers, 
                                              &IID_IConnectionPointContainer, 
                                              (void **)&pCPC
                                             );
                if(pCPC == NULL) {
                    __leave;
                }

                hr = IConnectionPointContainer_FindConnectionPoint(pCPC, 
                                                                   ExplorersEvents_GetIID(), 
                                                                   &pCP
                                                                  );
                if(pCP == NULL) {
                    __leave;
                }

                //  QI for addin IUnknown and Advise.
                hr = ExplorersEvents_QueryInterface(pEvents, 
                                                    &IID_IUnknown, 
                                                    (void **)&punkEvents
                                                   );
                if(punkEvents == NULL) {
                    __leave;
                }

                hr = IConnectionPoint_Advise(pCP, 
                                             punkEvents, 
                                             &CookieID
                                            );
                if(FAILED(hr)) {
                    __leave;
                }

                pAddin->ExplorersEvents->CookieID = CookieID;
            }
            __finally {
                if(pEvents != NULL) {
                    ExplorersEvents_Release(pEvents);
                }
                if(punkEvents != NULL) {
                    IUnknown_Release(punkEvents);
                }
                if(pCP != NULL) {
                    IConnectionPoint_Release(pCP);
                }
                if(pCPC != NULL) {
                    IConnectionPointContainer_Release(pCPC);
                }
            }
        }

        //  store Inspectors object
        hr = Outlook_GetProp_IDispatch(pAddin->Application, 
                                        L"Inspectors", 
                                        &pAddin->Inspectors
                                        );
        DllMgr_AddExtObjRef(DllMgr_GetObject(), 
                            pAddin->Inspectors
                           );

        //  advise Inspectors events
        if(pAddin->Inspectors != NULL) {

            IConnectionPointContainer   *pCPC       = NULL;
            IConnectionPoint            *pCP        = NULL;
            DApplicationEvents          *pEvents    = NULL;
            DWORD                       CookieID    = INVALID_ADVISE_COOKIE_ID;
            IUnknown                    *punkEvents = NULL;

            __try {
                if(pAddin->Inspectors == NULL) {
                    __leave;
                }

                hr = XInspectorsEvents_Create(pAddin, 
                                              &pAddin->InspectorsEvents
                                             );
                if(FAILED(hr)) {
                    __leave;
                }
                hr = pAddin->InspectorsEvents->QueryInterface(pAddin->InspectorsEvents, 
                                                              InspectorsEvents_GetIID(), 
                                                              (void **)&pEvents
                                                             );
                if(pEvents == NULL) {
                    __leave;
                }

                hr = IDispatch_QueryInterface(pAddin->Inspectors, 
                                              &IID_IConnectionPointContainer, 
                                              (void **)&pCPC
                                             );
                if(pCPC == NULL) {
                    __leave;
                }

                hr = IConnectionPointContainer_FindConnectionPoint(pCPC, 
                                                                   InspectorsEvents_GetIID(), 
                                                                   &pCP
                                                                  );
                if(pCP == NULL) {
                    __leave;
                }

                //  QI for addin IUnknown and Advise.
                hr = InspectorsEvents_QueryInterface(pEvents, 
                                                     &IID_IUnknown, 
                                                     (void **)&punkEvents
                                                    );
                if(punkEvents == NULL) {
                    __leave;
                }

                hr = IConnectionPoint_Advise(pCP, 
                                             punkEvents, 
                                             &CookieID
                                            );
                if(FAILED(hr)) {
                    __leave;
                }

                pAddin->InspectorsEvents->CookieID = CookieID;
            }
            __finally {
                if(pEvents != NULL) {
                    InspectorsEvents_Release(pEvents);
                }
                if(punkEvents != NULL) {
                    IUnknown_Release(punkEvents);
                }
                if(pCP != NULL) {
                    IConnectionPoint_Release(pCP);
                }
                if(pCPC != NULL) {
                    IConnectionPointContainer_Release(pCPC);
                }
            }
        }

    }
    __finally {
    }

    return S_OK;

    UNREFERENCED_PARAMETER(custom);
    UNREFERENCED_PARAMETER(AddInInst);
    UNREFERENCED_PARAMETER(ConnectMode);
}

static
HRESULT
__stdcall
FAddin_OnDisconnection(
    _IDTExtensibility2	*This,
    ext_DisconnectMode  RemoveMode, 
    SAFEARRAY           **custom
) {
    XAddin                  *pAddin     = NULL;

    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->OnDisconnection"
           );

    pAddin = IFace_GetStruct(XAddin, 
                             iAddin, 
                             This
                            );
    
    //  mark it as unaccesable from other threads (too soon?)
    pAddin->MTAAvailable = FALSE;

    //  release it
    if(pAddin->pstmAddin) {
        CoReleaseMarshalData(pAddin->pstmAddin);

        // IStream_Release(pAddin->pstmAddin);
        // pAddin->pstmAddin = NULL;
        IFace_ReleaseRef(&pAddin->pstmAddin);
    }

    //  cleanup Outlook 
    Outlook_Cleanup();

    if(pAddin->Inspectors != NULL) {
        //IDispatch_Release(pAddin->Inspectors);
        //pAddin->Inspectors = NULL;
        IFace_ReleaseRef(&pAddin->Inspectors);

        DllMgr_ReleaseExtObjRef(DllMgr_GetObject());
    }

    if(pAddin->Explorers != NULL) {
        // IDispatch_Release(pAddin->Explorers);
        // pAddin->Explorers = NULL;
        IFace_ReleaseRef(&pAddin->Explorers);

        DllMgr_ReleaseExtObjRef(DllMgr_GetObject());
    }

    if(pAddin->Application != NULL) {
        //IDispatch_Release(pAddin->Application);
        //pAddin->Application = NULL;
        IFace_ReleaseRef(&pAddin->Application);

        DllMgr_ReleaseExtObjRef(DllMgr_GetObject());
    }

    return S_OK;

    UNREFERENCED_PARAMETER(custom);
    UNREFERENCED_PARAMETER(RemoveMode);
}

static
HRESULT
__stdcall
FAddin_OnAddInsUpdate(
    _IDTExtensibility2	*This, 
    SAFEARRAY           **custom
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->OnAddInsUpdate"
           );

    return S_OK;
    UNREFERENCED_PARAMETER(custom);
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FAddin_OnStartupComplete(
    _IDTExtensibility2	*This, 
    SAFEARRAY           **custom
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->OnStartupComplete"
           );

    return S_OK;
    UNREFERENCED_PARAMETER(custom);
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FAddin_OnBeginShutdown(
    _IDTExtensibility2	*This, 
    SAFEARRAY           **custom
) {
    XAddin  *pAddin = NULL;
    HRESULT hr      = S_FALSE;

    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/_IDTExtensibility2->OnBeginShutdown"
           );

    pAddin = IFace_GetStruct(XAddin, 
                             iAddin, 
                             This
                            );

    //  unadvise Inspectors events
	if(pAddin->Inspectors != NULL) {
		hr = Outlook_Unadvise(pAddin->Inspectors, 
							  InspectorsEvents_GetIID(), 
							  &pAddin->InspectorsEvents->CookieID
							 );
		_ASSERTE(SUCCEEDED(hr));
	}

    //  unadvise Explorers events
	if(pAddin->Explorers != NULL) {
		hr = Outlook_Unadvise(pAddin->Explorers, 
							  ExplorersEvents_GetIID(), 
							  &pAddin->ExplorersEvents->CookieID
							 );
		_ASSERTE(SUCCEEDED(hr));
	}

    //  unadvise Application events
	if(pAddin->Application != NULL) {
		hr = Outlook_Unadvise(pAddin->Application, 
							  ApplicationEvents_GetIID(), 
							  &pAddin->AppEvents->CookieID
							 );
		_ASSERTE(SUCCEEDED(hr));
	}

    return S_OK;
    UNREFERENCED_PARAMETER(custom);
    UNREFERENCED_PARAMETER(This);
}

static
struct _IDTExtensibility2Vtbl
___IDTExtensibility2Vtbl = {
    &FAddin_QueryInterface,
    &FAddin_AddRef,
    &FAddin_Release,
    &FAddin_GetTypeInfoCount, 
    &FAddin_GetTypeInfo,
    &FAddin_GetIDsOfNames, 
    &FAddin_Invoke,
    &FAddin_OnConnection,
    &FAddin_OnDisconnection,
    &FAddin_OnAddInsUpdate,
    &FAddin_OnStartupComplete,
    &FAddin_OnBeginShutdown,
};

//
//  IRibbonExtensibility
//
static
HRESULT
__stdcall
FRibbonExtensibility_QueryInterface(
    IRibbonExtensibility    *This,
    const IID               *riid, 
    void		            **ppv
) {
    XAddin* pAddin = NULL;

    DTrace1(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->QueryInterface riid=%s", 
            IID_String(riid)
           );

    //  check input object
    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_UNEXPECTED;
    }

    pAddin = IFace_GetStruct(XAddin, 
                             iRibbonX, 
                             This
                            );

    //  check output pointer validity
    _ASSERTE(ppv != NULL);	
    if(ppv == NULL) {
        return E_INVALIDARG;
    }
    *ppv = NULL;

    if(IID_IsEqual(riid, &IID_IUnknown)) {
        *ppv = (void *)((IUnknown *)This);
    }
    else if(IID_IsEqual(riid, &IID_IDispatch)
         || IID_IsEqual(riid, IRibbonExtensibility_GetIID())
    ) {
        *ppv = (void *)(&pAddin->iRibbonX);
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
FRibbonExtensibility_AddRef(
    IRibbonExtensibility    *This
) {
    XAddin* pAddin = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_AddObjRef(DllMgr_GetObject());

    pAddin = IFace_GetStruct(XAddin, 
                             iRibbonX, 
                             This
                            );
    DTrace1(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->AddRef pAddin->Ref=%ld", 
            pAddin->Ref + 1
           );
    return ++pAddin->Ref;
}

static
ULONG
__stdcall
FRibbonExtensibility_Release(
    IRibbonExtensibility    *This
) {
    XAddin* pAddin = NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return 1;
    }

    DllMgr_ReleaseObjRef(DllMgr_GetObject());

    pAddin = IFace_GetStruct(XAddin, 
                             iRibbonX, 
                             This
                            );
    DTrace1(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->Release pAddin->Ref=%ld", 
            pAddin->Ref - 1
           );
    if(--pAddin->Ref == 0) {
        if(pAddin->InspectorsEvents != NULL) {
            pAddin->InspectorsEvents->Release(pAddin->InspectorsEvents);
            pAddin->InspectorsEvents = NULL;
        }

        if(pAddin->ExplorersEvents != NULL) {
            pAddin->ExplorersEvents->Release(pAddin->ExplorersEvents);
            pAddin->ExplorersEvents = NULL;
        }

        if(pAddin->AppEvents != NULL) {
            pAddin->AppEvents->Release(pAddin->AppEvents);
            pAddin->AppEvents = NULL;
        }

        Allocator_FreeRef(&This);
        return 0;
    }

    return pAddin->Ref;
}

static
HRESULT
__stdcall
FRibbonExtensibility_GetTypeInfoCount(
    IRibbonExtensibility    *This,
    UINT                    *pctinfo
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->GetTypeInfoCount"
           );

    if(pctinfo != NULL) {
        *pctinfo = 0;
    }
    return S_OK;
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FRibbonExtensibility_GetTypeInfo(
    IRibbonExtensibility    *This,
    UINT                    iTInfo,
    LCID                    lcid,
    ITypeInfo               **ppTInfo
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->GetTypeInfo"
           );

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
FRibbonExtensibility_GetIDsOfNames(
    IRibbonExtensibility    *This,
    REFIID                  riid,
    LPOLESTR                *rgszNames,
    UINT                    cNames,
    LCID                    lcid,
    DISPID                  *rgDispId
) {
    /*DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->GetIDsOfNames"
           );*/

    if(rgDispId != NULL) {
        UINT c;
        for(c = 0; c < cNames; c++) {
            rgDispId[c] = DISPID_UNKNOWN;

            //  ribbon methods
            if(wcscmp(rgszNames[c], L"OnLoad") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONLOAD;
            }
            else if(wcscmp(rgszNames[c], L"OnGetVisible") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETVISIBLE;
            }
            else if(wcscmp(rgszNames[c], L"OnGetLabel") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETLABEL;
            }
            else if(wcscmp(rgszNames[c], L"OnGetSize") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETSIZE;
            }
            else if(wcscmp(rgszNames[c], L"OnGetScreentip") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETSCREENTIP;
            }
            else if(wcscmp(rgszNames[c], L"OnGetSupertip") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETSUPERTIP;
            }
            else if(wcscmp(rgszNames[c], L"OnGetImageMso") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETIMAGEMSO;
            }
            else if(wcscmp(rgszNames[c], L"OnGetImage") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETIMAGE;
            }
            else if(wcscmp(rgszNames[c], L"OnGetEnabled") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETENABLED;
            }
            else if(wcscmp(rgszNames[c], L"OnGetPressed") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETPRESSED;
            }
            else if(wcscmp(rgszNames[c], L"OnAction") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONACTION;
            }
            else if(wcscmp(rgszNames[c], L"OnGetText") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONGETTEXT;
            }
            else if(wcscmp(rgszNames[c], L"OnChange") == 0) {
                rgDispId[c] = DISPID_RIBBONCALLBACK_ONCHANGE;
            }
        }
    }

    return S_OK;
    UNREFERENCED_PARAMETER(riid);
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
__stdcall
FRibbonExtensibility_Invoke(
    IRibbonExtensibility    *This,
    DISPID                  dispIdMember,
    REFIID                  riid,
    LCID                    lcid,
    WORD                    wFlags,
    DISPPARAMS              *pDispParams,
    VARIANT                 *pVarResult,
    EXCEPINFO               *pExcepInfo,
    UINT                    *puArgErr
) {
    XAddin* pAddin = NULL;

    /*DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->Invoke"
           );*/

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_NOTIMPL;
    }

    pAddin = IFace_GetStruct(XAddin, 
                             iRibbonX, 
                             This
                            );

    _ASSERTE(pAddin->ThreadID == GetCurrentThreadId());
       
    switch(dispIdMember) {

        //  HRESULT OnLoad([in] IRibbonUI *pRibbon)
        case DISPID_RIBBONCALLBACK_ONLOAD:
            if(pDispParams != NULL
            && pDispParams->cArgs == 1
            && (V_VT(&pDispParams->rgvarg[0]) == VT_DISPATCH)
            ) {             
                return pAddin->OnLoad(pAddin, 
                                      V_DISPATCH(&pDispParams->rgvarg[0])
                                     );
            }
            break;

        case DISPID_RIBBONCALLBACK_ONGETVISIBLE:
        case DISPID_RIBBONCALLBACK_ONGETLABEL:
        case DISPID_RIBBONCALLBACK_ONGETSIZE:
        case DISPID_RIBBONCALLBACK_ONGETSCREENTIP:
        case DISPID_RIBBONCALLBACK_ONGETSUPERTIP:
        case DISPID_RIBBONCALLBACK_ONGETIMAGEMSO:
        case DISPID_RIBBONCALLBACK_ONGETIMAGE:
        case DISPID_RIBBONCALLBACK_ONGETENABLED:
        case DISPID_RIBBONCALLBACK_ONGETPRESSED:
        case DISPID_RIBBONCALLBACK_ONGETTEXT:
            if(pDispParams != NULL
            && pDispParams->cArgs == 1
            && V_VT(&pDispParams->rgvarg[0]) == VT_DISPATCH
            && pVarResult != NULL
            ) {
                return pAddin->GetControlProperty(pAddin, 
                                                  V_DISPATCH(&pDispParams->rgvarg[0]), 
                                                  dispIdMember, 
                                                  pVarResult
                                                 );
            }
            break;

        //  HRESULT OnAction([in] IRibbonControl *pControl)
        //  or (toggle)
        //  HRESULT OnAction([in] IRibbonControl *pControl, [in] VARIANT_BOOL isPressed)
        //  for now we handle toggle button as normal button
        case DISPID_RIBBONCALLBACK_ONACTION:
            if(pDispParams != NULL) {

                if(pDispParams->cArgs == 1
                && (V_VT(&pDispParams->rgvarg[0]) == VT_DISPATCH)
                ) {             
                    return pAddin->Action(pAddin, 
                                          V_DISPATCH(&pDispParams->rgvarg[0])
                                         );
                }
                else if(pDispParams->cArgs == 2
                && (V_VT(&pDispParams->rgvarg[1]) == VT_DISPATCH)
                && (V_VT(&pDispParams->rgvarg[0]) == VT_BOOL)
                ) {             
                    return pAddin->Action2(pAddin, 
                                           V_DISPATCH(&pDispParams->rgvarg[1]), 
                                           V_BOOL(&pDispParams->rgvarg[0]) == VARIANT_TRUE
                                          );
                }
            }
            break;

        //  HRESULT OnChange([in] IRibbonControl *pControl, [in] BSTR text) BSTR* ??
        //  for now we handle toggle button as normal button
        case DISPID_RIBBONCALLBACK_ONCHANGE:
            if(pDispParams != NULL) {

                if(pDispParams->cArgs == 2
                && (V_VT(&pDispParams->rgvarg[1]) == VT_DISPATCH)
                && (V_VT(&pDispParams->rgvarg[0]) == VT_BSTR)
                ) {             
                    return pAddin->OnChange(pAddin, 
                                          V_DISPATCH(&pDispParams->rgvarg[1]), 
                                          V_BSTR(&pDispParams->rgvarg[0])
                                         );
                }
            }
            break;

        default:
            break;
    }
    
    return E_NOTIMPL;

    UNREFERENCED_PARAMETER(puArgErr);
    UNREFERENCED_PARAMETER(pExcepInfo);
    UNREFERENCED_PARAMETER(wFlags);
    UNREFERENCED_PARAMETER(lcid);
    UNREFERENCED_PARAMETER(riid);
}

static
HRESULT
__stdcall
FRibbonExtensibility_GetCustomUI(
    IRibbonExtensibility    *This,
    BSTR                    RibbonID, 
    BSTR                    *RibbonXml
) {
    XAddin* pAddin = NULL;

    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->GetCustomUI"
           );

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_POINTER;
    }
    if(RibbonXml == NULL) {
        return E_POINTER;
    }

    pAddin = IFace_GetStruct(XAddin, 
                             iRibbonX, 
                             This
                            );

    return pAddin->GetCustomUI(pAddin, 
                               RibbonID, 
                               RibbonXml
                              );
}

static
struct IRibbonExtensibilityVtbl
__IRibbonExtensibilityVtbl = {
    &FRibbonExtensibility_QueryInterface,
    &FRibbonExtensibility_AddRef,
    &FRibbonExtensibility_Release,
    &FRibbonExtensibility_GetTypeInfoCount, 
    &FRibbonExtensibility_GetTypeInfo,
    &FRibbonExtensibility_GetIDsOfNames, 
    &FRibbonExtensibility_Invoke,
    &FRibbonExtensibility_GetCustomUI
};

//
//  direct calls thru XAddin object
//
static
HRESULT
__stdcall
FXAddin_QueryInterface(
    XAddin              *pAddin,
    REFIID		        riid, 
    void		        **ppv
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return E_UNEXPECTED;
    }

    return Addin_QueryInterface(&pAddin->iAddin, 
                                riid, 
                                ppv
                               );
}

static
ULONG
__stdcall
FXAddin_AddRef(
    XAddin              *pAddin
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return 1;
    }

    return Addin_AddRef(&pAddin->iAddin);
}

static
ULONG
__stdcall
FXAddin_Release(
    XAddin              *pAddin
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return 1;
    }

    return Addin_Release(&pAddin->iAddin);
}

static
VOID
__stdcall
FXAddin_OnQuit(
    XAddin              *pAddin
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return;
    }

    RibbonElements_Free(&pAddin->RibbonElements);

	if(pAddin->FastShutdown == TRUE 
	&& !pAddin->RequireShutdownNotification
    ) {
        Addin_OnBeginShutdown(&pAddin->iAddin, 
                              NULL
                             );
        Addin_OnDisconnection(&pAddin->iAddin, 
                              ext_dm_HostShutdown, 
                              NULL
                             );
    }

    return;
}

static
VOID
__stdcall
FXAddin_OnNewExplorer(
    XAddin              *pAddin,
    IDispatch           *pNewExplorer
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return;
    }

    return;
    UNREFERENCED_PARAMETER(pNewExplorer);
}

static
VOID
__stdcall
FXAddin_OnNewInspector(
    XAddin              *pAddin,
    IDispatch           *pNewInspector
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return;
    }

    return;
    UNREFERENCED_PARAMETER(pNewInspector);
}

#define CR    L"\r"
#define LF    L"\n"
#define CRLF  L"\r\n"

#include "btnSaveMail.c"

static
HRESULT
__stdcall
FXAddin_GetCustomUI(
    XAddin              *pAddin,
    BSTR                RibbonID, 
    BSTR                *RibbonXML
) {
    //  check input object
    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return E_POINTER;
    }

    if(RibbonXML == NULL) {
        return E_POINTER;
    }

    //  construct ALL ribbon elements
    //  no matter for which ribbon are designated to appear into
	RibbonElements_Add(
		&pAddin->RibbonElements,
        RibbonID, 
        L"*",
        L"btnSaveExplorer", 
		&btnSaveMail_Visible,
		&btnSaveMail_Label,
		&btnSaveMail_Size,
		&btnSaveMail_Screentip,
		&btnSaveMail_Supertip,
		NULL, // &btnSaveMail_ImageMso,
		NULL, //&btnSaveMail_Image,
		&btnSaveMail_Enabled,
        NULL, 
		&btnSaveMail_Action, 
        NULL, 
        NULL, 
        NULL, 
        (PVOID)pAddin
        );

    RibbonElements_Add(
        &pAddin->RibbonElements,
        RibbonID,
        L"*",
        L"btnSaveInspector",
        &btnSaveMail_Visible,
        &btnSaveMail_Label,
        &btnSaveMail_Size,
        &btnSaveMail_Screentip,
        &btnSaveMail_Supertip,
        NULL, // &btnSaveMail_ImageMso,
        NULL, //&btnSaveMail_Image,
        &btnSaveMail_Enabled,
        NULL,
        &btnSaveMail_Action,
        NULL,
        NULL,
        NULL,
        (PVOID)pAddin
    );

        //  for now hardcoded
    *RibbonXML = SysAllocString(
        L"<customUI " CRLF
        L" xmlns=\"http://schemas.microsoft.com/office/2006/01/customui\" " CRLF
        L" onLoad=\"OnLoad\" " CRLF
        L"> " CRLF
        L" <ribbon> " CRLF
        L"  <tabs> " CRLF

        // Explorer Window(Main Outlook UI)
        L"    <tab idMso = \"TabMail\">" CRLF
        L"      <group id = \"grpSaveExplorer\" label = \"My Save\">" CRLF
        L"        <button id = \"btnSaveExplorer\"" CRLF
        L"         label = \"Save Mail\"" CRLF
        L"         imageMso = \"FileSaveAs\"" CRLF
        L"         size = \"large\"" CRLF
        L"         onAction = \"OnAction\"" CRLF
        L"         getScreentip=\"OnGetScreentip\" " CRLF
        L"         getSupertip=\"OnGetSupertip\" " CRLF
        L"         getEnabled = \"OnGetEnabled\" />" CRLF
        L"      </group>" CRLF
        L"    </tab>" CRLF

        // Inspector Window(Opened Mail Message)
        L"    <tab idMso = \"TabReadMessage\">" CRLF
        L"      <group id = \"grpSaveInspector\" label = \"My Save\">" CRLF
        L"        <button id = \"btnSaveInspector\"" CRLF
        L"         label = \"Save Mail\"" CRLF
        L"         imageMso = \"FileSaveAs\"" CRLF
        L"         size = \"large\"" CRLF
        L"         onAction = \"OnAction\"" CRLF
        L"         getScreentip=\"OnGetScreentip\" " CRLF
        L"         getSupertip=\"OnGetSupertip\" " CRLF
        L"         getEnabled = \"OnGetEnabled\" />" CRLF
        L"       </group>" CRLF
        L"    </tab>" CRLF


        L"  </tabs> " CRLF
        L" </ribbon> " CRLF
        L"</customUI> " CRLF
    );

    return *RibbonXML ? S_OK : E_OUTOFMEMORY;
}

static
HRESULT
__stdcall
FXAddin_OnLoad(
    XAddin                  *pAddin,
    IDispatch               *RibbonUI
) {
    DTrace0(TRACE_LEVEL_DEBUG, 
            L"Addin/IRibbonExtensibility->onLoad"
           );

    _ASSERTE(pAddin != NULL);
    if(pAddin == NULL) {
        return E_POINTER;
    }

    if(RibbonUI != NULL) {
        IDispatch_QueryInterface(RibbonUI, 
                                 IRibbonUI_GetIID(), 
                                 (void **)&(pAddin->RibbonUI)
                                );
    }

    return S_OK;
}

static
HRESULT
__stdcall
FXAddin_GetControlProperty(
    XAddin              *pAddin,
    IDispatch           *RibbonControl, 
    DISPID              DispID, 
    VARIANT             *Value
) {
    HRESULT         hr          = S_FALSE;
    IRibbonControl  *pControl   = NULL;
    IDispatch       *pContext   = NULL;
    BSTR            ControlID   = NULL;
    RibbonElement   *Element    = NULL;
    RibbonElement   *pElement   = NULL;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }

        if(RibbonControl == NULL
        || Value == NULL) {
            hr = E_POINTER;
            __leave;
        }

        if(DispID < DISPID_RIBBONCALLBACK_FIRST 
        || DispID > DISPID_RIBBONCALLBACK_LAST) {
            hr = DISP_E_MEMBERNOTFOUND;
            __leave;
        }

        hr = IDispatch_QueryInterface(RibbonControl, 
                                      IRibbonControl_GetIID(), 
                                      (void **)&pControl
                                     );
        if(FAILED(hr)) {
            __leave;
        }
        if(pControl == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IRibbonControl_Context(pControl, 
                                    &pContext
                                   );
        if(FAILED(hr)) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IRibbonControl_Id(pControl, 
                               &ControlID
                              );
        if(FAILED(hr)) {
            hr = E_UNEXPECTED;
            __leave;
        }

        Element = NULL;
        for(pElement = pAddin->RibbonElements;
            pElement != NULL && Element == NULL;
            pElement = pElement->Next) {
            if(wcscmp(pElement->ControlID, 
                      ControlID
                     ) == 0) {
                Element = pElement;
            }
        }

        hr = DISP_E_MEMBERNOTFOUND;

        if(Element != NULL) {
            switch(DispID) {
                case DISPID_RIBBONCALLBACK_ONGETVISIBLE:
                    if(Element->Visible != NULL) {
                        BOOL fValue = FALSE;
                        Element->Visible(Element, 
                                         RibbonControl, 
                                         &fValue
                                        );
                        hr = Variant_SetBool(Value, 
                                             fValue
                                            );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETLABEL:
                    if(Element->Label != NULL) {
                        WCHAR szValue[80] = L"";
                        Element->Label(Element, 
                                       RibbonControl, 
                                       szValue, 
                                       _countof(szValue)
                                      );
                        hr = Variant_SetString(Value, 
                                               szValue
                                              );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETSIZE:
                    if(Element->Size != NULL) {
                        RibbonControlSize rsValue = RibbonControlSize_Regular;
                        Element->Size(Element, 
                                      RibbonControl, 
                                      &rsValue
                                     );
                        hr = Variant_SetLong(Value, 
                                             (LONG)rsValue
                                            );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETSCREENTIP:
                    if(Element->Screentip != NULL) {
                        WCHAR szValue[80] = L"";
                        Element->Screentip(Element, 
                                           RibbonControl, 
                                           szValue, 
                                           _countof(szValue)
                                          );
                        hr = Variant_SetString(Value, 
                                               szValue
                                              );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETSUPERTIP:
                    if(Element->Supertip != NULL) {
                        WCHAR szValue[80] = L"";
                        Element->Supertip(Element, 
                                          RibbonControl, 
                                          szValue, 
                                          _countof(szValue)
                                         );
                        hr = Variant_SetString(Value, 
                                               szValue
                                              );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETIMAGEMSO:
                    if(Element->ImageMso != NULL) {
                        WCHAR szValue[80] = L"";
                        Element->ImageMso(Element, 
                                          RibbonControl, 
                                          szValue, 
                                          _countof(szValue)
                                         );
                        hr = Variant_SetString(Value, 
                                               szValue
                                              );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETIMAGE:
                    if(Element->Image != NULL) {
                        IDispatch *pValue = NULL;

                        Element->Image(Element, 
                                       RibbonControl, 
                                       &pValue
                                      );
                        if(pValue != NULL) {
                            hr = Variant_SetDispatch(Value, 
                                                     pValue
                                                    );

                            IDispatch_Release(pValue);
                        }
                        else {
                            hr = S_OK;
                        }
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETENABLED:
                    if(Element->Enabled != NULL) {
                        BOOL fValue = FALSE;
                        Element->Enabled(Element, 
                                         RibbonControl, 
                                         &fValue
                                        );
                        hr = Variant_SetBool(Value, 
                                             fValue
                                            );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETPRESSED:
                    if(Element->Pressed != NULL) {
                        BOOL fValue = FALSE;
                        Element->Pressed(Element, 
                                         RibbonControl, 
                                         &fValue
                                        );
                        hr = Variant_SetBool(Value, 
                                             fValue
                                            );
                    }
                    break;

                case DISPID_RIBBONCALLBACK_ONGETTEXT:
                    if(Element->GetText != NULL) {
                        WCHAR szValue[512] = L"";
                        Element->GetText(Element, 
                                          RibbonControl, 
                                          szValue, 
                                          _countof(szValue)
                                         );
                        hr = Variant_SetString(Value, 
                                               szValue
                                              );
                    }
                    break;

                default:
                    break;
            }
        }
    }
    __finally {
        if(ControlID != NULL) {
            SysFreeString(ControlID);
        }

        if(pContext != NULL) {
            IDispatch_Release(pContext);
        }

        if(pControl) {
            IRibbonControl_Release(pControl);
        }
    }

    return hr;
}

static
HRESULT
__stdcall
FXAddin_Action(
    XAddin              *pAddin,
    IDispatch           *RibbonControl
) {
    HRESULT         hr          = S_FALSE;
    IRibbonControl  *pControl   = NULL;
    BSTR            ControlID   = NULL;
    RibbonElement   *Element    = NULL;
    RibbonElement   *pElement   = NULL;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }

        if(RibbonControl == NULL) {
            hr = E_POINTER;
            __leave;
        }

        hr = IDispatch_QueryInterface(RibbonControl, 
                                      IRibbonControl_GetIID(), 
                                      (void **)&pControl
                                     );
        if(FAILED(hr)) {
            __leave;
        }
        if(pControl == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IRibbonControl_Id(pControl, 
                               &ControlID
                              );
        if(FAILED(hr)) {
            hr = E_UNEXPECTED;
            __leave;
        }

        Element = NULL;
        for(pElement = pAddin->RibbonElements;
            pElement != NULL && Element == NULL;
            pElement = pElement->Next) {
            if(wcscmp(pElement->ControlID, 
                      ControlID
                     ) == 0) {
                Element = pElement;
            }
        }

        hr = DISP_E_MEMBERNOTFOUND;

        if(Element != NULL) {
            if(Element->Action != NULL) {
                Element->Action(Element, 
                                RibbonControl
                               );
                hr = S_OK;
            }
        }
    }
    __finally {
        if(ControlID != NULL) {
            SysFreeString(ControlID);
        }

        if(pControl) {
            IRibbonControl_Release(pControl);
        }
    }

    return hr;
}

static
HRESULT
__stdcall
FXAddin_Action2(
    XAddin              *pAddin,
    IDispatch           *RibbonControl, 
    BOOL                Pressed
) {
    HRESULT         hr          = S_FALSE;
    IRibbonControl  *pControl   = NULL;
    BSTR            ControlID   = NULL;
    RibbonElement   *Element    = NULL;
    RibbonElement   *pElement   = NULL;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }

        if(RibbonControl == NULL) {
            hr = E_POINTER;
            __leave;
        }

        hr = IDispatch_QueryInterface(RibbonControl, 
                                      IRibbonControl_GetIID(), 
                                      (void **)&pControl
                                     );
        if(FAILED(hr)) {
            __leave;
        }
        if(pControl == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IRibbonControl_Id(pControl, 
                               &ControlID
                              );
        if(FAILED(hr)) {
            hr = E_UNEXPECTED;
            __leave;
        }

        Element = NULL;
        for(pElement = pAddin->RibbonElements;
            pElement != NULL && Element == NULL;
            pElement = pElement->Next) {
            if(wcscmp(pElement->ControlID, 
                      ControlID
                     ) == 0) {
                Element = pElement;
            }
        }

        hr = DISP_E_MEMBERNOTFOUND;

        if(Element != NULL) {
            if(Element->Action2 != NULL) {
                Element->Action2(Element, 
                                 RibbonControl, 
                                 Pressed
                                );
                hr = S_OK;
            }
        }
    }
    __finally {
        if(ControlID != NULL) {
            SysFreeString(ControlID);
        }

        if(pControl) {
            IRibbonControl_Release(pControl);
        }
    }

    return hr;
}

static
HRESULT
__stdcall
FXAddin_OnChange(
    XAddin              *pAddin,
    IDispatch           *RibbonControl, 
    BSTR                Text
) {
    HRESULT         hr          = S_FALSE;
    IRibbonControl  *pControl   = NULL;
    BSTR            ControlID   = NULL;
    RibbonElement   *Element    = NULL;
    RibbonElement   *pElement   = NULL;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }

        if(RibbonControl == NULL) {
            hr = E_POINTER;
            __leave;
        }

        hr = IDispatch_QueryInterface(RibbonControl, 
                                      IRibbonControl_GetIID(), 
                                      (void **)&pControl
                                     );
        if(FAILED(hr)) {
            __leave;
        }
        if(pControl == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IRibbonControl_Id(pControl, 
                               &ControlID
                              );
        if(FAILED(hr)) {
            hr = E_UNEXPECTED;
            __leave;
        }

        Element = NULL;
        for(pElement = pAddin->RibbonElements;
            pElement != NULL && Element == NULL;
            pElement = pElement->Next) {
            if(wcscmp(pElement->ControlID, 
                      ControlID
                     ) == 0) {
                Element = pElement;
            }
        }

        hr = DISP_E_MEMBERNOTFOUND;

        if(Element != NULL) {
            if(Element->OnChange != NULL) {
                Element->OnChange(Element, RibbonControl, Text);
                hr = S_OK;
            }
        }
    }
    __finally {
        if(ControlID != NULL) {
            SysFreeString(ControlID);
        }

        if(pControl) {
            IRibbonControl_Release(pControl);
        }
    }

    return hr;
}

static
HRESULT
__stdcall
FXAddin_InvalidateRibbon(
    XAddin              *pAddin
) {
    HRESULT         hr          = S_FALSE;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }

        if(pAddin->RibbonUI != NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }
        hr = IRibbonUI_Invalidate(pAddin->RibbonUI);
    }
    __finally {
    }

    return hr;
}

static
HRESULT
__stdcall
FXAddin_InvalidateRibbonControl(
    XAddin              *pAddin, 
    BSTR                ControlID
) {
    HRESULT         hr          = S_FALSE;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }
        
        if(ControlID == NULL) {
            hr = E_INVALIDARG;
            __leave;
        }

        if(pAddin->RibbonUI == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }
        hr = IRibbonUI_InvalidateControl(pAddin->RibbonUI, 
                                         ControlID
                                        );
    }
    __finally {
    }

    return hr;
}

static
HRESULT
__stdcall
FXAddin_InvalidateAll(
    XAddin              *pAddin
) {
    RibbonElement   *Element    = NULL;
    HRESULT         hr          = S_FALSE;

    __try {
        _ASSERTE(pAddin != NULL);
        if(pAddin == NULL) {
            hr = E_POINTER;
            __leave;
        }
        
        for(Element = pAddin->RibbonElements; 
            Element != NULL;
            Element = Element->Next) {
                pAddin->InvalidateRibbonControl(pAddin, 
                                                Element->ControlID
                                                );
        }
        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

HRESULT
NDAPI
XAddin_Create(
    XAddin              **ppAddin
) {
    XAddin *pAddin = NULL;    

    _ASSERTE(ppAddin != NULL);	
    if(ppAddin == NULL) {
        return E_POINTER;
    }
    *ppAddin = NULL;

    Allocator_AllocRef(sizeof(XAddin), 
                       &pAddin
                      );
    if(pAddin == NULL) {
        return E_OUTOFMEMORY;
    }

    //  set vtable
    pAddin->iAddin.lpVtbl           = &___IDTExtensibility2Vtbl;
    pAddin->iRibbonX.lpVtbl         = &__IRibbonExtensibilityVtbl;

    // initialize direct helpers
    pAddin->QueryInterface          = &FXAddin_QueryInterface;
    pAddin->AddRef                  = &FXAddin_AddRef;
    pAddin->Release                 = &FXAddin_Release;

    //  event handlers
    pAddin->OnQuit                  = &FXAddin_OnQuit;
    pAddin->OnNewExplorer           = &FXAddin_OnNewExplorer;
    pAddin->OnNewInspector          = &FXAddin_OnNewInspector;

    //  ribbon handlers
    pAddin->GetCustomUI             = &FXAddin_GetCustomUI;
    pAddin->OnLoad                  = &FXAddin_OnLoad;
    pAddin->GetControlProperty      = &FXAddin_GetControlProperty;
    pAddin->Action                  = &FXAddin_Action;
    pAddin->Action2                 = &FXAddin_Action2;
    pAddin->OnChange                = &FXAddin_OnChange;

    pAddin->InvalidateRibbon        = &FXAddin_InvalidateRibbon;
    pAddin->InvalidateRibbonControl = &FXAddin_InvalidateRibbonControl;
    pAddin->InvalidateAll           = &FXAddin_InvalidateAll;

    //  initialize data members
    pAddin->Ref = 0;
    Addin_AddRef(&pAddin->iAddin);

    pAddin->ThreadID                        = GetCurrentThreadId();

    pAddin->MTAAvailable                    = FALSE;
    pAddin->pstmAddin                       = NULL;

    pAddin->ConnectMode                     = (ext_ConnectMode)-1;

    pAddin->MajorVersion                    = OUTLOOK_MAJOR_VERSION_UNKNOWN;
    pAddin->FastShutdown                    = (BOOL)-1;

	pAddin->RequireShutdownNotification     = TRUE;

    pAddin->Application                     = NULL;
    pAddin->Explorers                       = NULL;
    pAddin->Inspectors                      = NULL;

    pAddin->AppEvents                       = NULL;
    pAddin->ExplorersEvents                 = NULL;
    pAddin->InspectorsEvents                = NULL;

    pAddin->RibbonUI                        = NULL;

	pAddin->RibbonElements			        = NULL;

    *ppAddin = pAddin;
    return S_OK;
}
