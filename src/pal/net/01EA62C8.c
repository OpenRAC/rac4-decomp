/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u16 id; u16 f2; } Id_4;
typedef struct { s32 f0; u32 n; Id_4 *ids; } Tbl_c;
typedef struct {
    u8 pad0[0x40C];
    Tbl_c *f40C;
} Type1;

extern void func_01EAC0A0(u32 idx, u32 *out, Tbl_c *t);
extern s32 func_01EAC128(u32 arg0, u32 *arg1, Tbl_c *arg2);
extern s32 func_01EAC210(u32 arg0, u32 arg1, Tbl_c *arg2);
extern void func_01EAC3C0(u8 *arg0, u32 arg1, u32 arg2, u16 *arg3, u32 *arg4, Tbl_c *arg5);
extern s32 func_01EAC500(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, Tbl_c *arg4);
extern s32 func_01EAC688(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, Tbl_c *arg4);

/* Runs one step of the table request in *state on arg1 or the arg3 mask, advancing *state; 0x31 on a failed call. */
s32 func_01EA62C8__pal(Type1 *arg0, u32 arg1, u16 *arg2, u8 *arg3, u32 arg4, u32 arg5, u16 *arg6, u32 *arg7, s32 *state, u32 arg9) {
    s32 err = 0;
    u32 id = 0;

    switch (*state) {
    case 1:
        func_01EAC0A0(arg1, &id, arg0->f40C);
        *state = 7;
        *arg2 = id;
        break;
    case 2:
        id = arg9;
        if (func_01EAC128(arg1, &id, arg0->f40C) == 0) {
            *state = 8;
            *arg2 = id;
        } else {
            err = 0xDAC7;
        }
        break;
    case 3:
        id = arg9;
        if (func_01EAC210(arg1, id, arg0->f40C) == 0) {
            *state = 10;
            *arg2 = 0xFFFF;
        } else {
            err = 0xDAC7;
        }
        break;
    case 4:
        func_01EAC3C0(arg3, arg4, arg5, arg6, arg7, arg0->f40C);
        *state = 11;
        break;
    case 5:
        id = arg9;
        if (func_01EAC500(arg3, arg4, arg5, id, arg0->f40C) == 0) {
            *state = 12;
            *arg2 = id;
            *arg7 = 1;
            *arg6 = id;
        } else {
            err = 0xDAC7;
        }
        break;
    case 6:
        id = arg9;
        if (func_01EAC688(arg3, arg4, arg5, id, arg0->f40C) == 0) {
            *state = 14;
            *arg7 = 1;
            *arg6 = 0xFFFF;
        } else {
            err = 0xDAC7;
        }
        break;
    }
    if (err != 0) {
        return 0x31;
    }
    return 0;
}
