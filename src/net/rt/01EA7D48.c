#include "net_configured_address.h"

extern s32 D_00167F34_[];

/* Reads the current address word through the installed callback. */
s32 func_01EA7D48(s32 *out)
{
    s32 *table = (s32 *)D_00167F34_[0];
    return ((NetAddressWordReader)table[0x34 / sizeof(s32)])(out);
}
