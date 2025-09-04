#include "Sdk.h"
#include "IRibbonCallback.h"

// {226C751F-BF66-40A5-B1D9-444BD5296A58}
static const 
IID
IID_IRibbonCallback = { 
    0x226c751f, 
    0xbf66, 0x40a5, 
    { 0xb1, 0xd9, 0x44, 0x4b, 
      0xd5, 0x29, 0x6a, 0x58 
    }
};

const IID*
IRibbonCallback_GetIID(
    VOID
) {
    return &IID_IRibbonCallback;
}
