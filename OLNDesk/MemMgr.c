#include "Sdk.h"
#include "MemMgr.h"

static
PVOID
NDAPI
FAllocator_Alloc(
    Allocator       *pAllocator, 
    ULONG           cb
) {
    if(pAllocator == NULL) {
        return NULL;
    }
    if(pAllocator->Heap == NULL) {
        return NULL;
    }

    return HeapAlloc(pAllocator->Heap, 
                     HEAP_ZERO_MEMORY, 
                     cb
                    );
}

static
PVOID
NDAPI
FAllocator_AllocRef(
    Allocator       *pAllocator, 
    ULONG           cb, 
    PVOID*          ppv
) {
    if(pAllocator == NULL) {
        return NULL;
    }
    if(pAllocator->Heap == NULL) {
        return NULL;
    }

    if(ppv == NULL) {
        return NULL;
    }

    *ppv = HeapAlloc(pAllocator->Heap, 
                     HEAP_ZERO_MEMORY, 
                     cb
                    );
    return *ppv;
}

static
PVOID
NDAPI
FAllocator_Realloc(
    Allocator       *pAllocator, 
    PVOID           pv, 
    ULONG		    cb
) {
    if(pAllocator == NULL) {
        return NULL;
    }
    if(pAllocator->Heap == NULL) {
        return NULL;
    }

    return HeapReAlloc(pAllocator->Heap, 
                       HEAP_ZERO_MEMORY, 
                       pv, 
                       cb
                      );
}

static
PVOID
NDAPI
FAllocator_ReallocRef(
    Allocator       *pAllocator, 
    PVOID           *ppv, 
    ULONG		    cb
) {
    if(pAllocator == NULL) {
        return NULL;
    }
    if(pAllocator->Heap == NULL) {
        return NULL;
    }

    if(ppv == NULL) {
        return NULL;
    }
    *ppv = HeapReAlloc(pAllocator->Heap, 
                       HEAP_ZERO_MEMORY, 
                       *ppv, 
                       cb
                      );
    return *ppv;
}

static
void
NDAPI
FAllocator_Free(
    Allocator       *pAllocator, 
    PVOID           pv
) {
    if(pAllocator == NULL) {
        return;
    }
    if(pAllocator->Heap == NULL) {
        return;
    }

    if(pv == NULL) {
        return;
    }
    HeapFree(pAllocator->Heap, 
             0, 
             pv
            );
    return;
}

static
void
NDAPI
FAllocator_FreeRef(
    Allocator       *pAllocator, 
    PVOID           *ppv
) {
    if(pAllocator == NULL) {
        return;
    }
    if(pAllocator->Heap == NULL) {
        return;
    }

    if(ppv == NULL) {
        return;
    }
    HeapFree(pAllocator->Heap, 
             0, 
             *ppv
            );
    *ppv = NULL;
    return;
}

static
void
NDAPI
FAllocator_FreeRefCB(
    Allocator       *pAllocator, 
    PVOID           *ppv, 
    VOID            (* PreFreeCallback)(PVOID)
) {
    if(pAllocator == NULL) {
        return;
    }
    if(pAllocator->Heap == NULL) {
        return;
    }

    if(ppv == NULL) {
        return;
    }
    if(PreFreeCallback != NULL) {
        (* PreFreeCallback)(*ppv);
    }
    HeapFree(pAllocator->Heap, 
             0, 
             *ppv
            );
    *ppv = NULL;
    return;
}

static
ULONG
NDAPI
FAllocator_GetSize(
    Allocator       *pAllocator, 
    PVOID           pv
) {
    if(pAllocator == NULL) {
        return (ULONG)-1;
    }
    if(pAllocator->Heap == NULL) {
        return (ULONG)-1;
    }

    return (ULONG)HeapSize(pAllocator->Heap, 
                           0, 
                           pv
                          );
}

static
BOOL
NDAPI
FAllocator_Initialize(
    Allocator       *pAllocator, 
    HANDLE		    *Heap
) {
    if(pAllocator == NULL) {
        return FALSE;
    }
    
    pAllocator->Heap = Heap;
    if(pAllocator->Heap == NULL) {
        pAllocator->Heap = HeapCreate(HEAP_NO_SERIALIZE, 
                                      0, 
                                      0
                                     );
    }

#ifdef _DEBUG
    _CrtMemCheckpoint(&pAllocator->MemState);
#endif

    return TRUE;
}

static
BOOL
NDAPI
FAllocator_Terminate(
    Allocator           *pAllocator
) {
    if(pAllocator == NULL) {
        return FALSE;
    }

    if(pAllocator->Heap != NULL) {
#ifdef _DEBUG
        _CrtMemDumpAllObjectsSince(&pAllocator->MemState);
#endif

        if(pAllocator->Heap != GetProcessHeap()) {
            HeapDestroy(pAllocator->Heap);
            pAllocator->Heap = NULL;
        }
    }

    return TRUE;
}

static 
struct AllocatorVtbl
__AllocatorVtbl = {
    &FAllocator_Alloc,
    &FAllocator_AllocRef,
    &FAllocator_Realloc,
    &FAllocator_ReallocRef,
    &FAllocator_Free,
    &FAllocator_FreeRef,
    &FAllocator_FreeRefCB,
    &FAllocator_GetSize
};

static 
struct Allocator 
__Allocator = {
    &__AllocatorVtbl, 
    &FAllocator_Initialize,
    &FAllocator_Terminate,
    NULL
};

Allocator*
Allocator_GetObject(
    VOID
) {
    return &__Allocator;
}
