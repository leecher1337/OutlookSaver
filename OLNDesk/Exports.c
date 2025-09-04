#include "Sdk.h"
#include "RegistryMgr.h"

STDAPI
DllRegisterServer(
    VOID
) {
    return RegistryMgr_RegisterServer(RegistryMgr_GetObject());
}

STDAPI
DllUnregisterServer(
    VOID
) {
    return RegistryMgr_UnregisterServer(RegistryMgr_GetObject());
}

STDAPI
DllGetClassObject(
    REFCLSID	rclsid,
    REFIID		riid,
    LPVOID		*ppv
) {
    return RegistryMgr_GetClassObject(RegistryMgr_GetObject(), 
                                      rclsid, 
                                      riid, 
                                      ppv);
}

STDAPI
DllCanUnloadNow(
    VOID
) {
    return RegistryMgr_CanUnloadNow(RegistryMgr_GetObject());
}
