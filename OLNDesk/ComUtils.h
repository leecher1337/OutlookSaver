#ifndef ComUtils_H
#define ComUtils_H

    #include <stddef.h>

    //  get parent object from contained interface
    #define IFace_GetStruct(S_, M_, P_) \
        ((&((S_ *)0)->M_ == P_), ((S_*)(((LONG_PTR)P_) - offsetof(S_, M_))))

    //  invalid Advise cookie ID
    #define INVALID_ADVISE_COOKIE_ID    (0xFFFFFFFE)

    //  C IID compare
    __inline int CLSID_IsEqual(const IID* riid1, const IID* riid2) {
        return !memcmp(riid1, riid2, sizeof(IID));
    }
    __inline int IID_IsEqual(const IID* riid1, const IID* riid2) {
        return !memcmp(riid1, riid2, sizeof(IID));
    }

    //  interface string string length including NULL terminator
    #define MAX_INTERFACE_STRING_LENGTH     (40)

    //  printf-like helper for IIDs; not thread safe
    LPCWSTR IID_String(const IID* iid);

    //  general purpose Release and NULL COM object
    #define IFace_ReleaseRef(pp)    \
        if(pp != NULL) {\
            if(*pp != NULL) { \
                (((*pp)->lpVtbl)->Release)(*pp); \
                *pp = NULL; \
            } \
        }

    //  various C macros for COM interfaces
        //  IExtractIcon
    #ifndef IExtractIcon_Release
        #define IExtractIcon_Release(pEI) \
            (((pEI)->lpVtbl)->Release(pEI))
    #endif
    #ifndef IExtractIcon_GetIconLocation
        #define IExtractIcon_GetIconLocation(pEI, uFlags, pszIconFile, cchMax, piIndex, pwFlags)  \
            (((pEI)->lpVtbl)->GetIconLocation((pEI), (uFlags), (pszIconFile), (cchMax), (piIndex), (pwFlags)))
    #endif
    #ifndef IExtractIcon_Extract
        #define IExtractIcon_Extract(pEI, pszFile, nIconIndex, phiconLarge, phiconSmall, nIconSize)  \
            (((pEI)->lpVtbl)->Extract((pEI), (pszFile), (nIconIndex), (phiconLarge), (phiconSmall), (nIconSize)))
    #endif

#endif  //  ComUtils_H
