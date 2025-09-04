#include "Sdk.h"
#include "DllMgr.h"
#include "MemMgr.h"

static
BOOL
NDAPI
FDllMgr_Main(
    DllMgr          *This, 
    HINSTANCE	    hInstance, 
    DWORD		    dwReason, 
    LPVOID          pvReserved
) {
    if(This == NULL) {
        return FALSE;
    }

    switch(dwReason) {
        case DLL_PROCESS_ATTACH:
            This->Instance = hInstance;
            return DllMgr_ProcessAttach(This);

        case DLL_PROCESS_DETACH:
            return DllMgr_ProcessDetach(This);

        case DLL_THREAD_ATTACH:
            return DllMgr_ThreadAttach(This);

        case DLL_THREAD_DETACH:
            return DllMgr_ThreadDetach(This);

        default:
            break;
    }

    return TRUE;
    UNREFERENCED_PARAMETER(pvReserved);
}

static
BOOL
NDAPI 
FDllMgr_ProcessAttach(
    DllMgr          *This
) {
    if(This != NULL) {
        Allocator_Initialize(GetProcessHeap());
        DllMgr_Initialize(This);
    }
    return TRUE;
}

static
BOOL
NDAPI 
FDllMgr_ProcessDetach(
    DllMgr          *This
) {
    if(This != NULL) {
        DllMgr_Uninitialize(This);
        Allocator_Terminate();
    }
    return TRUE;
}

static
BOOL
NDAPI 
FDllMgr_ThreadAttach(
    DllMgr          *This
) {
    return TRUE;
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPI 
FDllMgr_ThreadDetach(
    DllMgr          *This
) {
    return TRUE;
    UNREFERENCED_PARAMETER(This);
}

static
VOID
NDAPI 
FDllMgr_Initialize(
    DllMgr          *This
) {
    return;
    UNREFERENCED_PARAMETER(This);
}

static
VOID
NDAPI 
FDllMgr_Uninitialize(
    DllMgr          *This
) {
    return;
    UNREFERENCED_PARAMETER(This);
}

static
ULONG
NDAPI 
FDllMgr_AddObjRef(
    DllMgr          *This
) {
    return ++This->ObjRef;
}

static
ULONG
NDAPI 
FDllMgr_ReleaseObjRef(
    DllMgr          *This
) {
    return --This->ObjRef;
}

static
ULONG
NDAPI 
FDllMgr_AddExtObjRef(
    DllMgr          *This, 
    PVOID           ExtObj
) {
    if(ExtObj != NULL) {
        return ++This->ExtObjRef;
    }
    return This->ExtObjRef;
}

static
ULONG
NDAPI 
FDllMgr_ReleaseExtObjRef(
    DllMgr          *This
) {
    return --This->ExtObjRef;
}

static
ULONG
NDAPI 
FDllMgr_AddLockRef(
    DllMgr          *This
) {
    return ++This->LockRef;
}

static
ULONG
NDAPI 
FDllMgr_ReleaseLockRef(
    DllMgr          *This
) {
    return --This->LockRef;
}

static
ULONG
NDAPI 
FDllMgr_GetObjRef(
    DllMgr          *This
) {
    return This->ObjRef;
}

static
ULONG
NDAPI 
FDllMgr_GetExtObjRef(
    DllMgr          *This
) {
    return This->ExtObjRef;
}

static
ULONG
NDAPI 
FDllMgr_GetLockRef(
    DllMgr          *This
) {
    return This->LockRef;
}

static
ULONG
NDAPI 
FDllMgr_GetDllRef(
    DllMgr          *This
) {
    return This->ObjRef 
            + This->ExtObjRef 
            + This->LockRef
            ;
}


static const 
struct DllMgrVtbl
__DllMgrVtbl = {
    &FDllMgr_Main, 
    &FDllMgr_ProcessAttach,
    &FDllMgr_ProcessDetach,
    &FDllMgr_ThreadAttach,
    &FDllMgr_ThreadDetach, 
    &FDllMgr_Initialize, 
    &FDllMgr_Uninitialize, 
    &FDllMgr_AddObjRef,
    &FDllMgr_ReleaseObjRef,
    &FDllMgr_AddExtObjRef,
    &FDllMgr_ReleaseExtObjRef,
    &FDllMgr_AddLockRef,
    &FDllMgr_ReleaseLockRef,
    &FDllMgr_GetObjRef,
    &FDllMgr_GetExtObjRef,
    &FDllMgr_GetLockRef,
    &FDllMgr_GetDllRef,
};

static
struct DllMgr
__DllMgr = { 
    &__DllMgrVtbl, 
    NULL, 
    0, 
    0, 
    0
};

DllMgr*
DllMgr_GetObject(
    VOID
) {
    return &__DllMgr;
}
