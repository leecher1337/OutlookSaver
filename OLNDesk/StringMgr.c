#include "Sdk.h"
#include "StringMgr.h"
#include "MemMgr.h"

static
size_t
NDAPI
FStringMgr_Length(
    StringMgr   *This, 
    LPCWSTR     psz
) {
    HRESULT hr = S_FALSE;
    size_t cch = 0;

    if(psz == NULL) {
        return 0;
    }

    cch = INVALID_STRING_LENGTH;
    hr = StringCchLengthW(psz, 
                          STRSAFE_MAX_CCH, 
                          &cch
                         );
    if(FAILED(hr)) {
        return INVALID_STRING_LENGTH;
    }
    return cch;
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPI
FStringMgr_LengthEx(
    StringMgr   *This, 
    LPCWSTR     psz, 
    size_t      cchMax, 
    size_t      *pcchLength
) {
    HRESULT hr = S_FALSE;
    size_t cch = 0;

    if(psz == NULL) {
        return 0;
    }

    cch = INVALID_STRING_LENGTH;
    hr = StringCchLengthW(psz, 
                          cchMax, 
                          pcchLength
                         );
    if(FAILED(hr)) {
        return FALSE;
    }
    return TRUE;
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPI
FStringMgr_Copy(
    StringMgr   *This, 
    LPWSTR      Dest, 
    size_t      cch, 
    LPCWSTR     Src
) {
    HRESULT hr = S_FALSE;

    hr = StringCchCopyW(Dest, 
                        cch, 
                        Src
                       );
    if(FAILED(hr)) {
        return FALSE;
    }
    return TRUE;
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPI
FStringMgr_Dup(
    StringMgr   *This, 
    LPWSTR      *Dst, 
    LPCWSTR     Src
) {
    size_t len = INVALID_STRING_LENGTH;

    if(Dst == NULL || Src == NULL) {
        return FALSE;
    }
    len = PszStringLength(Src);
    Allocator_AllocRef((len + 1) * sizeof(wchar_t), 
                       Dst
                      );
    if(*Dst == NULL) {
        return FALSE;
    }
    memset(*Dst, 0, (len + 1) * sizeof(wchar_t));
    PszStringCopy(*Dst, len + 1, Src);
    return *Dst != NULL;
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPI
FStringMgr_Append(
    StringMgr   *This, 
    LPWSTR      Dest, 
    size_t      cch, 
    LPCWSTR     Src
) {
    HRESULT hr = S_FALSE;

    hr = StringCchCatW(Dest, 
                       cch, 
                       Src
                      );
    if(FAILED(hr)) {
        return FALSE;
    }
    return TRUE;
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPI
FStringMgr_FormatV(
    StringMgr   *This, 
    LPWSTR      Dest, 
    size_t      cch, 
    LPCWSTR     Fmt, 
    va_list     ap 
) {
    HRESULT hr;

    hr = StringCchVPrintfW(Dest, 
                           cch, 
                           Fmt, 
                           ap
                          );
    return SUCCEEDED(hr);
    UNREFERENCED_PARAMETER(This);
}

static
BOOL
NDAPIV
FStringMgr_Format(
    StringMgr   *This, 
    LPWSTR      Dest, 
    size_t      cch, 
    LPCWSTR     Fmt, 
    ...
) {
    va_list ap;
    HRESULT hr;

    va_start(ap, Fmt);
    hr = StringCchVPrintfW(Dest, 
                           cch, 
                           Fmt, 
                           ap
                          );
    va_end(ap);

    return SUCCEEDED(hr);
    UNREFERENCED_PARAMETER(This);
}

static
LPWSTR
NDAPI
FStringMgr_StrTok(
    StringMgr   *This, 
    LPWSTR      psz, 
    LPCWSTR     separators
) {
    WCHAR* Context = NULL;

    return wcstok_s(psz, 
                    separators, 
                    &Context
                   );
    UNREFERENCED_PARAMETER(This);
}

static
StringMgr
__StringMgr = {
    &FStringMgr_Length, 
    &FStringMgr_LengthEx, 
    &FStringMgr_Copy, 
    &FStringMgr_Dup, 
    &FStringMgr_Append, 
    &FStringMgr_FormatV, 
    &FStringMgr_Format, 
    &FStringMgr_StrTok
};

StringMgr*
StringMgr_GetObject(
    VOID
) {
    return &__StringMgr;
}
