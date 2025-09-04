#include "Sdk.h"
#include "RibbonElements.h"
#include "MemMgr.h"
#include "StringMgr.h"

VOID
RibbonElements_Add(
	RibbonElement   **Elements,
	LPCWSTR         RibbonID, 
	LPCWSTR         ParentRibbonID, 
	LPCWSTR         ControlID, 
	VOID            (* Visible)(RibbonElement*, IDispatch*, BOOL *), 
	VOID            (* Label)(RibbonElement*, IDispatch*, LPWSTR, int),
	VOID            (* Size)(RibbonElement*, IDispatch*, RibbonControlSize*), 
	VOID            (* Screentip)(RibbonElement*, IDispatch*, LPWSTR, int),
	VOID            (* Supertip)(RibbonElement*, IDispatch*, LPWSTR, int),
	VOID            (* ImageMso)(RibbonElement*, IDispatch*, LPWSTR, int),
	VOID            (* Image)(RibbonElement*, IDispatch*, IDispatch**),
	VOID            (* Enabled)(RibbonElement*, IDispatch*, BOOL*),
	VOID            (* Pressed)(RibbonElement*, IDispatch*, BOOL*),
	VOID            (* Action)(RibbonElement*, IDispatch*), 
	VOID            (* Action2)(RibbonElement*, IDispatch*, BOOL), 
    VOID            (* GetText)(RibbonElement*, IDispatch*, LPWSTR, int),
    VOID            (* OnChange)(RibbonElement*, IDispatch*, LPCWSTR),
    PVOID           Context
) {
	RibbonElement   *Element = NULL; 

    if(Elements == NULL) {
        _ASSERTE(FALSE);
        return;
    }

    //  there is already RibbonID+ParentRibbonID ?
    if(*Elements != NULL) {
        RibbonElement* Current;
        for(Current = *Elements;
            Current != NULL;
            Current = Current->Next) {
            if(wcscmp(Current->ParentRibbonID, ParentRibbonID) == 0
            && wcscmp(Current->RibbonID, RibbonID) == 0
            && wcscmp(Current->ControlID, ControlID) == 0) {
                //  already exists
                return;
            }
        }
    }


    Allocator_AllocRef(sizeof(RibbonElement), 
                       &Element
                       );
    if(Element == NULL) {
        _ASSERTE(FALSE);
        return;
    }

    PszStringDup(&Element->ControlID, 
                 ControlID
                );
    PszStringDup(&Element->RibbonID, 
                 RibbonID
                );
    PszStringDup(&Element->ParentRibbonID, 
                 ParentRibbonID
                );
    
	Element->Visible    = Visible; 
	Element->Label      = Label;
	Element->Size       = Size; 
	Element->Screentip  = Screentip;
	Element->Supertip   = Supertip;
	Element->ImageMso   = ImageMso;
	Element->Image      = Image;
	Element->Enabled    = Enabled;
	Element->Pressed    = Pressed;
    Element->Action     = Action;
    Element->Action2    = Action2;
    Element->GetText    = GetText;
    Element->OnChange   = OnChange;

    Element->Context    = Context;

    if(*Elements == NULL) {
        *Elements = Element;
    }
    else {
	    RibbonElement *Last;

        Last = *Elements;
        while(Last->Next != NULL) { 
            Last = Last->Next;
        }

        Last->Next = Element;
    }

    return;
}

VOID
RibbonElements_Free(
	RibbonElement   **Elements
) { 
	RibbonElement *Current = NULL
                , *Next = NULL; 

    if(Elements == NULL) {
        return;
    }
    Current = *Elements;
    while(Current != NULL) {
        Next = Current->Next;

        Allocator_FreeRef(&Current->ControlID);
        Allocator_FreeRef(&Current->ParentRibbonID);
        Allocator_FreeRef(&Current->RibbonID);
        Allocator_Free(Current);
        
        Current = Next;
    }

    *Elements = NULL;
    return;
}
