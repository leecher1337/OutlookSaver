#include "Sdk.h"
#include "ComUtils.h"
#include "StringMgr.h"

//  printf-like helper for IIDs; not thread safe
LPCWSTR
IID_String(const IID* iid) {
    static WCHAR __iidStr[256] = L"";
    LPOLESTR lpIID = NULL;
    HRESULT hr = S_OK;
    WCHAR szKeyName[MAX_PATH] = L"";
    WCHAR szIfaceName[128] = L"";
    DWORD cb;
        
    memset(&__iidStr[0], 0, _countof(__iidStr) * sizeof(WCHAR));

    hr = StringFromIID(iid, (LPOLESTR *)&lpIID);
    if(lpIID) {
        lstrcpynW(__iidStr, lpIID, _countof(__iidStr) - 1);
        CoTaskMemFree(lpIID);

        //  get interface name from registry
        SzStringFormat1(szKeyName, 
                        L"Interface\\%s", 
                        __iidStr
                       );
        cb = (_countof(szIfaceName) - 1) * sizeof(WCHAR);
        if(SHRegGetValueW(HKEY_CLASSES_ROOT, 
                          szKeyName, 
                          L"", 
                          SRRF_RT_REG_SZ, 
                          NULL, 
                          (void *)&szIfaceName, 
                          &cb
                         ) == ERROR_SUCCESS) {
            SzStringAppend(__iidStr, 
                           L" ("
                          );
            SzStringAppend(__iidStr, 
                           szIfaceName
                          );
            SzStringAppend(__iidStr, 
                           L")"
                          );
        }
    }

    return __iidStr;
}
