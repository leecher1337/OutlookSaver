#ifndef IRibbonUI_H
#define IRibbonUI_H

    typedef struct IRibbonUI IRibbonUI;

    typedef struct IRibbonUIVtbl {
        HRESULT (NDAPI *QueryInterface)(
            IRibbonUI           *This,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            IRibbonUI           *This
            );
        ULONG (NDAPI *Release)( 
            IRibbonUI           *This
            );
        HRESULT (NDAPI *GetTypeInfoCount)( 
            IRibbonUI           *This,
            UINT                *pctinfo
            );
        HRESULT (NDAPI *GetTypeInfo)( 
            IRibbonUI           *This,
            UINT                iTInfo,
            LCID                lcid,
            ITypeInfo           **ppTInfo
            );
        HRESULT (NDAPI *GetIDsOfNames)( 
            IRibbonUI           *This,
            REFIID              riid,
            LPOLESTR            *rgszNames,
            UINT                cNames,
            LCID                lcid,
            DISPID              *rgDispId
            );
        HRESULT (NDAPI *Invoke)( 
            IRibbonUI           *This,
            DISPID              dispIdMember,
            REFIID              riid,
            LCID                lcid,
            WORD                wFlags,
            DISPPARAMS          *pDispParams,
            VARIANT             *pVarResult,
            EXCEPINFO           *pExcepInfo,
            UINT                *puArgErr
            );
        HRESULT (NDAPI *Invalidate)(
            IRibbonUI           *This
            );
        HRESULT (NDAPI *InvalidateControl)(
            IRibbonUI           *This,
            BSTR                ControlID
            );
        HRESULT (NDAPI *InvalidateControlMso)(
            IRibbonUI           *This,
            BSTR                ControlID
            );
        HRESULT (NDAPI *ActivateTab)(
            IRibbonUI           *This,
            BSTR                ControlID
            );
        HRESULT (NDAPI *ActivateTabMso)(
            IRibbonUI           *This,
            BSTR                ControlID
            );
        HRESULT (NDAPI *ActivateTabQ)(
            IRibbonUI           *This,
            BSTR                ControlID, 
            BSTR                Namespace
            );
    } IRibbonUIVtbl;

    typedef struct IRibbonUI
    {
        const struct IRibbonUIVtbl *lpVtbl;
    } IRibbonUI;

    const IID*
    IRibbonUI_GetIID(
        VOID
    );

    //  macros
    #define IRibbonUI_QueryInterface(This, riid, ppv) \
        ((((This)->lpVtbl)->QueryInterface)((This), (riid), (ppv)))
    #define IRibbonUI_AddRef(This) \
        ((((This)->lpVtbl)->AddRef)(This))
    #define IRibbonUI_Release(This) \
        ((((This)->lpVtbl)->Release)(This))
    #define IRibbonUI_GetTypeInfoCount(This, pctinfo) \
        ((((This)->lpVtbl)->GetTypeInfoCount)((This), (pctinfo)))
    #define IRibbonUI_GetTypeInfo(This, iTInfo, lcid, ppTInfo) \
        ((((This)->lpVtbl)->GetTypeInfo)((This), (iTInfo), (lcid), (pctinfo)))
    #define IRibbonUI_GetIDsOfNames(This, riid, rgszNames, cNames, lcid, rgDispId) \
        ((((This)->lpVtbl)->GetIDsOfNames)((This), (riid), (rgszNames), (cNames), (lcid), (rgDispId)))
    #define IRibbonUI_Invoke(This, dispIdMember, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr) \
        ((((This)->lpVtbl)->Invoke)((This), (riid), (lcid), (wFlags), (pDispParams), (pVarResult), (pExcepInfo), (puArgErr)))
    #define IRibbonUI_Invalidate(This) \
        ((((This)->lpVtbl)->Invalidate)(This))
    #define IRibbonUI_InvalidateControl(This, ControlID) \
        ((((This)->lpVtbl)->InvalidateControl)((This), (ControlID)))

#endif  //  IRibbonUI_H
