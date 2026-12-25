#include "common.h"
#include "names/core.h"

extern s32 D_001A4EF8[];
extern s32 D_001A4F18[];
s32 libc_memset(void *, s32, s32);
extern s32 libc_printf(const char *, ...);
void func_00147BA8(void);
s32 voice_get_activity(s32, s32);
s32 voice_encode_frame(s32, void *);

// Initialize a request record: run func_00147BA8, clear the 0x18-byte block at
// +0x10 and fill +0x10, +0x18 and +0x1C (9). Submit it with `voice_encode_frame`; a
// nonzero result is reported through `libc_printf` (D_001A4EF8) and gives 0.
// Otherwise run `voice_get_activity` (a nonzero result is reported through D_001A4F18)
// and return 8.
s32 func_00162CA0(void *request, s32 param_a, s32 param_b, s32 param_c) {
    void *buffer = (u8 *)request + 0x10;
    s32 value;
    func_00147BA8();
    libc_memset(buffer, 0, 0x18);
    *(s32 *)((u8 *)request + 0x10) = param_a;
    *(s32 *)((u8 *)request + 0x18) = param_b;
    *(s16 *)((u8 *)request + 0x1C) = 9;
    value = voice_encode_frame(*(s32 *)request, buffer);
    if (value != 0) {
        libc_printf((const char *)D_001A4EF8, value);
        return 0;
    }
    value = voice_get_activity(*(s32 *)request, param_c);
    if (value != 0) libc_printf((const char *)D_001A4F18, value);
    return 8;
}
