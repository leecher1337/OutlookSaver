#include "Sdk.h"
#include "_Explorer.h"

// {00063003-0000-0000-C000-000000000046}
static const 
IID
IID__Explorer = { 
    0x00063003, 
    0x0000, 0x0000, 
    { 0xC0, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x46
    } 
};

const IID*
_Explorer_GetIID(
    VOID
) {
    return &IID__Explorer;
}
