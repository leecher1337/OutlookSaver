#include "Sdk.h"
#include "DllMgr.h"

BOOL
WINAPI
DllMain(
    HINSTANCE   hInstance, 
    DWORD       dwReason, 
    LPVOID      pvReserved
) {
    return DllMgr_Main(DllMgr_GetObject(), 
                       hInstance, 
                       dwReason, 
                       pvReserved
                      );	
}
