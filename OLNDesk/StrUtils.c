#include "Sdk.h"
#include "StrUtils.h"
#include "StringMgr.h"
#include "MemMgr.h"

BOOL
NDAPI
StrUtf8ToUnicode(
    LPWSTR      *Destination, 
    const BYTE  *Source, 
    int         Length
) {
    int cchW = 0;

    __try {
        if(Destination == NULL
        || Source == NULL 
        || Length == 0) {
            __leave;
        }

        *Destination = NULL;

        cchW = MultiByteToWideChar(CP_UTF8, 
                                   0, 
                                   (LPCSTR)Source, 
                                   Length, 
                                   NULL, 
                                   0
                                  );
        if(cchW == 0) {
            __leave;
        }

        Allocator_AllocRef((cchW + 1) * sizeof(WCHAR), 
                            Destination
                            );
        if(*Destination == NULL) {
            __leave;
        }

        cchW = MultiByteToWideChar(CP_UTF8, 
                                   0, 
                                   (LPCSTR)Source, 
                                   Length, 
                                   *Destination, 
                                   cchW
                                  );
        if(cchW == 0) {
            Allocator_FreeRef(Destination);
            __leave;
        }

        return TRUE;
    }
    __finally {
    }

    return FALSE;
}

BOOL
NDAPI
StrUnicodeToUtf8(
    LPSTR      *Destination, 
    LPCWSTR     Source, 
    int         Length
) {
    int cchA = 0;

    __try {
        if(Destination == NULL
        || Source == NULL 
        || Length == 0) {
            __leave;
        }

        *Destination = NULL;

        if(Length == -1) {
            Length = (int)wcslen(Source);
        }

        cchA = WideCharToMultiByte(CP_UTF8, 
                                   0, 
                                   Source, 
                                   Length, 
                                   NULL, 
                                   0, 
                                   NULL, 
                                   NULL
                                  );
        if(cchA == 0) {
            __leave;
        }

        Allocator_AllocRef((cchA + 1) * sizeof(CHAR), 
                            Destination
                            );
        if(*Destination == NULL) {
            __leave;
        }

        cchA = WideCharToMultiByte(CP_UTF8, 
                                   0, 
                                   Source, 
                                   Length, 
                                   *Destination, 
                                   cchA, 
                                   NULL, 
                                   NULL
                                  );
        if(cchA == 0) {
            Allocator_FreeRef(Destination);
            __leave;
        }

        return TRUE;
    }
    __finally {
    }

    return FALSE;
}

BOOL
StrGetTokensW(
    LPCWSTR     String, 
    LPWSTR      **Tokens, 
    int         *Count
) {
    LPWSTR* tokens      = NULL; 
    int     count       = 0;
    LPWSTR  token       = NULL;
    LPWSTR  lpProbe     = NULL;
    LPWSTR  lpString    = NULL;
    int     c;
    BOOL    Result      = FALSE;

    __try {
        if(String == NULL
        || Tokens == NULL
        || Count  == NULL) {
            __leave;
        }
        *Tokens = NULL;
        *Count  = 0;

        PszStringDup(&lpString, 
                     String
                    );
        if(lpString == NULL) {
            __leave;
        }
        lpProbe = wcstok_s(lpString, 
                           L" \t\r\n", 
                           &token
                          );
        count = 0;
        while(lpProbe != NULL) {
            count++;
            lpProbe = wcstok_s(NULL, 
                               L" \t\r\n", 
                               &token
                               );
        }
        Allocator_FreeRef(&lpString);

        //  now again with allocation
        PszStringDup(&lpString, 
                     String
                    );
        if(lpString == NULL) {
            __leave;
        }

        Allocator_AllocRef(count * sizeof(LPWSTR), 
                           &tokens
                          );
        if(tokens == NULL) {
            __leave;
        }
        lpProbe = wcstok_s(lpString, 
                           L" \t\r\n", 
                           &token
                          );
        c = 0;
        while(lpProbe != NULL) {
            PszStringDup(&tokens[c], lpProbe);
            c++;

            lpProbe = wcstok_s(NULL, 
                               L" \t\r\n", 
                               &token
                               );
        }

        *Tokens = tokens;
        *Count  = count;

        Result = TRUE;
    }
    __finally {
    }

    return Result;
}

BOOL
StrConcatTokensW(
    LPWSTR      *Destination, 
    LPWSTR      *Tokens, 
    int         Start,
    int         Count, 
    WCHAR       ChSep
) {
    BOOL Result = FALSE;
    int c, dataLength;
    WCHAR szSep[2] = L"";

    szSep[0] = ChSep;
    szSep[1] = L'\0';

    __try {
        if(Destination == NULL) {
            __leave;
        }
        if(Start >= Count) {
            PszStringDup(Destination, L"");
            Result = TRUE;
            __leave;
        }

        dataLength = 0;
        for(c = Start; c < Count; c++) {
            dataLength += (int)wcslen(Tokens[c]);
            if(c < Count - 1) {
                dataLength++;
            }
        }
        dataLength++;

        Allocator_AllocRef((dataLength + 1) * sizeof(WCHAR), 
                            Destination
                            );
        for(c = Start; c < Count; c++) {
            PszStringAppend(*Destination, 
                            dataLength, 
                            Tokens[c]
            );
            if(c < Count - 1) {
                PszStringAppend(*Destination, 
                                dataLength, 
                                szSep
                );
            }
        }

        Result = TRUE;
    }
    __finally {
    }

    return Result;
}

