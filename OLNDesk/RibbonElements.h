#ifndef RibbonElement_H
#define RibbonElement_H

    #include "IRibbonExtensibility.h"

	typedef struct RibbonElement RibbonElement;
	struct RibbonElement {
		LPWSTR  RibbonID;
		LPWSTR  ParentRibbonID;
		LPWSTR  ControlID;
        PVOID   Context;

		VOID (* Visible)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			BOOL				*Value
			);
		VOID (* Label)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			LPWSTR				Value, 
			int					cch
			);
		VOID (* Size)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			RibbonControlSize	*Value
			);
		VOID (* Screentip)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			LPWSTR				Value, 
			int					cch
			);
		VOID (* Supertip)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			LPWSTR				Value, 
			int					cch
			);
		VOID (* ImageMso)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			LPWSTR				Value, 
			int					cch
			);
		VOID (* Image)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			IDispatch			**Value
			);
		VOID (* Enabled)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
			BOOL				*Value
			);
		VOID (* Pressed)(
            RibbonElement       *Element, 
            IDispatch			*Control, 
			BOOL				*Value
			);
		VOID (* Action)(
            RibbonElement       *Element, 
			IDispatch			*Control
			);
		VOID (* Action2)(
            RibbonElement       *Element, 
			IDispatch			*Control, 
            BOOL                Pressed
			);
		VOID (* GetText)(
            RibbonElement       *Element, 
            IDispatch			*Control, 
			LPWSTR				Value, 
			int					cch
			);
		VOID (* OnChange)(
            RibbonElement       *Element, 
            IDispatch			*Control, 
			LPCWSTR             Text
			);

		RibbonElement *Next;
	};

    VOID
    RibbonElements_Add(
	    RibbonElement   **Controls,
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
    );

    VOID
    RibbonElements_Free(
	    RibbonElement   **Controls
    );

#endif  //  RibbonElement_H
