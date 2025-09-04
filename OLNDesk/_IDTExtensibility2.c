#include "Sdk.h"
#include "_IDTExtensibility2.h"

// {B65AD801-ABAF-11D0-BB8B-00A0C90F2744}
static const 
IID
IID__IDTExtensibility2 = { 
    0xb65ad801, 
    0xabaf, 0x11d0, 
    { 0xbb, 0x8b, 0x00, 0xa0, 
      0xc9, 0x0f, 0x27, 0x44
    } 
};

const IID*
_IDTExtensibility2_GetIID(
    VOID
) {
    return &IID__IDTExtensibility2;
}
