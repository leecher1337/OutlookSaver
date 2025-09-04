#ifndef MemMgr_H
#define MemMgr_H

    typedef struct Allocator Allocator;

    typedef struct AllocatorVtbl {
        PVOID (NDAPI *Alloc)(
            Allocator   *pAllocator, 
            ULONG       cb
            );
        PVOID (NDAPI *AllocRef)(
            Allocator   *pAllocator, 
            ULONG       cb, 
            PVOID       *ppv
            );
        PVOID (NDAPI *Realloc)(
            Allocator   *pAllocator, 
            PVOID       pv, 
            ULONG       cb
            );
        PVOID (NDAPI *ReallocRef)(
            Allocator   *pAllocator, 
            PVOID       *ppv, 
            ULONG       cb
            );
        VOID  (NDAPI *Free)(
            Allocator   *pAllocator, 
            PVOID       pv
            );
        VOID  (NDAPI *FreeRef)(
            Allocator   *pAllocator, 
            PVOID       *pv
            );
        VOID  (NDAPI *FreeRefCB)(
            Allocator   *pAllocator, 
            PVOID       *pv, 
            VOID        (* PreFreeCallback)(PVOID)
            );
        ULONG (NDAPI *GetSize)(
            Allocator   *pAllocator, 
            PVOID       pv
            );
        void  (NDAPI *Compact)(
            Allocator   *pAllocator
            );
    } AllocatorVtbl;

    struct Allocator {
        const AllocatorVtbl    *lpVtbl;

        BOOL (NDAPI *Initialize)(
            Allocator   *pAllocator, 
            HANDLE		heap
            );
        BOOL (NDAPI *Terminate)(
            Allocator   *pAllocator
            );

        HANDLE	        Heap;
    #ifdef _DEBUG
        _CrtMemState    MemState;
    #endif
    };

    #define Allocator_Alloc(cb) \
        (((Allocator_GetObject()->lpVtbl)->Alloc)(Allocator_GetObject(), (ULONG)(cb)))
    #define Allocator_AllocRef(cb, ppv) \
        (((Allocator_GetObject()->lpVtbl)->AllocRef)(Allocator_GetObject(), (ULONG)(cb), (LPVOID *)(ppv)))
    #define Allocator_Realloc(pv, cb) \
        (((Allocator_GetObject()->lpVtbl)->Realloc)(Allocator_GetObject(), (LPVOID)(pv), (ULONG)(cb)))
    #define Allocator_ReallocRef(ppv, cb) \
        (((Allocator_GetObject()->lpVtbl)->ReallocRef)(Allocator_GetObject(), (ppv), (ULONG)(cb)))
    #define Allocator_Free(pv) \
        (((Allocator_GetObject()->lpVtbl)->Free)(Allocator_GetObject(), (LPVOID)(pv)))
    #define Allocator_FreeRef(ppv) \
        (((Allocator_GetObject()->lpVtbl)->FreeRef)(Allocator_GetObject(), (LPVOID *)(ppv)))
    #define Allocator_FreeRefCB(ppv, pfcb) \
        (((Allocator_GetObject()->lpVtbl)->FreeRefCB)(Allocator_GetObject(), (LPVOID *)(ppv), (pfcb)))
    #define Allocator_GetSize(pv) \
        (((Allocator_GetObject()->lpVtbl)->GetSize)(Allocator_GetObject(), (LPVOID)(pv)))

    #define Allocator_Initialize(Heap) \
        ((Allocator_GetObject()->Initialize)(Allocator_GetObject(), (Heap)))
    #define Allocator_Terminate() \
        ((Allocator_GetObject()->Terminate)(Allocator_GetObject()))

    Allocator*
    Allocator_GetObject(
        VOID
        );

#endif  //  MemMgr_H

