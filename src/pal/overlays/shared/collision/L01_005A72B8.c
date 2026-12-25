#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct Type1 Type1;

struct Type1 {
    u8 pad0[0xBC];
    s16 fBC;
};

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
    s32 f40;
} Type2;

typedef struct {
    Type2 *(*f0)(Type1 *);
} Type3;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[2];
    s16 f16;
    u8 pad18[0x30];
    f32 f48;
    f32 f4C;
} Type4;

extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern s32 func_00472818(void *p);
extern f32 func_L01_005A21A8(Type1 *owner, s32 id);
extern s32 moby_array;
/* Keep the retail gp-relative load. The strong definition is in src/pal/overlays/shared/gameplay/L01_004DB850.c. */
s32 D_00222E60 __attribute__((weak)) = 0;
extern u16 *moby_group_lists[];

/* Returns 0 while the moby named by the class hook, or any moby of the named group, is not yet
   dead or excluded; otherwise whether the distance from func_L01_005A21A8 exceeds the +0x4C (f16
   == 2) or +0x48 limit. */
s32 func_L01_005A72B8(Type1 *moby, Type4 *arg1)
{
    Type3 *cb;
    Type2 *e;
    u16 *member;
    s32 member_moby;
    f32 distance;
    s32 result;

    cb = (Type3 *)class_vtable_get(moby->fBC, 0xE, 0x1C);
    if (cb != NULL && cb->f0 != NULL) {
        e = cb->f0(moby);
        if (e != NULL) {
            if (e->f3C != -1 && func_00472818((void *)(moby_array + (e->f3C << 8))) == 0) {
                return 0;
            }
            if (e->f40 != -1) {
                member = moby_group_lists[e->f40];
                while ((e->f40 & 0xFF) != 0xFF && e->f40 <= D_00222E60 && member != NULL) {
                    if ((s16)member[-1] < 0 && member != moby_group_lists[e->f40]) {
                        break;
                    }
                    member_moby = moby_array + ((*member & 0x7FFF) << 8);
                    if (member_moby == 0) {
                        break;
                    }
                    if (func_00472818((void *)member_moby) == 0) {
                        return 0;
                    }
                    member++;
                }
            }
        }
    }
    distance = func_L01_005A21A8(moby, arg1->f10);
    if (arg1->f16 == 2 ? arg1->f4C < distance : arg1->f48 < distance) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
