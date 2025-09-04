#ifndef RegistryMgr_H
#define RegistryMgr_H

    //  LoadBehavior constants
    #define LOAD_BEHAVIOR_DISCONNECTED          (0)
    #define LOAD_BEHAVIOR_CONNECTED             (1)
    #define LOAD_BEHAVIOR_LOAD_AT_STARTUP       (2)
    #define LOAD_BEHAVIOR_LOAD_ON_DEMAND        (8)
    #define LOAD_BEHAVIOR_CONNECT_FIRST_TIME    (16)

    //  override events notifications
    #define SHUTDOWNNOTIFICATION_DEFAULT        (0)
    #define SHUTDOWNNOTIFICATION_REQUIRE        (1)

    //  CommandLineSafe
    #define COMMANDLINESAFE_NO                  (0)
    #define COMMANDLINESAFE_YES                 (1)

    typedef interface RegistryMgr RegistryMgr;

    typedef struct RegistryMgrVtbl {
        HRESULT (NDAPI *RegisterServer)(
            RegistryMgr     *This
            );
        HRESULT (NDAPI *UnregisterServer)(
            RegistryMgr     *This
            );
        HRESULT (NDAPI *GetClassObject)(
            RegistryMgr     *This, 
            REFCLSID		rclsid, 
            REFIID			riid, 
            LPVOID			*ppv
            );
        HRESULT (NDAPI *CanUnloadNow)(
            RegistryMgr     *This
            );
        HRESULT (NDAPI *GetClassID)(
            RegistryMgr     *This, 
            CLSID           *pclsid
            );
        HRESULT (NDAPI *GetProgID)(
            RegistryMgr     *This, 
            LPWSTR          ProgID, 
            int             cch
            );
        HRESULT (NDAPI *GetVersionedProgID)(
            RegistryMgr     *This, 
            LPWSTR          ProgID, 
            int             cch
            );
        LSTATUS (NDAPI *SetValueSz)(
            RegistryMgr     *This, 
            HKEY            RegistryKey, 
            LPCWSTR         ValueName,  
            LPCWSTR         Value
            );
        LSTATUS (NDAPI *SetValueDword)(
            RegistryMgr     *This, 
            HKEY            RegistryKey, 
            LPCWSTR         ValueName,  
            DWORD           Value
            );
        LSTATUS (NDAPI *DeleteKey)(
            RegistryMgr     *This, 
            HKEY            RegistryKey, 
            LPCWSTR         KeyName
            );
        LSTATUS (NDAPI *CloseKey)(
            RegistryMgr     *This, 
            HKEY            *RegistryKey
            );
    } RegistryMgrVtbl;

    struct RegistryMgr {
        const RegistryMgrVtbl   *lpVtbl;
            
        ULONG                   Ref;
    };
    typedef struct RegistryMgr   RegistryMgr;

    RegistryMgr*
    RegistryMgr_GetObject(
        VOID
        );

    //  C macros to avoid lpVtbl
    #define RegistryMgr_RegisterServer(This) \
        (((This)->lpVtbl)->RegisterServer(This))
    #define RegistryMgr_UnregisterServer(This) \
        (((This)->lpVtbl)->UnregisterServer(This))
    #define RegistryMgr_GetClassObject(This, rclsid, riid, ppv) \
        (((This)->lpVtbl)->GetClassObject((This), (rclsid), (riid), (ppv)))
    #define RegistryMgr_CanUnloadNow(This) \
        (((This)->lpVtbl)->CanUnloadNow(This))
    #define RegistryMgr_IncRefCount(This) \
        (((This)->lpVtbl)->IncRefCount(This))
    #define RegistryMgr_DecRefCount(This) \
        (((This)->lpVtbl)->DecRefCount(This))
    #define RegistryMgr_GetClassID(This, pclsid) \
        (((This)->lpVtbl)->GetClassID((This), (pclsid)))
    #define RegistryMgr_GetProgID(This, ProgID, cch) \
        (((This)->lpVtbl)->GetProgID((This), (ProgID), (cch)))
    #define RegistryMgr_GetVersionedProgID(This, ProgID, cch) \
        (((This)->lpVtbl)->GetVersionedProgID((This), (ProgID), (cch)))
    #define RegistryMgr_SetValueSz(This, RegistryKey, ValueName, Value) \
        (((This)->lpVtbl)->SetValueSz((This), (RegistryKey), (ValueName), (Value)))
    #define RegistryMgr_SetValueDword(This, RegistryKey, ValueName, Value) \
        (((This)->lpVtbl)->SetValueDword((This), (RegistryKey), (ValueName), (Value)))
    #define RegistryMgr_DeleteKey(This, RegistryKey, KeyName) \
        (((This)->lpVtbl)->DeleteKey((This), (RegistryKey), (KeyName)))
    #define RegistryMgr_CloseKey(This, RegistryKey) \
        (((This)->lpVtbl)->CloseKey((This), (RegistryKey)))

#endif	/* __regsrv_h */
