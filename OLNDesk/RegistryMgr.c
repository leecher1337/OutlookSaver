#include "Sdk.h"
#include "StringMgr.h"
#include "ComUtils.h"
#include "DllMgr.h"
#include "RegistryMgr.h"
#include "SecurityMgr.h"
#include "Factory.h"
#include "resource.h"

// {1B918CB4-F1CF-43F3-8267-70B8BCCA3DAC}
static const 
CLSID
CLSID_OLNDesk = { 
    0x1b918cb4, 
    0xf1cf, 0x43f3, 
    { 0x82, 0x67, 0x70, 0xb8, 
      0xbc, 0xca, 0x3d, 0xac
    }
};

static 
LPCWSTR
ProgID_OLNDesk = L"Saver.OutlookAddin";

static
LPCWSTR
VersionedProgID_OLNDesk = L"Saver.OutlookAddin.1";

static 
HRESULT
FRegistryMgr_RegisterServer_COM(
    RegistryMgr	        *This,
    BOOL			    fRegister
) {
    HRESULT  hr                         = SELFREG_E_CLASS;
    HRESULT  hrRes                      = S_FALSE;
    CLSID    clsid                      = CLSID_NULL;
    LPOLESTR lpCLSID                    = NULL;
    WCHAR    ProgID[MAX_PATH]           = L"";
    WCHAR    VersionedProgID[MAX_PATH]  = L"";
    HKEY	 hkCLSID                    = NULL;
    HKEY	 hkCLSIDInproc              = NULL;
    HKEY     hkProgID                   = NULL;
    HKEY     hkProgIDCLSID              = NULL;
    HKEY     hkProgIDCurVer             = NULL;
    HKEY     hkVersionedProgID          = NULL;
    HKEY     hkVersionedProgIDCLSID     = NULL;
    WCHAR	 szKeyName[_MAX_PATH + 1]   = L"";
    WCHAR	 szValueName[_MAX_PATH + 1] = L"";
    WCHAR	 szValue[_MAX_PATH + 1]     = L"";
    WCHAR	 szDllPath[_MAX_PATH + 1]   = L"";
    DWORD	 dwDisposition              = 0;
    DWORD	 dwRetVal                   = ERROR_SUCCESS;
    size_t   cch                        = 0;

    if(fRegister) {
        __try {
            //  retrieve dll path for subsequent use
            if(GetModuleFileNameW(
                DllMgr_GetObject()->Instance, 
                szDllPath, 
                _countof(szDllPath)
               ) == 0) {
                dwRetVal = GetLastError();
                __leave;
            }

            //  register COM server
            hrRes = RegistryMgr_GetClassID(This, 
                                           &clsid
                                          );
            if(FAILED(hrRes)) {
                __leave;
            }
            hrRes = StringFromCLSID(&clsid, 
                                    &lpCLSID
                                   );
            if(FAILED(hrRes)) {
                __leave;
            }
            PszStringLengthEx(lpCLSID, 
                              MAX_INTERFACE_STRING_LENGTH - 1, 
                              &cch
                             );
            if(lpCLSID == NULL || cch == 0) {
                __leave;
            }
            hrRes = RegistryMgr_GetProgID(This, 
                                          ProgID, 
                                          _countof(ProgID)
                                         );
            if(FAILED(hrRes)) {
                __leave;
            }
            hrRes = RegistryMgr_GetVersionedProgID(This, 
                                                   VersionedProgID, 
                                                   _countof(VersionedProgID)
                                                  );
            if(FAILED(hrRes)) {
                __leave;
            }

                //  make key name
            SzStringFormat1(szKeyName, 
                            L"CLSID\\%s", 
                            lpCLSID
                           );
                //  create key
            dwRetVal = RegCreateKeyExW(HKEY_CLASSES_ROOT, 
                                       szKeyName, 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkCLSID, 
                                       &dwDisposition
                                      );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  check if key was really created and not just opened
            if(dwDisposition == REG_OPENED_EXISTING_KEY) {
                //  key already exists
                __leave;
            }
                //  set description
            SzStringCopy(szValueName, 
                         L""
                        );
            SzStringCopy(szValue, 
                         L""
                        );
            if(LoadStringW(
                DllMgr_GetObject()->Instance, 
                IDS_DESCRIPTION, 
                szValue, 
                _countof(szValue)
               ) == 0) {
                __leave;
            }
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkCLSID, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  create Inproc server key
            dwRetVal = RegCreateKeyExW(hkCLSID, 
                                       L"InProcServer32", 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkCLSIDInproc, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  dll server path
            SzStringCopy(szValueName, 
                         L""
                         );
            SzStringCopy(szValue, 
                         szDllPath
                        );
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkCLSIDInproc, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  threading model
            SzStringCopy(szValueName, 
                         L"ThreadingModel"
                        );
            SzStringCopy(szValue, 
                         L"Apartment"
                         );
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkCLSIDInproc, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

            //  ProgID
            SzStringFormat1(szKeyName, 
                            L"%s",
                            ProgID
                           ); 
            dwRetVal = RegCreateKeyExW(HKEY_CLASSES_ROOT, 
                                       szKeyName, 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkProgID, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
            if(dwDisposition == REG_OPENED_EXISTING_KEY) {
                //  key already exists
                __leave;
            }
                //  set description
            SzStringCopy(szValueName, 
                         L""
                        );
            SzStringCopy(szValue, 
                         L""
                         );
            if(LoadStringW(
                DllMgr_GetObject()->Instance, 
                IDS_DESCRIPTION_PROGID, 
                szValue, 
                _countof(szValue)) == 0) {
                __leave;
            }
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkProgID, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  ProgID CLSID key
            dwRetVal = RegCreateKeyExW(hkProgID, 
                                       L"CLSID", 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkProgIDCLSID, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  CLSID
            SzStringCopy(szValueName, 
                         L""
                        );
            SzStringCopy(szValue, 
                         lpCLSID
                        );
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkProgIDCLSID, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  ProgID CurVer key
            dwRetVal = RegCreateKeyExW(hkProgID, 
                                       L"CurVer", 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkProgIDCurVer, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
            SzStringCopy(szValueName, 
                         L""
                        );
            SzStringCopy(szValue, 
                         VersionedProgID
                        );
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkProgIDCurVer, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

            //  versioned ProgID
            SzStringCopy(szKeyName, 
                         VersionedProgID
                        );
            dwRetVal = RegCreateKeyExW(HKEY_CLASSES_ROOT, 
                                       szKeyName, 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkVersionedProgID, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
            if(dwDisposition == REG_OPENED_EXISTING_KEY) {
                //  key already exists
                __leave;
            }
                //  set description
            SzStringCopy(szValueName, 
                         L""
                        );
            SzStringCopy(szValue, 
                         L""
                        );
            if(LoadStringW(
                DllMgr_GetObject()->Instance, 
                IDS_DESCRIPTION_PROGID, 
                szValue, 
                _countof(szValue)) == 0) {
                __leave;
            }
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkVersionedProgID, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  ProgID CLSID key
            dwRetVal = RegCreateKeyExW(hkVersionedProgID, 
                                       L"CLSID", 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkVersionedProgIDCLSID, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  CLSID
            SzStringCopy(szValueName, 
                         L""
                        );
            SzStringCopy(szValue, 
                         lpCLSID
                        );
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkVersionedProgIDCLSID, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }


            //  success
            hr = S_OK;
        }
        __finally {
            if(lpCLSID != NULL) {
                CoTaskMemFree(lpCLSID);
                lpCLSID = NULL;
            }

            RegistryMgr_CloseKey(This, 
                                 &hkCLSIDInproc
                                );
            RegistryMgr_CloseKey(This, 
                                 &hkCLSID
                                );
            RegistryMgr_CloseKey(This, 
                                 &hkVersionedProgIDCLSID
                                );
            RegistryMgr_CloseKey(This, 
                                 &hkVersionedProgID
                                );
            RegistryMgr_CloseKey(This, 
                                 &hkProgIDCLSID
                                );
            RegistryMgr_CloseKey(This, 
                                 &hkProgIDCurVer
                                );
            RegistryMgr_CloseKey(This, 
                                 &hkProgID
                                );
        }
    }
    else {
        //  unregister

        __try {
            //  deregister COM server
                //  CLSID
            hrRes = RegistryMgr_GetClassID(This, 
                                           &clsid
                                          );
            if(FAILED(hrRes)) {
                __leave;
            }
            hrRes = StringFromCLSID(&clsid, 
                                    &lpCLSID
                                   );
            if(FAILED(hrRes)) {
                __leave;
            }
            PszStringLengthEx(lpCLSID, 
                              MAX_INTERFACE_STRING_LENGTH - 1, 
                              &cch
                             );
            if(lpCLSID == NULL || cch == 0) {
                __leave;
            }
                //  ProgID
            hrRes = RegistryMgr_GetProgID(This, 
                                          ProgID, 
                                          _countof(ProgID)
                                         );
            if(FAILED(hrRes)) {
                __leave;
            }
            hrRes = RegistryMgr_GetVersionedProgID(This, 
                                                   VersionedProgID, 
                                                   _countof(VersionedProgID)
                                                  );
            if(FAILED(hrRes)) {
                __leave;
            }

            //  remove keys
                //  ProgID
            SzStringCopy(szKeyName, 
                         ProgID
                        );
            dwRetVal = RegistryMgr_DeleteKey(This, 
                                             HKEY_CLASSES_ROOT, 
                                             szKeyName
                                            );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  versioned ProgID
            SzStringCopy(szKeyName, 
                         VersionedProgID
                        );
            dwRetVal = RegistryMgr_DeleteKey(This, 
                                             HKEY_CLASSES_ROOT, 
                                             szKeyName
                                            );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  CLSID
            SzStringFormat1(szKeyName, 
                            L"CLSID\\%s", 
                            lpCLSID
                           );
            dwRetVal = RegistryMgr_DeleteKey(This, 
                                             HKEY_CLASSES_ROOT, 
                                             szKeyName
                                            );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

            //  success
            hr = S_OK;
        }
        __finally {
        }
    }

    return hr;
}

static 
HRESULT
FRegistryMgr_RegisterServer_OutlookAddin(
    RegistryMgr	        *This,
    BOOL			    fRegister, 
    BOOL			    fAllUsers
) {
    HRESULT  hr                         = SELFREG_E_CLASS;
    HRESULT  hrRes                      = S_FALSE;
    HKEY     hkParent                   = NULL;
    HKEY     hkAddin                    = NULL;
    WCHAR    ProgID[42]                 = L"";
    WCHAR	 szKeyName[_MAX_PATH + 1]   = L"";
    WCHAR	 szValueName[_MAX_PATH + 1] = L"";
    WCHAR	 szValue[_MAX_PATH + 1]     = L"";
    DWORD    dwValue                    = 0;
    DWORD	 dwDisposition              = 0;
    DWORD	 dwRetVal                   = ERROR_SUCCESS;

    __try {
        hkParent = fAllUsers 
                 ? HKEY_LOCAL_MACHINE 
                 : HKEY_CURRENT_USER
                 ;

        hrRes = RegistryMgr_GetProgID(This, ProgID, _countof(ProgID));
        if(FAILED(hrRes)) {
            __leave;
        }

        if(fRegister) {

                //  create key
            SzStringFormat1(szKeyName, 
                            L"Software\\Microsoft\\Office\\Outlook\\Addins\\%s", 
                            ProgID
                           );
            dwRetVal = RegCreateKeyExW(hkParent, 
                                       szKeyName, 
                                       0, 
                                       NULL, 
                                       0, 
                                       KEY_READ | KEY_WRITE, 
                                       NULL, 
                                       &hkAddin, 
                                       &dwDisposition);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
                //  check if key was really created and not just opened
            if(dwDisposition == REG_OPENED_EXISTING_KEY) {
                //  key already exists
                __leave;
            }

                //  friendly name
            SzStringCopy(szValueName, 
                         L"FriendlyName"
                        );
            SzStringCopy(szValue, 
                         L""
                        );
            if(LoadStringW(
                DllMgr_GetObject()->Instance, 
                IDS_FRIENDLYNAME, 
                szValue, 
                _countof(szValue)) == 0) {
                __leave;
            }
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkAddin, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

                //  set description
            SzStringCopy(szValueName, 
                         L"Description"
                        );
            SzStringCopy(szValue, 
                         L""
                         );
            if(LoadStringW(
                DllMgr_GetObject()->Instance, 
                IDS_DESCRIPTION, 
                szValue, 
                _countof(szValue)) == 0) {
                __leave;
            }
            dwRetVal = RegistryMgr_SetValueSz(This, 
                                              hkAddin, 
                                              szValueName, 
                                              szValue
                                             );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

                //  load behavior
            SzStringCopy(szValueName, 
                         L"LoadBehavior"
                        );
            dwValue = LOAD_BEHAVIOR_CONNECTED 
                    | LOAD_BEHAVIOR_LOAD_AT_STARTUP;
            dwRetVal = RegistryMgr_SetValueDword(This, 
                                                 hkAddin, 
                                                 szValueName, 
                                                 dwValue
                                                );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

                //  shutdown notification      
            SzStringCopy(szValueName, 
                         L"RequireShutdownNotification"
                        );
            dwValue = SHUTDOWNNOTIFICATION_REQUIRE;
            dwRetVal = RegistryMgr_SetValueDword(This, 
                                                 hkAddin, 
                                                 szValueName, 
                                                 dwValue
                                                );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

                //  command line safe
            SzStringCopy(szValueName, 
                         L"CommandLineSafe"
                        );
            dwValue = COMMANDLINESAFE_NO;
            dwRetVal = RegistryMgr_SetValueDword(This, 
                                                 hkAddin, 
                                                 szValueName, 
                                                 dwValue
                                                );
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }

            hr = S_OK;
        }
        else {
            //  delete key
            SzStringFormat1(szKeyName, 
                            L"Software\\Microsoft\\Office\\Outlook\\Addins\\%s", 
                            ProgID
                           );
            dwRetVal = SHDeleteKeyW(hkParent, 
                                    szKeyName);
            if(dwRetVal != ERROR_SUCCESS) {
                __leave;
            }
        }

        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_RegisterServer(
    RegistryMgr	        *This
) {
    HRESULT hr          = SELFREG_E_CLASS;
    HRESULT hrRes       = S_FALSE;
    BOOL fIsUserAdmin   = FALSE;

    __try {

        if(!SecurityMgr_IsUserAdmin(SecurityMgr_GetObject(), 
                                    &fIsUserAdmin
                                   )) {
            __leave;
        }

        //  register COM server
        hrRes = FRegistryMgr_RegisterServer_COM(This, 
                                                TRUE
                                               );
        if(hrRes != S_OK) {
            __leave;
        }

        //  outlook addin registration
        hrRes = FRegistryMgr_RegisterServer_OutlookAddin(This, 
                                                         TRUE, 
                                                         fIsUserAdmin
                                                        );
        if(hrRes != S_OK) {
            __leave;
        }

        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_UnregisterServer(
    RegistryMgr	        *This
) {
    HRESULT	hr = SELFREG_E_CLASS;
    BOOL fIsUserAdmin = FALSE;

    __try {
        if(!SecurityMgr_IsUserAdmin(SecurityMgr_GetObject(), 
                                    &fIsUserAdmin
                                   )) {
            __leave;
        }

        //  outlook addin deregistration
        hr = FRegistryMgr_RegisterServer_OutlookAddin(This, 
                                                      FALSE, 
                                                      fIsUserAdmin
                                                     );
        if(hr != S_OK) {
            __leave;
        }

        //  COM server deregistration
        hr = FRegistryMgr_RegisterServer_COM(This, 
                                             FALSE
                                            );
        if(hr != S_OK) {
            __leave;
        }

        /* all ok */
        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_GetClassObject(
    RegistryMgr	        *This,
    REFCLSID		    rclsid, 
    REFIID			    riid, 
    LPVOID			    *ppv
) {
    HRESULT			hr		= S_FALSE;
    XClassFactory	*pCF	= NULL;
    IClassFactory   *piCF	= NULL;

    _ASSERTE(This != NULL);
    if(This == NULL) {
        return E_UNEXPECTED;
    }

    //  check return pointer validity
    _ASSERTE(ppv != NULL);
    if(ppv == NULL) {
        return E_POINTER;
    }
    *ppv = NULL;

    hr = CLASS_E_CLASSNOTAVAILABLE;
    if(CLSID_IsEqual(rclsid, &CLSID_OLNDesk)) {

        //  create class factory if needed
        hr = XClassFactory_Create(&pCF);
        if(FAILED(hr)) {
            return hr;
        }
        if(pCF == NULL) {
            return E_OUTOFMEMORY;
        }

        piCF = &(pCF->iClassFactory);

        hr = IClassFactory_QueryInterface(piCF, riid, ppv);
        IClassFactory_Release(piCF);
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_CanUnloadNow(
    RegistryMgr	        *This
) {
    HRESULT hr = S_FALSE;

    __try {
        if(This == NULL) {
            __leave;
        }

        if(DllMgr_GetDllRef(DllMgr_GetObject()) == 0) {
            hr = S_OK;
        }
    }
    __finally {
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_GetClassID(
    RegistryMgr	        *This, 
    CLSID               *pclsid
) {
    HRESULT hr = S_FALSE;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            hr = E_FAIL;
            __leave;
        }

        if(pclsid == NULL) {
            hr = E_FAIL;
            __leave;
        }

        CopyMemory(pclsid, 
                   &CLSID_OLNDesk, 
                   sizeof(CLSID)
                  );	    
        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_GetProgID(
    RegistryMgr	        *This, 
    LPWSTR              ProgID, 
    int                 cch
) {
    HRESULT hr = S_FALSE;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            hr = E_FAIL;
            __leave;
        }

        if(ProgID == NULL || cch == 0) {
            hr = E_FAIL;
            __leave;
        }

        PszStringCopy(ProgID, 
                      cch, 
                      ProgID_OLNDesk
                     );
        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

static 
HRESULT
NDAPI
FRegistryMgr_GetVersionedProgID(
    RegistryMgr	        *This, 
    LPWSTR              ProgID, 
    int                 cch
) {
    HRESULT hr = S_FALSE;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            hr = E_FAIL;
            __leave;
        }

        if(ProgID == NULL || cch == 0) {
            hr = E_FAIL;
            __leave;
        }

        PszStringCopy(ProgID, 
                      cch, 
                      VersionedProgID_OLNDesk
                     );
        hr = S_OK;
    }
    __finally {
    }

    return hr;
}

static 
LSTATUS
NDAPI
FRegistryMgr_SetValueSz(
    RegistryMgr	        *This, 
    HKEY                RegistryKey, 
    LPCWSTR             ValueName,  
    LPCWSTR             Value
) {
    LSTATUS Result = ERROR_SUCCESS;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        if(RegistryKey == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }
        if(ValueName == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }
        if(Value == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        Result = RegSetValueExW(RegistryKey, 
                                ValueName, 
                                0, 
                                REG_SZ, 
                                (CONST BYTE *)Value, 
                                (lstrlenW(Value) + 1) * sizeof(WCHAR)
                               );
    }
    __finally {
    }

    return Result;
}

static 
LSTATUS
NDAPI
FRegistryMgr_SetValueDword(
    RegistryMgr	        *This, 
    HKEY                RegistryKey, 
    LPCWSTR             ValueName,  
    DWORD               Value
) {
    LSTATUS Result = ERROR_SUCCESS;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        if(RegistryKey == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }
        if(ValueName == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        Result = RegSetValueExW(RegistryKey, 
                                ValueName, 
                                0, 
                                REG_DWORD, 
                                (CONST BYTE *)&Value, 
                                sizeof(Value)
                               );
    }
    __finally {
    }

    return Result;
}

static 
LSTATUS
NDAPI
FRegistryMgr_DeleteKey(
    RegistryMgr	        *This, 
    HKEY                RegistryKey, 
    LPCWSTR             KeyName
) {
    LSTATUS Result = ERROR_SUCCESS;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        if(RegistryKey == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }
        if(KeyName == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        Result = SHDeleteKeyW(RegistryKey, 
                              KeyName
                             );
    }
    __finally {
    }

    return Result;
}

static 
LSTATUS
NDAPI
FRegistryMgr_CloseKey(
    RegistryMgr	        *This, 
    HKEY                *RegistryKey
) {
    LSTATUS Result = ERROR_SUCCESS;

    __try {
        _ASSERTE(This != NULL);
        if(This == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        if(RegistryKey == NULL) {
            Result = ERROR_INVALID_PARAMETER;
            __leave;
        }

        Result = RegCloseKey(*RegistryKey);
        if(Result != ERROR_SUCCESS) {
            __leave;
        }
        *RegistryKey = NULL;
    }
    __finally {
    }

    return Result;
}

static
struct RegistryMgrVtbl
__RegistryMgrVtbl = {
    &FRegistryMgr_RegisterServer,
    &FRegistryMgr_UnregisterServer,
    &FRegistryMgr_GetClassObject,
    &FRegistryMgr_CanUnloadNow, 
    &FRegistryMgr_GetClassID,
    &FRegistryMgr_GetProgID, 
    &FRegistryMgr_GetVersionedProgID, 
    &FRegistryMgr_SetValueSz,
    &FRegistryMgr_SetValueDword,
    &FRegistryMgr_DeleteKey,
    &FRegistryMgr_CloseKey,
};

static
struct RegistryMgr
__RegistryMgr = { 
    &__RegistryMgrVtbl, 
    0L
};

RegistryMgr*
RegistryMgr_GetObject(
    VOID
) {
    return &__RegistryMgr;
}

