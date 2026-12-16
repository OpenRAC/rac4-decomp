#include "common.h"

typedef struct Type2 {
    u8 pad0[0x46];
    u8 f46;
} Type2;

typedef struct Type1 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Type2 *f24;
    u8 pad28[0x90];
    struct Type1 *fB8;
    s16 fBC;
    u8 fBE;
} Type1;

typedef struct Type3 {
    u8 pad0[0x2C];
    u16 f2C;
} Type3;

struct Type4;

typedef struct Type5 {
    u8 pad0[0x1C];
    s32 (*f1C)(struct Type4 *, s32);
    s32 (*f20)(struct Type4 *);
} Type5;

typedef struct Type4 {
    u8 pad0[0x14];
    Type5 *f14;
} Type4;

extern s32 D_0021EE54;
extern s32 D_0021EE58;

void *func_00476690(void *object);
s32 func_00510CA8(void *object);
void *func_0046D428(s32 object_class, s32 selector, s32 unused);
s32 func_005112C8(s32 arg0);
s32 func_00478000(void *arg0);

/* The last of the fB8 parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->fB8 != NULL \
     ? ((o)->fB8->fB8 != NULL \
        ? ((o)->fB8->fB8->fB8 != NULL \
           ? ((o)->fB8->fB8->fB8->fB8 != NULL \
              ? ((o)->fB8->fB8->fB8->fB8->fB8 != NULL \
                 ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                    ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                       ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL ? (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 : (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8) \
                       : (o)->fB8->fB8->fB8->fB8->fB8->fB8) \
                    : (o)->fB8->fB8->fB8->fB8->fB8) \
                 : (o)->fB8->fB8->fB8->fB8) \
              : (o)->fB8->fB8->fB8) \
           : (o)->fB8->fB8) \
        : (o)->fB8) \
     : (o))

s32 func_00415808__pal(s32 arg0, Type1 *arg1, Type4 *arg2)
{
    Type3 *info;
    Type2 *rec;
    s32 value;

    if (arg1 == NULL) {
        return 0;
    }
    if (D_0021EE54 == 0) {
        info = func_00476690(arg1);
        if (info != NULL && (info->f2C & 0x78)) {
            return 1;
        }
        if (D_0021EE54 == 0 && D_0021EE58 == 1 && func_00510CA8(arg1) != 0) {
            return 0;
        }
        if (arg1->fBC == 0x2722) {
            return 1;
        }
        if (arg1->fBC == 0x2736 && arg1->fB8 != NULL &&
            arg1->fB8->f20 != 0xFE && arg1->fB8->f20 != 0xFD) {
            return 1;
        }
        if (arg1->fBC == 0x2738 && arg1->fB8 != NULL &&
            arg1->fB8->f20 != 0xFE && arg1->fB8->f20 != 0xFD) {
            return 1;
        }
        if (arg1->fBC == 0x2737 && TOP(arg1) != NULL &&
            TOP(arg1)->f20 != 0xFE && TOP(arg1)->f20 != 0xFD) {
            return 1;
        }
        if (func_0046D428(arg1->fBC, 6, 0xD0) != NULL) {
            return 0;
        }
    }
    if (arg1->fBC == 0x2077) {
        return 0;
    }
    if (arg2 == NULL) {
        arg2 = (Type4 *)func_005112C8((s32)arg1);
        if (arg2 == NULL) {
            if (D_0021EE54 == 1) {
                if (arg0 == 0 && (arg1->fBE & 8)) {
                    return 1;
                }
                if (arg0 != 1 || !(arg1->fBE & 0x10)) {
                    return 0;
                }
                return 1;
            }
            if (arg1 != NULL) {
                rec = arg1->f24;
                if (rec != NULL && rec->f46 == 5) {
                    return 1;
                }
            }
            return 0;
        }
    }
    if (arg2->f14->f1C(arg2, arg0) != 0) {
        return 0;
    }
    if (func_00478000(arg1) != 0) {
        return 0;
    }
    if (func_0046D428(arg1->fBC, 6, 0xD0) != NULL && arg2->f14->f20(arg2) == 10) {
        return 0;
    }
    return 1;
}
