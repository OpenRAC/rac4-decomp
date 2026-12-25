#include "common.h"

s32 func_0011D9A8(void *, const char *, ...);
extern s32 D_002217F8[];

/* Parses a tag string into a record index and a serial number. */
void func_L00_0076DED0(s32 tag, s32 index_out, s32 serial_out) {
    func_0011D9A8((void *)tag, (const char *)D_002217F8, (u32 *)index_out, (u32 *)serial_out);
}
