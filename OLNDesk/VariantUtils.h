#ifndef VariantUtils_H
#define VariantUtils_H

    HRESULT
    Variant_SetBool(
        VARIANT     *Variant, 
        BOOL        Value
        );

    HRESULT
    Variant_SetLong(
        VARIANT     *Variant, 
        LONG        Value
        );

    HRESULT
    Variant_SetString(
        VARIANT     *Variant, 
        LPCWSTR     Value
        );

    HRESULT
    Variant_SetDispatch(
        VARIANT     *Variant, 
        IDispatch   *Value
    );

#endif  //  VariantUtils_H

