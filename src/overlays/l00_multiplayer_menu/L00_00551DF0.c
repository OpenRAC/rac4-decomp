#include "common.h"

s32 func_L00_00545CB0(s32, s32, s32, s32);

/* Decodes a DER string of one of the text types (mask 0x1D16) with d2i_ASN1_type_bytes.
 * Parameters: arg0 the optional string, arg1 the read pointer, arg2 the bytes available. */
void func_L00_00551DF0(s32 arg0, s32 arg1, s32 arg2) {
    func_L00_00545CB0(arg0, arg1, arg2, 0x1D16);
}
