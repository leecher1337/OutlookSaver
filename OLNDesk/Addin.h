#ifndef Addin_H
#define Addin_H

    #include "_IDTExtensibility2.h"

    #include "IRibbonUI.h"
    #include "IRibbonExtensibility.h"
    #include "IRibbonControl.h"

    #include "RibbonElements.h"

    #include "AppEvents.h"
    #include "ExplorersEvents.h"
    #include "InspectorsEvents.h"

    #include "Thread.h"

    //  addin methods (must not overlap with ribbon DISPIDs)
    #define DISPID_ADDIN_BASE                   (DISPID_RIBBONCALLBACK_LAST + 0x00000001)
    #define DISPID_ADDIN_FIRST                  (DISPID_ADDIN_BASE)
    #define DISPID_ADDIN_LAST                   (DISPID_ADDIN_BASE)


    typedef struct XAddin   XAddin;
    struct XAddin {
        //  interfaces
        _IDTExtensibility2      iAddin;
        IRibbonExtensibility    iRibbonX;

        //  events
        XAppEvents              *AppEvents;
        XExplorersEvents        *ExplorersEvents;
        XInspectorsEvents       *InspectorsEvents;

        //  convenient IUnknown helpers 
        HRESULT (NDAPI *QueryInterface)(
            XAddin              *pAddin,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            XAddin              *pAddin
            );
        ULONG (NDAPI *Release)( 
            XAddin              *pAddin
            );

        //  Outlook event handlers
        VOID  (NDAPI *OnQuit)( 
            XAddin              *pAddin
            );
        VOID  (NDAPI *OnNewExplorer)( 
            XAddin              *pAddin, 
            IDispatch           *pNewExplorer
            );
        VOID  (NDAPI *OnNewInspector)( 
            XAddin              *pAddin, 
            IDispatch           *pNewInspector
            );

        //  ribbon handlers
        HRESULT (NDAPI *GetCustomUI)( 
            XAddin              *pAddin, 
            BSTR                RibbonID, 
            BSTR                *RibbonXML
            );
        HRESULT (NDAPI *OnLoad)(
            XAddin              *pAddin, 
            IDispatch           *RibbonControl
            );
        HRESULT (NDAPI *GetControlProperty)(
            XAddin              *pAddin, 
            IDispatch           *RibbonControl, 
            DISPID              DispID, 
            VARIANT             *Value
            );
        HRESULT (NDAPI *Action)(
            XAddin              *pAddin, 
            IDispatch           *RibbonControl 
            );
        HRESULT (NDAPI *Action2)(
            XAddin              *pAddin, 
            IDispatch           *RibbonControl, 
            BOOL                Pressed
            );
        HRESULT (NDAPI *OnChange)(
            XAddin              *pAddin, 
            IDispatch           *RibbonControl, 
            BSTR                Text
            );

        HRESULT (NDAPI *InvalidateRibbon)(
            XAddin              *pAddin
            );
        HRESULT (NDAPI *InvalidateAll)(
            XAddin              *pAddin
            );
        HRESULT (NDAPI *InvalidateRibbonControl)(
            XAddin              *pAddin, 
            BSTR                ControlID
            );

        //  data members
        ULONG				    Ref;

        DWORD                   ThreadID;

        BOOL                    MTAAvailable;
        LPSTREAM                pstmAddin;

        ext_ConnectMode         ConnectMode;
        LONG                    MajorVersion;
        BOOL                    FastShutdown;
		BOOL					RequireShutdownNotification;

        IDispatch               *Application;
        IDispatch               *Explorers;
        IDispatch               *Inspectors;

        IRibbonUI               *RibbonUI;

        RibbonElement           *RibbonElements;
    };

    HRESULT
    NDAPI
    XAddin_Create(
        XAddin** ppAddin
    );

    //  macros
    #define Addin_QueryInterface(This, riid, ppv) \
        ((((This)->lpVtbl)->QueryInterface)((This), (riid), (ppv)))
    #define Addin_AddRef(This) \
        ((((This)->lpVtbl)->AddRef)(This))
    #define Addin_Release(This) \
        ((((This)->lpVtbl)->Release)(This))
    #define Addin_GetTypeInfoCount(This, pctinfo) \
        ((((This)->lpVtbl)->GetTypeInfoCount)((This), (pctinfo)))
    #define Addin_GetTypeInfo(This, iTInfo, lcid, ppTInfo) \
        ((((This)->lpVtbl)->GetTypeInfo)((This), (iTInfo), (lcid), (pctinfo)))
    #define Addin_GetIDsOfNames(This, riid, rgszNames, cNames, lcid, rgDispId) \
        ((((This)->lpVtbl)->GetIDsOfNames)((This), (riid), (rgszNames), (cNames), (lcid), (rgDispId)))
    #define Addin_Invoke(This, dispIdMember, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr) \
        ((((This)->lpVtbl)->Invoke)((This), (riid), (lcid), (wFlags), (pDispParams), (pVarResult), (pExcepInfo), (puArgErr)))
    #define Addin_OnConnection(This, Application, ConnectMode, AddInInst, custom) \
        ((((This)->lpVtbl)->OnConnection)((This), (Application), (ConnectMode), (AddInInst), (custom)))
    #define Addin_OnDisconnection(This, RemoveMode, custom) \
        ((((This)->lpVtbl)->OnDisconnection)((This), (RemoveMode), (custom)))
    #define Addin_OnAddInsUpdate(This, custom) \
        ((((This)->lpVtbl)->OnAddInsUpdate)((This), (custom)))
    #define Addin_OnStartupComplete(This, custom) \
        ((((This)->lpVtbl)->OnStartupComplete)((This), (custom)))
    #define Addin_OnBeginShutdown(This, custom) \
        ((((This)->lpVtbl)->OnBeginShutdown)((This), (custom)))

#endif  //  Addin_H
