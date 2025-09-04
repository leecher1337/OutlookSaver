#include "Sdk.h"
#include "IRibbonUI.h"

// {000C03A7-0000-0000-C000-000000000046}
static const 
IID
IID_IRibbonUI = { 
    0x000c03a7, 
    0x0000, 0x0000, 
    { 0xc0, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x46
    } 
};

const IID*
IRibbonUI_GetIID(
    VOID
) {
    return &IID_IRibbonUI;
}
