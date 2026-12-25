#include "common.h"
#include "names/level_01.h"

extern void func_L01_0044AA78(void *object, s32 value, f32 timer);
extern void func_L01_0056E630(void *, s16);
extern s32 moby_array_short;
extern s32 D_222D60;
extern u16 *D_28BFE0[];

typedef struct {
    s32 groups[4];
    s32 targets[8];
    s32 pad30[4];
    s32 value;
} Type1;

/* updates the active entries of an object's slot list, then recurses on child objects */
void func_L01_00490168(void *moby) {
    s32 i;
    s32 j;
    Type1 *pvars;
    s32 *q;
    u16 *p;
    u8 *member;
    u8 *target;
    s32 target_index;
    s32 class_id;

    pvars = *(Type1 **)((u8 *)moby + 0xAC);
    for (i = 0; i < 4; i++) {
        if (pvars->groups[i] != -1) {
            p = D_28BFE0[pvars->groups[i]];
            while ((pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= D_222D60 && p != 0) {
                if (((s16 *)p)[-1] < 0 && p != D_28BFE0[pvars->groups[i]]) break;
                member = (u8 *)(moby_array_short + ((*p & 0x7FFF) << 8));
                if (member == 0) break;
                p++;
                func_L01_0044AA78(member, pvars->value, 0.0f);
            }
        }
    }
    q = pvars->targets;
    for (j = 0; j < 8; j++) {
        target_index = *q++;
        if (target_index != -1) {
            target = (u8 *)((target_index << 8) + moby_array_short);
            class_id = *(s16 *)(target + 0xBC);
            if (class_id == 0x20F0) {
                func_L01_0044AA78(target, pvars->value, 0.0f);
            } else if (class_id == 0x24AE) {
                func_L01_0056E630(target, -1);
            } else if (class_id == 0x2140) {
                func_L01_00490168(target);
            }
        }
    }
}
