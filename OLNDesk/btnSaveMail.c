static HRESULT GetReceivedTime(IDispatch* pItem, SYSTEMTIME* outTime) {
    DISPID dispid;
    OLECHAR* propName;
    HRESULT hr;
    DISPPARAMS noArgs;
    VARIANT varTime;

    if (!pItem || !outTime) return E_POINTER;

    propName = L"ReceivedTime";
    hr = pItem->lpVtbl->GetIDsOfNames(pItem, &IID_NULL, &propName, 1, LOCALE_USER_DEFAULT, &dispid);
    if (FAILED(hr)) return hr;

    noArgs.rgvarg = NULL;
    noArgs.rgdispidNamedArgs = NULL;
    noArgs.cArgs = 0;
    noArgs.cNamedArgs = 0;
    VariantInit(&varTime);

    hr = pItem->lpVtbl->Invoke(pItem, dispid, &IID_NULL, LOCALE_USER_DEFAULT,
        DISPATCH_PROPERTYGET, &noArgs, &varTime, NULL, NULL);
    if (SUCCEEDED(hr) && (varTime.vt == VT_DATE)) {
        VariantTimeToSystemTime(varTime.date, outTime);
    }
    VariantClear(&varTime);
    return hr;
}

static void SanitizeFilename(WCHAR* str) {
    for (; *str; ++str) {
        if (*str == L'\\' || *str == L'/' || *str == L':' || *str == L'*' || *str == L'?' || *str == L'"' || *str == L'<' || *str == L'>' || *str == L'|') {
            *str = L' ';
        }
    }
}

BOOL ShowSaveDialog(HWND hwndOwner, LPWSTR pszFileOut, DWORD cchFileOut) {
    OPENFILENAMEW ofn = { 0 };

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwndOwner;
    ofn.lpstrFilter = L"Outlook Message (*.msg)\0*.msg\0All Files\0*.*\0";
    ofn.lpstrFile = pszFileOut;
    ofn.nMaxFile = cchFileOut;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = L"msg";

    return GetSaveFileNameW(&ofn);
}


static HRESULT SaveAsMailItem(IDispatch* pItem, int index) {
    HRESULT hr;
    VARIANT result;
    DISPID dispidSaveAs;
    OLECHAR* methodName;
    DISPPARAMS dispParams;
    VARIANTARG args[2];
    SYSTEMTIME receivedTime;
    WCHAR subject[256];
    DISPID dispidSubject;
    OLECHAR* propSubject;
    VARIANT varSubject;
    DISPPARAMS noArgs = { 0 };
    WCHAR filename[MAX_PATH];
    BSTR bstrPath;
    HANDLE hFile;
    FILETIME ft;

    if (!pItem) return E_POINTER;

    VariantInit(&result);
    methodName = L"SaveAs";

    GetReceivedTime(pItem, &receivedTime);

    StringCchCopyW(subject, 256, L"Mail");
    propSubject = L"Subject";

    hr = pItem->lpVtbl->GetIDsOfNames(pItem, &IID_NULL, &propSubject, 1, LOCALE_USER_DEFAULT, &dispidSubject);
    if (SUCCEEDED(hr)) {
        VariantInit(&varSubject);

        hr = pItem->lpVtbl->Invoke(pItem, dispidSubject, &IID_NULL, LOCALE_USER_DEFAULT,
            DISPATCH_PROPERTYGET, &noArgs, &varSubject, NULL, NULL);
        if (SUCCEEDED(hr) && varSubject.vt == VT_BSTR && varSubject.bstrVal) {
            StringCchCopyW(subject, 256, varSubject.bstrVal);
            SanitizeFilename(subject);
        }
        VariantClear(&varSubject);
    }

    swprintf(filename, MAX_PATH, L"%04d_%02d_%02d_%02d%02d%02d_%s.msg",
        receivedTime.wYear, receivedTime.wMonth, receivedTime.wDay,
        receivedTime.wHour, receivedTime.wMinute, receivedTime.wSecond,
        subject);

    hr = pItem->lpVtbl->GetIDsOfNames(pItem, &IID_NULL, &methodName, 1, LOCALE_USER_DEFAULT, &dispidSaveAs);
    if (SUCCEEDED(hr)) {
        if (ShowSaveDialog(GetActiveWindow(), filename, ARRAYSIZE(filename))) {
            bstrPath = SysAllocString(filename);
            args[1].vt = VT_BSTR;
            args[1].bstrVal = bstrPath;
            args[0].vt = VT_I4;
            args[0].lVal = 3;

            dispParams.cArgs = 2;
            dispParams.rgvarg = args;
            dispParams.rgdispidNamedArgs = NULL;
            dispParams.cNamedArgs = 0;

            hr = pItem->lpVtbl->Invoke(pItem, dispidSaveAs, &IID_NULL, LOCALE_USER_DEFAULT,
                DISPATCH_METHOD, &dispParams, &result, NULL, NULL);
            if (SUCCEEDED(hr)) {
                SystemTimeToFileTime(&receivedTime, &ft);
                hFile = CreateFileW(filename, FILE_WRITE_ATTRIBUTES, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
                if (hFile != INVALID_HANDLE_VALUE) {
                    SetFileTime(hFile, &ft, &ft, &ft);
                    CloseHandle(hFile);
                }
            }
            else {
                WCHAR szMsg[256];

                wsprintf(szMsg, L"Fehler beim Speichern der Nachricht: %08X", hr);
                MessageBox(GetActiveWindow(), szMsg, L"Fehler", MB_ICONEXCLAMATION | MB_OK);
            }
            SysFreeString(bstrPath);
        }
    }

    return hr;

    UNREFERENCED_PARAMETER(index);
}

static BOOL IsMailItem(IDispatch* pItem) {
    DISPID dispidClass;
    OLECHAR* propName;
    HRESULT hr;
    DISPPARAMS noArgs = { 0 };
    VARIANT result;

    if (!pItem) return FALSE;

    propName = L"Class";
    hr = pItem->lpVtbl->GetIDsOfNames(pItem, &IID_NULL, &propName, 1, LOCALE_USER_DEFAULT, &dispidClass);
    if (FAILED(hr)) return FALSE;

    VariantInit(&result);
    hr = pItem->lpVtbl->Invoke(pItem, dispidClass, &IID_NULL, LOCALE_USER_DEFAULT,
        DISPATCH_PROPERTYGET, &noArgs, &result, NULL, NULL);
    if (SUCCEEDED(hr) && result.vt == VT_I4 && result.lVal == 43) {
        VariantClear(&result);
        return TRUE;
    }

    VariantClear(&result);
    return FALSE;
}

static
VOID
btnSaveMail_Visible(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    BOOL                *Value
) {
    *Value = TRUE;
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID
btnSaveMail_Label(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    LPWSTR              Value, 
    int                 cch
) {
    PszStringCopy(Value, cch, L"Mail Speichern");
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID 
btnSaveMail_Size(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    RibbonControlSize   *Value
) {
    *Value = RibbonControlSize_Large;
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID 
btnSaveMail_Screentip(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    LPWSTR              Value, 
    int                 cch
) {
    PszStringCopy(Value, cch, L"Nachricht Speichern");
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID 
btnSaveMail_Supertip(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    LPWSTR              Value, 
    int                 cch
) {
    PszStringCopy(Value, cch, L"Speichert die Nachricht in einem zuvor ausgewählten Schema unter Beibehaltung des Maildatums als Dateidatum");
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID 
btnSaveMail_ImageMso(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    LPWSTR              Value, 
    int                 cch
) {
    *Value = L'\0';
    return;
    UNREFERENCED_PARAMETER(cch);
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID 
btnSaveMail_Image(
    RibbonElement       *Element, 
    IDispatch           *Control, 
    IDispatch           **Value
) {
    if (Value) *Value = NULL;

    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID
btnSaveMail_Enabled(
    RibbonElement* Element,
    IDispatch* Control,
    BOOL* Value
) {
    XAddin* pAddin;
    IDispatch* application;
    IDispatch* inspector;
    IDispatch* item;
    IDispatch* explorer;
    IDispatch* selection;
    DISPID          dispidCount;
    OLECHAR* countName;
    VARIANT         varCount;
    DISPPARAMS      noArgs;
    LONG            count;
    LONG            i;
    VARIANT         index;
    DISPPARAMS      dispParams;
    VARIANT         selectedItem;
    DISPID          dispidItem;
    OLECHAR* nameItem;

*Value = TRUE;
return;

    if (!Element || !Element->Context || !Value)
        return;

    *Value = FALSE;
    pAddin = (XAddin*)Element->Context;
    application = pAddin->Application;
    inspector = NULL;
    item = NULL;
    explorer = NULL;
    selection = NULL;

    if (SUCCEEDED(Outlook_GetProp_IDispatch(application, L"ActiveInspector", &inspector)) && inspector) {
        if (SUCCEEDED(Outlook_GetProp_IDispatch(inspector, L"CurrentItem", &item)) && item) {
            *Value = IsMailItem(item);
            item->lpVtbl->Release(item);
        }
        inspector->lpVtbl->Release(inspector);
    }
    else {
        if (SUCCEEDED(Outlook_GetProp_IDispatch(application, L"ActiveExplorer", &explorer)) && explorer) {
            if (SUCCEEDED(Outlook_GetProp_IDispatch(explorer, L"Selection", &selection)) && selection) {
                countName = L"Count";
                if (SUCCEEDED(selection->lpVtbl->GetIDsOfNames(selection, &IID_NULL, &countName, 1, LOCALE_USER_DEFAULT, &dispidCount))) {
                    VariantInit(&varCount);
                    noArgs.rgvarg = NULL;
                    noArgs.rgdispidNamedArgs = NULL;
                    noArgs.cArgs = 0;
                    noArgs.cNamedArgs = 0;
                    if (SUCCEEDED(selection->lpVtbl->Invoke(selection, dispidCount, &IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, &noArgs, &varCount, NULL, NULL))) {
                        count = varCount.lVal;
                        for (i = 1; i <= count; ++i) {
                            index.vt = VT_I4;
                            index.lVal = i;

                            dispParams.rgvarg = &index;
                            dispParams.rgdispidNamedArgs = NULL;
                            dispParams.cArgs = 1;
                            dispParams.cNamedArgs = 0;

                            VariantInit(&selectedItem);
                            nameItem = L"Item";
                            if (SUCCEEDED(selection->lpVtbl->GetIDsOfNames(selection, &IID_NULL, &nameItem, 1, LOCALE_USER_DEFAULT, &dispidItem))) {
                                if (SUCCEEDED(selection->lpVtbl->Invoke(selection, dispidItem, &IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &dispParams, &selectedItem, NULL, NULL))) {
                                    if (selectedItem.vt == VT_DISPATCH && selectedItem.pdispVal) {
                                        if (IsMailItem(selectedItem.pdispVal)) {
                                            *Value = TRUE;
                                            selectedItem.pdispVal->lpVtbl->Release(selectedItem.pdispVal);
                                            VariantClear(&selectedItem);
                                            break;
                                        }
                                        selectedItem.pdispVal->lpVtbl->Release(selectedItem.pdispVal);
                                    }
                                }
                            }
                            VariantClear(&selectedItem);
                        }
                    }
                    VariantClear(&varCount);
                }
                selection->lpVtbl->Release(selection);
            }
            explorer->lpVtbl->Release(explorer);
        }
    }
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}

static
VOID
btnSaveMail_Action(
    RibbonElement* Element,
    IDispatch* Control
) {
    XAddin* pAddin;
    IDispatch* application;
    IDispatch* inspector;
    IDispatch* item;
    IDispatch* explorer;
    IDispatch* selection;
    DISPID dispidCount;
    OLECHAR* countName;
    VARIANT varCount;
    DISPPARAMS noArgs;
    LONG count;
    LONG i;

    if (!Element || !Element->Context) return;

    pAddin = (XAddin*)Element->Context;
    application = pAddin->Application;
    inspector = NULL;
    item = NULL;
    explorer = NULL;
    selection = NULL;

    if (SUCCEEDED(Outlook_GetProp_IDispatch(application, L"ActiveInspector", &inspector)) && inspector) {
        if (SUCCEEDED(Outlook_GetProp_IDispatch(inspector, L"CurrentItem", &item)) && item) {
            SaveAsMailItem(item, 1);
            item->lpVtbl->Release(item);
        }
        inspector->lpVtbl->Release(inspector);
    }
    else {
        if (SUCCEEDED(Outlook_GetProp_IDispatch(application, L"ActiveExplorer", &explorer)) && explorer) {
            if (SUCCEEDED(Outlook_GetProp_IDispatch(explorer, L"Selection", &selection)) && selection) {
                countName = L"Count";
                if (SUCCEEDED(selection->lpVtbl->GetIDsOfNames(selection, &IID_NULL, &countName, 1, LOCALE_USER_DEFAULT, &dispidCount))) {
                    VariantInit(&varCount);
                    noArgs.rgvarg = NULL;
                    noArgs.rgdispidNamedArgs = NULL;
                    noArgs.cArgs = 0;
                    noArgs.cNamedArgs = 0;

                    if (SUCCEEDED(selection->lpVtbl->Invoke(selection, dispidCount, &IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, &noArgs, &varCount, NULL, NULL))) {
                        count = varCount.lVal;
                        for (i = 1; i <= count; i++) {
                            VARIANT index;
                            VARIANT selectedItem;
                            DISPPARAMS dispParams;
                            DISPID dispidItem;
                            OLECHAR* nameItem;

                            index.vt = VT_I4;
                            index.lVal = i;

                            dispParams.rgvarg = &index;
                            dispParams.rgdispidNamedArgs = NULL;
                            dispParams.cArgs = 1;
                            dispParams.cNamedArgs = 0;

                            VariantInit(&selectedItem);
                            nameItem = L"Item";

                            if (SUCCEEDED(selection->lpVtbl->GetIDsOfNames(selection, &IID_NULL, &nameItem, 1, LOCALE_USER_DEFAULT, &dispidItem))) {
                                if (SUCCEEDED(selection->lpVtbl->Invoke(selection, dispidItem, &IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &dispParams, &selectedItem, NULL, NULL))) {
                                    if (selectedItem.vt == VT_DISPATCH && selectedItem.pdispVal) {
                                        if (IsMailItem(selectedItem.pdispVal)) {
                                            SaveAsMailItem(selectedItem.pdispVal, i);
                                        }
                                        selectedItem.pdispVal->lpVtbl->Release(selectedItem.pdispVal);
                                    }
                                }
                            }
                            VariantClear(&selectedItem);
                        }
                    }
                    VariantClear(&varCount);
                }
                selection->lpVtbl->Release(selection);
            }
            explorer->lpVtbl->Release(explorer);
        }
    }
    return;
    UNREFERENCED_PARAMETER(Control);
    UNREFERENCED_PARAMETER(Element);
}
