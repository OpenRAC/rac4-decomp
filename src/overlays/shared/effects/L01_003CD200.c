/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x54];
    s32 f54;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type2;

typedef struct {
    s32 *f0;
    u8 pad4[0x2C];
} Type3;

typedef struct {
    u8 pad0[0x40];
    Type3 f40[1];
} Type4;

typedef struct {
    vu0_q f0[8];
} Type5;

Type2 *D_00220B70 = 0;
extern vu0_q D_003A0C10[];
vu0_q *D_00220BA8 = D_003A0C10;
extern vu0_q *quad_corners;
extern Type4 *D_00222C18;
extern Type5 *level_cuboids;
extern s32 D_00390250[];
extern void draw_buffers_submit_quad(void *, s32);

/* Places the four corners of an opening's frame at the box that belongs to it and draws the
   quad. */
void func_L01_003CD200(s32 index) {
    Type3 *row = (Type3 *)(D_00220B70->fAC->f54 * sizeof(Type3) + (u32)D_00222C18 + 0x40);
    Type5 *box = &level_cuboids[row->f0[D_00390250[index]]];
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_corners[i] = vu0_turn_onto(D_00220BA8[i], box->f0, box->f0[3]);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
