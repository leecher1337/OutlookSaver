#ifndef _Explorer_H
#define _Explorer_H

    typedef struct _Explorer _Explorer;

    typedef struct _ExplorerVtbl {
        HRESULT (NDAPI *QueryInterface)(
            _Explorer           *This,
            REFIID              riid,
            void                **ppvObject
            );
        ULONG (NDAPI *AddRef)( 
            _Explorer           *This
            );
        ULONG (NDAPI *Release)( 
            _Explorer           *This
            );
        HRESULT (NDAPI *GetTypeInfoCount)( 
            _Explorer  *This,
            UINT                *pctinfo
            );
        HRESULT (NDAPI *GetTypeInfo)( 
            _Explorer           *This,
            UINT                iTInfo,
            LCID                lcid,
            ITypeInfo           **ppTInfo
            );
        HRESULT (NDAPI *GetIDsOfNames)( 
            _Explorer           *This,
            REFIID              riid,
            LPOLESTR            *rgszNames,
            UINT                cNames,
            LCID                lcid,
            DISPID              *rgDispId
            );
        HRESULT (NDAPI *Invoke)( 
            _Explorer           *This,
            DISPID              dispIdMember,
            REFIID              riid,
            LCID                lcid,
            WORD                wFlags,
            DISPPARAMS          *pDispParams,
            VARIANT             *pVarResult,
            EXCEPINFO           *pExcepInfo,
            UINT                *puArgErr
            );

#if 0
        HRESULT (NDAPI *Application)(
            _Explorer           *This,
            _Application        **Application
            );
        HRESULT (NDAPI *Class)(
            _Explorer           *This,
            OlObjectClass       *Class
            );
        HRESULT (NDAPI *Session)(
            _Explorer           *This,
            _NameSpace          **Session
            );
        HRESULT (NDAPI *Parent)(
            _Explorer           *This,
            IDispatch           **Parent
            );
        HRESULT (NDAPI *CommandBars)(
            _Explorer           *This,
            CommandBars         **CommandBars
            );
        HRESULT (NDAPI *CurrentFolder)(
            _Explorer           *This,
            MAPIFolder          **CurrentFolder
            );
        HRESULT (NDAPI *CurrentFolder)(
            _Explorer           *This,
            MAPIFolder          *CurrentFolder
            );
        HRESULT (NDAPI *Close)(
            _Explorer           *This
            );
        HRESULT (NDAPI *Display)(
            _Explorer           *This
            );
        HRESULT (NDAPI *Caption)(
            _Explorer           *This,
            BSTR                *Caption
            );
        HRESULT (NDAPI *CurrentView)(
            _Explorer           *This,
            VARIANT             *CurrentView
            );
        HRESULT (NDAPI *CurrentView)(
            _Explorer           *This,
            VARIANT             CurrentView
            );
        HRESULT (NDAPI *Height)(
            _Explorer           *This,
            long                *Height
            );
        HRESULT (NDAPI *Height)(
            _Explorer           *This,
            long                Height
            );
        HRESULT (NDAPI *Left)(
            _Explorer           *This,
            long                *Left
            );
        HRESULT (NDAPI *Left)(
            _Explorer           *This,
            long                Left
            );
        HRESULT (NDAPI *Panes)(
            _Explorer           *This,
            Panes               **Panes
            );
        HRESULT (NDAPI *Selection)(
            _Explorer           *This,
            Selection           **Selection
            );
        HRESULT (NDAPI *Top)(
            _Explorer           *This,
            long                *Top
            );
        HRESULT (NDAPI *Top)(
            _Explorer           *This,
            long                Top
            );
        HRESULT (NDAPI *Width)(
            _Explorer           *This,
            long                *Width
            );
        HRESULT (NDAPI *Width)(
            _Explorer           *This,
            long                Width
            );
        HRESULT (NDAPI *WindowState)(
            _Explorer           *This,
            OlWindowState       *WindowState
            );
        HRESULT (NDAPI *WindowState)(
            _Explorer           *This,
            OlWindowState       WindowState
            );
        HRESULT (NDAPI *Activate)(
            _Explorer           *This
            );
        HRESULT (NDAPI *IsPaneVisible)(
            _Explorer           *This,
            OlPane              Pane, 
            VARIANT_BOOL        *IsPaneVisible
            );
        HRESULT (NDAPI *ShowPane)(
            _Explorer           *This,
            OlPane              Pane, 
            VARIANT_BOOL        Visible
            );
        HRESULT (NDAPI *Views)(
            _Explorer           *This,
            IDispatch           **Views
            );
        HRESULT (NDAPI *HTMLDocument)(
            _Explorer           *This,
            IDispatch           **HTMLDocument
            );
        HRESULT (NDAPI *SelectFolder)(
            _Explorer           *This,
            MAPIFolder          *Folder
            );
        HRESULT (NDAPI *DeselectFolder)(
            _Explorer           *This,
            MAPIFolder          *Folder
            );
        HRESULT (NDAPI *IsFolderSelected)(
            _Explorer           *This,
            MAPIFolder          *Folder, 
            VARIANT_BOOL        *fIsSelected
            );
        HRESULT (NDAPI *NavigationPane)(
            _Explorer           *This,
            _NavigationPane     **NavigationPane
            );
        HRESULT (NDAPI *ClearSearch)(
            _Explorer           *This
            );
        HRESULT (NDAPI *Search)(
            _Explorer           *This,
            BSTR                Query, 
            OlSearchScope       SearchScope
            );
        HRESULT (NDAPI *IsItemSelectableInView)(
            _Explorer           *This,
            IDispatch           *Item, 
            VARIANT_BOOL        *fIsSelectable
            );
        HRESULT (NDAPI *AddToSelection)(
            _Explorer           *This,
            IDispatch           *Item
            );
        HRESULT (NDAPI *RemoveFromSelection)(
            _Explorer           *This,
            IDispatch           *Item
            );
        HRESULT (NDAPI *SelectAllItems)(
            _Explorer           *This
            );
        HRESULT (NDAPI *ClearSelection)(
            _Explorer           *This
            );
        HRESULT (NDAPI *AccountSelector)(
            _Explorer           *This,
            _AccountSelector    **AccountSelector
            );
        HRESULT (NDAPI *AttachmentSelection)(
            _Explorer           *This,
            _AttachmentSelection** AttachmentSelection
            );
#endif
    } _ExplorerVtbl;

    typedef struct _Explorer
    {
        const struct _ExplorerVtbl *lpVtbl;
    } _Explorer;

    const IID*
    _Explorer_GetIID(
        VOID
    );

#endif  //  _Explorer_H
