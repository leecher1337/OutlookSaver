#ifndef IRibbonControl_H
#define IRibbonControl_H

    typedef struct IRibbonControl IRibbonControl;

    typedef struct IRibbonControlVtbl {
        HRESULT (NDAPI *QueryInterface)(
            IRibbonControl      *This,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            IRibbonControl      *This
            );
        ULONG (NDAPI *Release)( 
            IRibbonControl      *This
            );
        HRESULT (NDAPI *GetTypeInfoCount)( 
            IRibbonControl      *This,
            UINT                *pctinfo
            );
        HRESULT (NDAPI *GetTypeInfo)( 
            IRibbonControl      *This,
            UINT                iTInfo,
            LCID                lcid,
            ITypeInfo           **ppTInfo
            );
        HRESULT (NDAPI *GetIDsOfNames)( 
            IRibbonControl      *This,
            REFIID              riid,
            LPOLESTR            *rgszNames,
            UINT                cNames,
            LCID                lcid,
            DISPID              *rgDispId
            );
        HRESULT (NDAPI *Invoke)( 
            IRibbonControl      *This,
            DISPID              dispIdMember,
            REFIID              riid,
            LCID                lcid,
            WORD                wFlags,
            DISPPARAMS          *pDispParams,
            VARIANT             *pVarResult,
            EXCEPINFO           *pExcepInfo,
            UINT                *puArgErr
            );
        HRESULT (NDAPI *Id)(
            IRibbonControl      *This,
            BSTR                *ppId
            );
        HRESULT (NDAPI *Context)(
            IRibbonControl      *This,
            IDispatch           **ppContext
            );
        HRESULT (NDAPI *Tag)(
            IRibbonControl      *This,
            BSTR                *ppTag
            );
    } IRibbonControlVtbl;

    typedef struct IRibbonControl
    {
        const struct IRibbonControlVtbl *lpVtbl;
    } IRibbonControl;

    const IID*
    IRibbonControl_GetIID(
        VOID
    );

    //  macros
    #define IRibbonControl_QueryInterface(This, riid, ppv) \
        ((((This)->lpVtbl)->QueryInterface)((This), (riid), (ppv)))
    #define IRibbonControl_AddRef(This) \
        ((((This)->lpVtbl)->AddRef)(This))
    #define IRibbonControl_Release(This) \
        ((((This)->lpVtbl)->Release)(This))
    #define IRibbonControl_GetTypeInfoCount(This, pctinfo) \
        ((((This)->lpVtbl)->GetTypeInfoCount)((This), (pctinfo)))
    #define IRibbonControl_GetTypeInfo(This, iTInfo, lcid, ppTInfo) \
        ((((This)->lpVtbl)->GetTypeInfo)((This), (iTInfo), (lcid), (pctinfo)))
    #define IRibbonControl_GetIDsOfNames(This, riid, rgszNames, cNames, lcid, rgDispId) \
        ((((This)->lpVtbl)->GetIDsOfNames)((This), (riid), (rgszNames), (cNames), (lcid), (rgDispId)))
    #define IRibbonControl_Invoke(This, dispIdMember, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr) \
        ((((This)->lpVtbl)->Invoke)((This), (riid), (lcid), (wFlags), (pDispParams), (pVarResult), (pExcepInfo), (puArgErr)))

    #define IRibbonControl_Id(This, ppId) \
        ((((This)->lpVtbl)->Id)((This), (ppId)))
    #define IRibbonControl_Context(This, ppContext) \
        ((((This)->lpVtbl)->Context)((This), (ppContext)))
    #define IRibbonControl_Tag(This, ppTag) \
        ((((This)->lpVtbl)->Tag)((This), (ppTag)))

#endif  //  IRibbonControl_H
