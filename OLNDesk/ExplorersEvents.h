#ifndef ExplorersEvents_H
#define ExplorersEvents_H

    //  ExplorersEvents DISPIDs
    #define DISPID_EXPLORERSEVENTS_NEWEXPLORER         (0x0000f001)

    //  Outlook interface IDs
    const IID*
    ExplorersEvents_GetIID(
        VOID
        );


    typedef struct DExplorersEvents DExplorersEvents;

    typedef struct _DExplorersEventsVtbl {
        HRESULT (NDAPI *QueryInterface)(
            DExplorersEvents    *This,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            DExplorersEvents    *This
            );
        ULONG (NDAPI *Release)( 
            DExplorersEvents    *This
            );
        HRESULT (NDAPI *GetTypeInfoCount)( 
            DExplorersEvents    *This,
            UINT                *pctinfo
            );
        HRESULT (NDAPI *GetTypeInfo)( 
            DExplorersEvents    *This,
            UINT                iTInfo,
            LCID                lcid,
            ITypeInfo           **ppTInfo
            );
        HRESULT (NDAPI *GetIDsOfNames)( 
            DExplorersEvents    *This,
            REFIID              riid,
            LPOLESTR            *rgszNames,
            UINT                cNames,
            LCID                lcid,
            DISPID              *rgDispId
            );
        HRESULT (NDAPI *Invoke)( 
            DExplorersEvents    *This,
            DISPID              dispIdMember,
            REFIID              riid,
            LCID                lcid,
            WORD                wFlags,
            DISPPARAMS          *pDispParams,
            VARIANT             *pVarResult,
            EXCEPINFO           *pExcepInfo,
            UINT                *puArgErr
            );
    } _DExplorersEventsVtbl;

    typedef struct DExplorersEvents
    {
        const struct _DExplorersEventsVtbl *lpVtbl;
    } DExplorersEvents;

    typedef struct XAddin XAddin;


    typedef struct XExplorersEvents   XExplorersEvents;
    struct XExplorersEvents {
        DExplorersEvents      iExplorersEvents;

        HRESULT (NDAPI *QueryInterface)(
            XExplorersEvents    *pExplorersEvents,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            XExplorersEvents    *pExplorersEvents
            );
        ULONG (NDAPI *Release)( 
            XExplorersEvents    *pExplorersEvents
            );

        VOID  (NDAPI *OnNewExplorer)( 
            XExplorersEvents    *pExplorersEvents, 
            IDispatch           *pNewExplorer
            );

        ULONG				    Ref;
        DWORD                   CookieID;

        XAddin                  *pAddin;
    };

    HRESULT
    NDAPI
    XExplorersEvents_Create(
        XAddin              *pAddin, 
        XExplorersEvents    **ppExplorersEvents
    );

    //  macros
    #define ExplorersEvents_QueryInterface(This, riid, ppv) \
        ((((This)->lpVtbl)->QueryInterface)((This), (riid), (ppv)))
    #define ExplorersEvents_AddRef(This) \
        ((((This)->lpVtbl)->AddRef)(This))
    #define ExplorersEvents_Release(This) \
        ((((This)->lpVtbl)->Release)(This))
    #define ExplorersEvents_GetTypeInfoCount(This, pctinfo) \
        ((((This)->lpVtbl)->GetTypeInfoCount)((This), (pctinfo)))
    #define ExplorersEvents_GetTypeInfo(This, iTInfo, lcid, ppTInfo) \
        ((((This)->lpVtbl)->GetTypeInfo)((This), (iTInfo), (lcid), (pctinfo)))
    #define ExplorersEvents_GetIDsOfNames(This, riid, rgszNames, cNames, lcid, rgDispId) \
        ((((This)->lpVtbl)->GetIDsOfNames)((This), (riid), (rgszNames), (cNames), (lcid), (rgDispId)))
    #define ExplorersEvents_Invoke(This, dispIdMember, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr) \
        ((((This)->lpVtbl)->Invoke)((This), (riid), (lcid), (wFlags), (pDispParams), (pVarResult), (pExcepInfo), (puArgErr)))

#endif  //  ExplorersEvents_H
