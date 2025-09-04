#ifndef AppEvents_H
#define AppEvents_H

    //  ApplicationEvents DISPIDs
    #define DISPID_APPEVENTS_ITEMSEND           (0x0000f002)
    #define DISPID_APPEVENTS_NEWMAIL            (0x0000f003)
    #define DISPID_APPEVENTS_REMINDER           (0x0000f004)
    #define DISPID_APPEVENTS_OPTIONSPAGESADD    (0x0000f005)
    #define DISPID_APPEVENTS_STARTUP            (0x0000f006)
    #define DISPID_APPEVENTS_QUIT               (0x0000f007)

    //  Outlook interface IDs
    const IID*
    ApplicationEvents_GetIID(
        VOID
        );


    typedef struct DApplicationEvents DApplicationEvents;

    typedef struct _DApplicationEventsVtbl {
        HRESULT (NDAPI *QueryInterface)(
            DApplicationEvents  *This,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            DApplicationEvents  *This
            );
        ULONG (NDAPI *Release)( 
            DApplicationEvents  *This
            );
        HRESULT (NDAPI *GetTypeInfoCount)( 
            DApplicationEvents  *This,
            UINT                *pctinfo
            );
        HRESULT (NDAPI *GetTypeInfo)( 
            DApplicationEvents  *This,
            UINT                iTInfo,
            LCID                lcid,
            ITypeInfo           **ppTInfo
            );
        HRESULT (NDAPI *GetIDsOfNames)( 
            DApplicationEvents  *This,
            REFIID              riid,
            LPOLESTR            *rgszNames,
            UINT                cNames,
            LCID                lcid,
            DISPID              *rgDispId
            );
        HRESULT (NDAPI *Invoke)( 
            DApplicationEvents  *This,
            DISPID              dispIdMember,
            REFIID              riid,
            LCID                lcid,
            WORD                wFlags,
            DISPPARAMS          *pDispParams,
            VARIANT             *pVarResult,
            EXCEPINFO           *pExcepInfo,
            UINT                *puArgErr
            );
    } _DApplicationEventsVtbl;

    typedef struct DApplicationEvents
    {
        const struct _DApplicationEventsVtbl *lpVtbl;
    } DApplicationEvents;

    typedef struct XAddin XAddin;


    typedef struct XAppEvents   XAppEvents;
    struct XAppEvents {
        DApplicationEvents      iAppEvents;

        HRESULT (NDAPI *QueryInterface)(
            XAppEvents          *pAppEvents,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            XAppEvents          *pAppEvents
            );
        ULONG (NDAPI *Release)( 
            XAppEvents          *pAppEvents
            );

        VOID  (NDAPI *OnQuit)( 
            XAppEvents          *pAppEvents
            );

        ULONG				    Ref;
        DWORD                   CookieID;

        XAddin                  *pAddin;
    };

    HRESULT
    NDAPI
    XAppEvents_Create(
        XAddin              *pAddin, 
        XAppEvents          **ppAppEvents
    );

    //  macros
    #define AppEvents_QueryInterface(This, riid, ppv) \
        ((((This)->lpVtbl)->QueryInterface)((This), (riid), (ppv)))
    #define AppEvents_AddRef(This) \
        ((((This)->lpVtbl)->AddRef)(This))
    #define AppEvents_Release(This) \
        ((((This)->lpVtbl)->Release)(This))
    #define AppEvents_GetTypeInfoCount(This, pctinfo) \
        ((((This)->lpVtbl)->GetTypeInfoCount)((This), (pctinfo)))
    #define AppEvents_GetTypeInfo(This, iTInfo, lcid, ppTInfo) \
        ((((This)->lpVtbl)->GetTypeInfo)((This), (iTInfo), (lcid), (pctinfo)))
    #define AppEvents_GetIDsOfNames(This, riid, rgszNames, cNames, lcid, rgDispId) \
        ((((This)->lpVtbl)->GetIDsOfNames)((This), (riid), (rgszNames), (cNames), (lcid), (rgDispId)))
    #define AppEvents_Invoke(This, dispIdMember, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr) \
        ((((This)->lpVtbl)->Invoke)((This), (riid), (lcid), (wFlags), (pDispParams), (pVarResult), (pExcepInfo), (puArgErr)))

#endif  //  AppEvents_H
