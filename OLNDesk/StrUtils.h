#ifndef StrUtils_H
#define StrUtils_H

    BOOL
    NDAPI
    StrUtf8ToUnicode(
        LPWSTR      *Destination, 
        const BYTE  *Source, 
        int         Length
    );

    BOOL
    NDAPI
    StrUnicodeToUtf8(
        LPSTR      *Destination, 
        LPCWSTR     Source,
        int         Length
    );

    BOOL
    StrGetTokensW(
        LPCWSTR     String, 
        LPWSTR      **Tokens, 
        int         *Count
        );

    BOOL
    StrConcatTokensW(
        LPWSTR      *Destination, 
        LPWSTR      *Tokens, 
        int         Start,
        int         Count, 
        WCHAR       ChSep
        );

#endif  //  StrUtils_H
