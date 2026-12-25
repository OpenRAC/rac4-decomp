/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/level_01.h"

typedef struct {
    vu0_q basis[4];
    u8 pad40[0x40];
} Transform;

/* Keep the retail gp-relative load. The strong definition is in src/pal/overlays/shared/effects/L01_003CEE88.c. */
u8 *D_L01_00220C20 = 0;
vu0_q *D_L01_00220C58 = 0;
extern s32 D_00390250[];
extern u8 *D_00222D18;
extern Transform *level_cuboids;
extern vu0_q *D_L00_00222350;
extern void func_0044E158(void *, s32);

/* Places the four corners of an opening's frame at the box that belongs to it and draws the
   quad. */
void func_L01_003CD4E8(s32 index) {
    u8 *state = *(u8 **)(D_L01_00220C20 + 0xAC);
    s32 slot = *(s32 *)(state + 0x54);
    s32 *remap = *(s32 **)(D_00222D18 + slot * 0x30 + 0x40);
    Transform *transform = &level_cuboids[remap[D_00390250[index]]];
    s32 i, acc;
    vu0_q point;

    for (i = 0; i < 4; i++) {
        point = D_L01_00220C58[i];
        D_L00_00222350[i] = vu0_turn_point_acc(point, transform->basis[0], transform->basis[1], transform->basis[2], transform->basis[3], acc);
    }
    func_0044E158(&D_L00_00222350, 1);
}
