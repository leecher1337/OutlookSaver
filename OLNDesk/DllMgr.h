#ifndef DllMgr_H
#define DllMgr_H

    typedef struct DllMgr DllMgr;

    typedef struct DllMgrVtbl {
        BOOL (NDAPI *Main)(
            DllMgr          *This, 
            HINSTANCE	    hInstance, 
            DWORD		    dwReason, 
            LPVOID          pvReserved
            );
        BOOL (NDAPI *ProcessAttach)(
            DllMgr          *This
            );
        BOOL (NDAPI *ProcessDetach)(
            DllMgr          *This
            );
        BOOL (NDAPI *ThreadAttach)(
            DllMgr          *This
            );
        BOOL (NDAPI *ThreadDetach)(
            DllMgr          *This
            );
        VOID (NDAPI *Initialize)(
            DllMgr          *This
            );
        VOID (NDAPI *Uninitialize)(
            DllMgr          *This
            );
        ULONG (NDAPI *AddObjRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *ReleaseObjRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *AddExtObjRef)(
            DllMgr          *This, 
            PVOID           ExtObj
            );
        ULONG (NDAPI *ReleaseExtObjRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *AddLockRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *ReleaseLockRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *GetObjRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *GetExtObjRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *GetLockRef)(
            DllMgr          *This
            );
        ULONG (NDAPI *GetDllRef)(
            DllMgr          *This
            );
    } DllMgrVtbl;

    struct DllMgr {
        const DllMgrVtbl    *lpVtbl;

        //  data members
        HINSTANCE	        Instance;

        ULONG		        ObjRef;     //  COM active (created) objects
        ULONG               ExtObjRef;  //  external COM active objects
        ULONG		        LockRef;    //  COM locks
    };

    DllMgr*
    DllMgr_GetObject(
        VOID
        );

    //  C macros to avoid lpVtbl
    #define DllMgr_Main(This, hInstance, dwReason, pvReserved) \
        (((This)->lpVtbl)->Main((This), (hInstance), (dwReason), (pvReserved)))
    #define DllMgr_ProcessAttach(This) \
        (((This)->lpVtbl)->ProcessAttach(This))
    #define DllMgr_ProcessDetach(This) \
        (((This)->lpVtbl)->ProcessDetach(This))
    #define DllMgr_ThreadAttach(This) \
        (((This)->lpVtbl)->ThreadAttach(This))
    #define DllMgr_ThreadDetach(This) \
        (((This)->lpVtbl)->ThreadDetach(This))
    #define DllMgr_Initialize(This) \
        (((This)->lpVtbl)->Initialize(This))
    #define DllMgr_Uninitialize(This) \
        (((This)->lpVtbl)->Uninitialize(This))
    #define DllMgr_AddObjRef(This) \
        (((This)->lpVtbl)->AddObjRef(This))
    #define DllMgr_ReleaseObjRef(This) \
        (((This)->lpVtbl)->ReleaseObjRef(This))
    #define DllMgr_AddExtObjRef(This, pvObj) \
        (((This)->lpVtbl)->AddExtObjRef((This), (pvObj)))
    #define DllMgr_ReleaseExtObjRef(This) \
        (((This)->lpVtbl)->ReleaseExtObjRef(This))
    #define DllMgr_AddLockRef(This) \
        (((This)->lpVtbl)->AddLockRef(This))
    #define DllMgr_ReleaseLockRef(This) \
        (((This)->lpVtbl)->ReleaseLockRef(This))
    #define DllMgr_GetObjRef(This) \
        (((This)->lpVtbl)->GetObjRef(This))
    #define DllMgr_GetExtObjRef(This) \
        (((This)->lpVtbl)->GetExtObjRef(This))
    #define DllMgr_GetLockRef(This) \
        (((This)->lpVtbl)->GetLockRef(This))
    #define DllMgr_GetDllRef(This) \
        (((This)->lpVtbl)->GetDllRef(This))

#endif  //  DllMgr_H

