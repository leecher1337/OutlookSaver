#include "Sdk.h"
#include "IRibbonExtensibility.h"

// {000C0396-0000-0000-C000-000000000046}
static const 
IID
IID_IRibbonExtensibility = { 
    0x000c0396, 
    0x0000, 0x0000, 
    { 0xc0, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x46
    } 
};

const IID*
IRibbonExtensibility_GetIID(
    VOID
) {
    return &IID_IRibbonExtensibility;
}
