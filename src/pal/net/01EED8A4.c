/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type2 Type2;
typedef struct Type1 {
    u8 pad0[0x70];
    s32 f70[0x1A];
    Type2 *fD8;
} Type1;

struct Type2 {
    u8 pad0[0xC];
    s32 (*fC)(Type1 *, s32, u16);
    u8 pad10[0x4];
    s32 (*f14)(Type1 *, s32);
    s32 (*f18)(Type1 *, s32);
    s32 (*f1C)(Type1 *, s32);
    s32 (*f20)(Type1 *, s32);
};

/* Dispatches a query on slot arg2 of arg0 to the handler that matches the slot's mode. */
u32 func_01EED8A4__pal(s32 arg0, s32 arg1, s32 arg2) {
    Type1 *obj = (Type1 *)arg0;
    s32 ret = 0;

    switch (arg2) {
    case 4:
    case 8:
        if (obj->f70[arg2] == 0x10000) {
            ret = obj->fD8->f20(obj, arg1);
            if (ret > 0) {
                ret = 0;
            }
        } else if (obj->f70[arg2] == 0x20000) {
            ret = obj->fD8->f1C(obj, arg1);
            if (ret > 0) {
                ret = 0;
            }
        } else if (obj->fD8->fC(obj, arg1, obj->f70[arg2]) != 0) {
            ret = -0x7F;
        }
        break;
    case 5:
    case 9:
        if (obj->f70[arg2] == 0x10000) {
            ret = obj->fD8->f20(obj, arg1);
            if (ret < 0) {
                ret = 0;
            }
        } else if (obj->f70[arg2] == 0x20000) {
            ret = obj->fD8->f1C(obj, arg1);
            if (ret < 0) {
                ret = 0;
            }
        } else if (obj->fD8->fC(obj, arg1, obj->f70[arg2]) != 0) {
            ret = 0x7F;
        }
        break;
    case 6:
    case 10:
    case 12:
    case 14:
        if (obj->f70[arg2] == 0x10000) {
            ret = obj->fD8->f18(obj, arg1);
            if (ret > 0) {
                ret = 0;
            }
        } else if (obj->f70[arg2] == 0x20000) {
            ret = obj->fD8->f14(obj, arg1);
            if (ret > 0) {
                ret = 0;
            }
        } else if (obj->fD8->fC(obj, arg1, obj->f70[arg2]) != 0) {
            ret = -0x7F;
        }
        break;
    case 7:
    case 11:
    case 13:
    case 15:
        if (obj->f70[arg2] == 0x10000) {
            ret = obj->fD8->f18(obj, arg1);
            if (ret < 0) {
                ret = 0;
            }
        } else if (obj->f70[arg2] == 0x20000) {
            ret = obj->fD8->f14(obj, arg1);
            if (ret < 0) {
                ret = 0;
            }
        } else if (obj->fD8->fC(obj, arg1, obj->f70[arg2]) != 0) {
            ret = 0x7F;
        }
        break;
    default:
        ret = obj->fD8->fC(obj, arg1, obj->f70[arg2]) != 0;
        break;
    }
    return ret;
}
