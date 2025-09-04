#include "Sdk.h"
#include "IRibbonControl.h"

// {000C0395-0000-0000-C000-000000000046}
static const 
IID
IID_IRibbonControl = { 
    0x000c0395, 
    0x0000, 0x0000, 
    { 0xc0, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x46
    } 
};

const IID*
IRibbonControl_GetIID(
    VOID
) {
    return &IID_IRibbonControl;
}
