#include "Sdk.h"
#include "OutlookUtils.h"
#include "ComUtils.h"
#include "StringMgr.h"
#include "MemMgr.h"

static const 
DWORD kAddinFastShutdownBehavior_Default = 0x00000000;

static
VOID
NDAPI
FOutlookMgr_Cleanup(
    OutlookMgr          *This 
) {
    if(This != NULL) {
        OLEnumDesc *curd = This->OutlookEnums;
        while(curd != NULL) {
            OLEnumDesc *ped;
            OLEnumMember *curm, *pem;
            
            ped = curd;
            curd = ped->Next;

            Allocator_FreeRef(&ped->Name);
            curm = ped->Members;
            while(curm != NULL) {
                pem = curm;
                curm = pem->Next;
                
                Allocator_FreeRef(&pem->Name);
                Allocator_FreeRef(&pem);
            }
            Allocator_FreeRef(&ped);
        }

        This->OutlookEnums = NULL;
    }

    return;
}

static
BOOL
NDAPI
FOutlookMgr_ReadMajorVersion(
    OutlookMgr          *This, 
    IDispatch           *Application
) {
    BOOL        Result              = FALSE;
    HRESULT     hr                  = S_FALSE;
    IID         iidNull             = IID_NULL;
    LPOLESTR    szName[1]           = { L"Version" };
    DISPID      dispid              = DISPID_UNKNOWN;
    DISPPARAMS  dp                  = {0};
    VARIANT     varVersion;
    WCHAR       szVersion[80]       = L"";
    WCHAR       *szMajorVersion     = NULL;
    long        lMajorVersion       = 0;

    __try {
        VariantInit(&varVersion);

        if(Application == NULL) {
            __leave;
        }
        hr = IDispatch_GetIDsOfNames(Application, 
                                     &iidNull, 
                                     szName,
                                     1,
                                     0,
                                     &dispid
                                    );
        if(FAILED(hr)) {
            __leave;
        }
        hr = IDispatch_Invoke(Application, 
                              dispid, 
                              &iidNull,
                              0,
                              DISPATCH_PROPERTYGET,
                              &dp,
                              &varVersion,
                              NULL,
                              NULL
                             );
        if(V_VT(&varVersion) != VT_BSTR) {
            __leave;
        }
        if(V_BSTR(&varVersion) == NULL) {
            __leave;
        }
        SzStringCopy(szVersion, 
                     V_BSTR(&varVersion)
                    );
        szMajorVersion = SzStringStrTok(szVersion, 
                                        L"."
                                       );
        if(szMajorVersion == NULL) {
            __leave;
        }
        lMajorVersion = _wtoi(szMajorVersion);
        if(lMajorVersion == 0) {
            __leave;
        }
        This->MajorVersion = lMajorVersion;

        Result = TRUE;
    }
    __finally {
        VariantClear(&varVersion);
    }

    return Result;
}

static
BOOL
NDAPI
FOutlookMgr_ReadAddinFastShutdownBehavior(
    OutlookMgr          *This, 
    IDispatch           *Application
) {
    BOOL        Result              = FALSE;
    HKEY        hkOutlookShutdown   = NULL;
    LONG        lkResult            = 0;
    WCHAR       szKeyName[MAX_PATH] = L"";
    DWORD       dwValueType         = 0;
    DWORD       dwOption            = 0;
    DWORD       cbValueSize         = 0;

    __try {
        if(Application == NULL) {
            __leave;
        }
        if(This->MajorVersion == OUTLOOK_MAJOR_VERSION_UNKNOWN) {
            __leave;
        }

        This->AddinFastShutdown = FALSE;

        if(This->MajorVersion >= OUTLOOK_MAJOR_VERSION_2010) {
            
            This->AddinFastShutdown = TRUE;

            swprintf_s(szKeyName, 
                       _countof(szKeyName), 
                       L"Software\\Policies\\Microsoft\\Office\\%ld.0\\Outlook\\Options\\Shutdown", 
                       This->MajorVersion
                       );
            lkResult = RegOpenKeyExW(HKEY_CURRENT_USER, 
                                     szKeyName, 
                                     0, 
                                     KEY_QUERY_VALUE, 
                                     &hkOutlookShutdown
                                    );
            if(lkResult == ERROR_SUCCESS) {
                cbValueSize = sizeof(DWORD);
                lkResult = RegQueryValueExW(hkOutlookShutdown, 
                                            L"AddinFastShutdownBehavior", 
                                            NULL, 
                                            &dwValueType, 
                                            (LPBYTE)&dwOption, 
                                            &cbValueSize
                                           );
                if(dwValueType == REG_DWORD) {
                    This->AddinFastShutdown = dwOption == kAddinFastShutdownBehavior_Default;
                }
            }
        }

        Result = TRUE;
    }
    __finally {
        if(hkOutlookShutdown != NULL) {
            RegCloseKey(hkOutlookShutdown);
        }
    }

    return Result;
}

static
BOOL
NDAPI
FOutlookMgr_GetMajorVersion(
    OutlookMgr          *This, 
    LONG                *MajorVersion
) {
    BOOL Result = FALSE;

    __try {
        if(This == NULL || MajorVersion == NULL) {
            __leave;
        }
        if(This->MajorVersion == OUTLOOK_MAJOR_VERSION_UNKNOWN) {
            __leave;
        }

        *MajorVersion = This->MajorVersion;
        Result = TRUE;
    }
    __finally {
    }

    return Result;
}

static
BOOL
NDAPI
FOutlookMgr_GetAddinFastShutdown(
    OutlookMgr          *This, 
    BOOL                *AddinFastShutdown
) {
    BOOL Result = FALSE;

    __try {
        if(This == NULL || AddinFastShutdown == NULL) {
            __leave;
        }
        if(This->AddinFastShutdown == (BOOL)-1) {
            __leave;
        }

        *AddinFastShutdown = This->AddinFastShutdown;
        Result = TRUE;
    }
    __finally {
    }

    return Result;
}

static
BOOL
NDAPI
FOutlookMgr_GetProp_IDispatch(
    OutlookMgr          *This, 
    IDispatch           *Object, 
    LPCWSTR             PropName, 
    IDispatch           **Property
) {
    BOOL        Result              = FALSE;
    HRESULT     hr                  = S_FALSE;
    IID         iidNull             = IID_NULL;
    LPOLESTR    szName[1]           = { NULL };
    DISPID      dispid              = DISPID_UNKNOWN;
    DISPPARAMS  dp                  = {0};
    VARIANT     varProperty;

    __try {
        VariantInit(&varProperty);

        if(Object == NULL || PropName == NULL || Property == NULL) {
            __leave;
        }
        *Property = NULL;

        szName[0] = (LPOLESTR)PropName;
        hr = IDispatch_GetIDsOfNames(Object, 
                                     &iidNull, 
                                     szName,
                                     1,
                                     0,
                                     &dispid
                                    );
        if(FAILED(hr)) {
            __leave;
        }
        hr = IDispatch_Invoke(Object, 
                              dispid, 
                              &iidNull,
                              0,
                              DISPATCH_PROPERTYGET,
                              &dp,
                              &varProperty,
                              NULL,
                              NULL
                             );
        if(V_VT(&varProperty) != VT_DISPATCH) {
            __leave;
        }
        if(V_DISPATCH(&varProperty) == NULL) {
            __leave;
        }

        hr = IDispatch_QueryInterface(V_DISPATCH(&varProperty), 
                                      &IID_IDispatch, 
                                      (void **)Property
                                     );

        Result = TRUE;
    }
    __finally {
        VariantClear(&varProperty);
    }

    return Result;
    UNREFERENCED_PARAMETER(This);
}

static
HRESULT
NDAPI
FOutlookMgr_Unadvise(
    OutlookMgr          *This, 
    IDispatch           *Object, 
    const IID           *EventDIID, 
    DWORD               *CookieID
) {
    HRESULT hr = S_FALSE;

    IConnectionPointContainer   *pCPC = NULL;
    IConnectionPoint            *pCP  = NULL;

    __try {
        if(Object == NULL 
        || EventDIID == NULL 
        || CookieID == NULL
        ) {
            hr = E_POINTER;
            __leave;
        }

        if(*CookieID == INVALID_ADVISE_COOKIE_ID) {
            hr = S_FALSE;
            __leave;
        }

        hr = IDispatch_QueryInterface(Object, 
                                      &IID_IConnectionPointContainer, 
                                      (void **)&pCPC
                                     );
        if(FAILED(hr)) {
            __leave;
        }
        if(pCPC == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IConnectionPointContainer_FindConnectionPoint(pCPC, 
                                                           EventDIID, 
                                                           &pCP
                                                          );
        if(FAILED(hr)) {
            __leave;
        }
        if(pCP == NULL) {
            hr = E_UNEXPECTED;
            __leave;
        }

        hr = IConnectionPoint_Unadvise(pCP, 
                                       *CookieID
                                      );
        if(FAILED(hr)) {
            __leave;
        }

        *CookieID = INVALID_ADVISE_COOKIE_ID;
        hr = S_OK;
    }
    __finally {
    }

    return hr;
    UNREFERENCED_PARAMETER(This);
}


static
HRESULT
NDAPI
FOutlookMgr_FindEnumMemberByName(
    OutlookMgr          *This, 
    LPCWSTR             EnumName, 
    LPCWSTR             MemberName, 
    int                 *Value
) {
    HRESULT     hr              = E_FAIL;
    HMODULE     hOL             = NULL;
    WCHAR       szOLB[MAX_PATH] = L"";
    ITypeLib    *pTypeLib       = NULL;
    UINT        c;
    UINT        cTypes          = 0;

    if(This == NULL) {
        return E_UNEXPECTED;
    }
    if(EnumName == NULL 
    || MemberName == NULL
    || Value == NULL) {
        return E_INVALIDARG;
    }

    //  first try to find it
    if(This->OutlookEnums != NULL) {
        OLEnumDesc* ed;

        for(ed = This->OutlookEnums; ed != NULL; ed = ed->Next) {
            if(ed->Name && wcscmp(ed->Name, EnumName) == 0) {
                OLEnumMember* em;

                for(em = ed->Members; em != NULL; em = em->Next) {
                    if(em->Name && wcscmp(em->Name, MemberName) == 0) {
                        //  found
                        if(em->valid) {
                            *Value = em->Value;
                            return S_OK;
                        }
                        else {
                            return S_FALSE;
                        }
                    }
                }
            }
        }
    }

    //  not found; enumerate it and store it

    __try {
        hOL = GetModuleHandleW(L"OUTLOOK.EXE");
        if(hOL == NULL) {
            __leave;
        }

        if(GetModuleFileName(hOL, szOLB, MAX_PATH) == 0) {
            __leave;
        }

        PathRemoveFileSpecW(szOLB);
        PathAppendW(szOLB, L"MSOUTL.OLB");

        hr = LoadTypeLib(szOLB, &pTypeLib);
        if(pTypeLib == NULL) {
            __leave;
        }

        cTypes = ITypeLib_GetTypeInfoCount(pTypeLib);
        for(c = 0; c < cTypes; c++) {
            TYPEKIND typeInfoKind;
            hr = ITypeLib_GetTypeInfoType(pTypeLib, 
                                          c, 
                                          &typeInfoKind
                                         );
            if(SUCCEEDED(hr)) {
                if(typeInfoKind == TKIND_ENUM) {
                    BSTR bsName = NULL;

                    hr = ITypeLib_GetDocumentation(pTypeLib, 
                                                   c, 
                                                   &bsName, 
                                                   NULL, 
                                                   NULL, 
                                                   NULL);
                    if(bsName 
                    && wcscmp(bsName, EnumName) == 0) {
                        ITypeInfo* pTI = NULL;

                        hr = ITypeLib_GetTypeInfo(pTypeLib, 
                                                  c, 
                                                  &pTI
                                                 );
                        if(pTI != NULL) {
                            TYPEATTR* pAttr = NULL;
                            hr = ITypeInfo_GetTypeAttr(pTI, 
                                                       &pAttr
                                                      );
                            if(pAttr != NULL) {
                                UINT v;
                                for(v = 0; v < pAttr->cVars; v++) {
                                    VARDESC* varDesc = NULL;
                                    hr = ITypeInfo_GetVarDesc(pTI, 
                                                              v, 
                                                              &varDesc
                                                             );
                                    if(varDesc != NULL) {
                                        if(varDesc->varkind == VAR_CONST) {
                                            BSTR memberName = NULL;

                                            hr = ITypeInfo_GetDocumentation(pTI, 
                                                                            varDesc->memid,
                                                                            &memberName, 
                                                                            NULL, 
                                                                            NULL, 
                                                                            NULL
                                                                           );
                                            if(memberName) {
                                                if(varDesc->lpvarValue != NULL) {
                                                    if(V_VT(varDesc->lpvarValue) == VT_I4) {
                                                        //  add enum name/member to collection
                                                        OLEnumDesc* ped = NULL;
                                                        OLEnumMember* pem = NULL;

                                                        if(This->OutlookEnums != NULL) {
                                                            OLEnumDesc* ed;

                                                            for(ed = This->OutlookEnums; 
                                                                ed != NULL && ped == NULL; 
                                                                ed = ed->Next
                                                            ) {
                                                                if(ed->Name 
                                                                && wcscmp(ed->Name, EnumName) == 0) {
                                                                    ped = ed;
                                                                }
                                                            }
                                                        }

                                                        //  if enum does not exists, create it
                                                        if(ped == NULL) {
                                                            Allocator_AllocRef(sizeof(OLEnumDesc), 
                                                                               &ped
                                                                              );
                                                            if(ped != NULL) {
                                                                PszStringDup(&ped->Name, bsName);
                                                                ped->Members = NULL;
                                                                ped->Next = NULL;
                                                            }

                                                            if(This->OutlookEnums == NULL) {
                                                                This->OutlookEnums = ped;
                                                            }
                                                            else {
                                                                OLEnumDesc* ed = This->OutlookEnums;
                                                                while(ed->Next != NULL) {
                                                                    ed = ed->Next;
                                                                }
                                                                ed->Next = ped;
                                                            }
                                                        }

                                                        //  now add member
                                                        Allocator_AllocRef(sizeof(OLEnumMember), 
                                                                            &pem
                                                                            );
                                                        if(pem != NULL) {
                                                            PszStringDup(&pem->Name, memberName);
                                                            pem->Value = V_I4(varDesc->lpvarValue);
                                                            pem->valid = TRUE;
                                                            pem->Next = NULL;
                                                        }

                                                        if(ped->Members == NULL) {
                                                            ped->Members = pem;
                                                        }
                                                        else {
                                                            OLEnumMember* em = ped->Members;
                                                            while(em->Next != NULL) {
                                                                em = em->Next;
                                                            }
                                                            em->Next = pem;
                                                        }
                                                    }
                                                }
                                            }

                                            if(memberName) {
                                                SysFreeString(memberName);
                                            }
                                        }

                                        ITypeInfo_ReleaseVarDesc(pTI, 
                                                                 varDesc
                                                                );
                                    }
                                }

                                ITypeInfo_ReleaseTypeAttr(pTI, pAttr);
                            }

                            ITypeInfo_Release(pTI);
                        }
                    }

                    if(bsName) {
                        SysFreeString(bsName);
                    }
                }
            }
        }
    }
    __finally {
        if(pTypeLib != NULL) {
            ITypeLib_Release(pTypeLib);
        }
    }

    if(This->OutlookEnums != NULL) {
        OLEnumDesc* ed;

        for(ed = This->OutlookEnums; ed != NULL; ed = ed->Next) {
            if(ed->Name && wcscmp(ed->Name, EnumName) == 0) {
                OLEnumMember* em;

                for(em = ed->Members; em != NULL; em = em->Next) {
                    if(em->Name && wcscmp(em->Name, MemberName) == 0) {
                        //  found
                        if(em->valid) {
                            *Value = em->Value;
                            return S_OK;
                        }
                        else {
                            return S_FALSE;
                        }
                    }
                }
            }
        }
    }

    return E_NOT_SET;
}

static
struct OutlookMgrVtbl
__OutlookMgrVtbl = {
    &FOutlookMgr_Cleanup, 
    &FOutlookMgr_ReadMajorVersion, 
    &FOutlookMgr_ReadAddinFastShutdownBehavior, 
    &FOutlookMgr_GetMajorVersion, 
    &FOutlookMgr_GetAddinFastShutdown, 
    &FOutlookMgr_GetProp_IDispatch, 
    &FOutlookMgr_Unadvise, 
    &FOutlookMgr_FindEnumMemberByName, 
};

static
struct OutlookMgr
__OutlookMgr = { 
    &__OutlookMgrVtbl, 

    OUTLOOK_MAJOR_VERSION_UNKNOWN, 
    (BOOL)-1, 

    NULL
};

OutlookMgr*
OutlookMgr_GetObject(
    VOID
) {
    return &__OutlookMgr;
}
