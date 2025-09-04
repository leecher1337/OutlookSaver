#ifndef SecurityMgr_H
#define SecurityMgr_H

    typedef struct SecurityMgr SecurityMgr;

    typedef struct SecurityMgrVtbl {
        BOOL (NDAPI *IsUserAdmin)(
            SecurityMgr          *This, 
            BOOL                 *Result
            );
    } SecurityMgrVtbl;

    struct SecurityMgr {
        const SecurityMgrVtbl    *lpVtbl;
    };

    SecurityMgr*
    SecurityMgr_GetObject(
        VOID
        );

    //  C macros to avoid lpVtbl
    #define SecurityMgr_IsUserAdmin(This, Result) \
        (((This)->lpVtbl)->IsUserAdmin((This), (Result)))

#endif  //  SecurityMgr_H

