/* Not matching yet: SIZE ours 824 / disc 832 (tools/try_func.py func_L00_0059EB48 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack */
#include "common.h"
#include "vu0.h"

typedef struct CamObj {
    u8 pad0[0x74];
    s32 f74;
    f32 f78;
    u8 f7C;
    u8 f7D;
    s16 f7E;
    s16 f80;
    s16 f82;
    s16 f84;
    u16 f86;
    u8 pad88;
    u8 f89;
    s16 f8A;
    s16 f8C;
    s16 f8E;
    u8 pad90[4];
    s32 f94;
    u8 pad98[0xB0 - 0x98];
} CamObj;

typedef struct Inst {
    u8 pad0[0xC];
    u16 fC;
    u8 padE[0x1C - 0xE];
    u8 *f1C;
    } Inst;

extern s32 D_0023A6D0[];
extern u8 D_0022CA80[];
extern u8 D_0023A610[4][0x30];
extern CamObj D_0022E2D0[4][0x30];
extern f32 D_0021E2C0[2];
extern Inst *D_002220D0;
extern s32 D_002220D4;
extern s32 D_002220C0[];
extern void func_0043A068(s32);
extern void func_L00_0059AA78(s32);
extern s32 func_L00_0059E998(s32);
extern void func_0043D780(s32, s32);

/* Resets the camera system: every player's camera, its object slots and the level's camera instances. */
void func_L00_0059EB48(void) {
    s32 i;
    s32 player;
    u8 *tail;
    f32 none;
    {
        s32 k = 15;
        s32 *slot = D_0023A6D0 + 15;
        for (; k >= 0; k--) {
            *slot-- = 0;
        }
    }
    player = 0;
    do {
        u8 *camera = D_0022CA80 + player * 0x470;
        u8 *follow;
        *(s32 *)(camera + 0x460) = 0;
        *(s32 *)(camera + 0x464) = 0;
        func_0043A068(player);
        follow = camera + 0x60;
        {
            vu0_q unit = vu0_pack(vu0_xy_zero(), vu0_pair_const(0x3F800000, 0x3F800000));
            *(vu0_q *)(camera + 0x80) = unit;
            *(vu0_q *)(camera + 0x90) = unit;
            *(vu0_q *)(camera + 0xA0) = unit;
        }
        *(vu0_q *)(camera + 0x420) = 0;
        *(s32 *)(camera + 0x54) = 0;
        *(vu0_q *)(camera + 0xC0) = *(vu0_q *)(camera + 0x190);
        *(s16 *)(camera + 0x2B0) = 0;
        qzero(camera + 0xB0);
        {
            u8 *used = D_0023A610[player];
            CamObj *object = D_0022E2D0[player];
            *(s32 *)(follow + 0xC4) = 0;
            *(s32 *)(follow + 0xE4) = 0;
            *(s32 *)(follow + 0xC0) = 0;
            *(s32 *)(follow + 0xCC) = 0;
            *(s32 *)(follow + 0xE8) = 0;
            D_0021E2C0[player] = 0.85f;
            *(f32 *)(follow + 0xAC) = *(f32 *)(follow + 0xB0) = *(f32 *)(follow + 0xB4) = *(f32 *)(follow + 0xB8) = *(f32 *)(follow + 0xBC) = *(f32 *)(camera + 0x1A8);
            for (i = 0x2F; i >= 0; i--) {
                object->f8E = 0;
                object->f94 = player;
                *used++ = 0;
                object++;
            }
        }
        tail = camera + 0x400;
        func_L00_0059AA78(player);
        i = 0;
        if (D_002220D4 > 0) {
            none = -1.0f;
            do {
                Inst *record = &D_002220D0[i];
                u8 *source = record->f1C;
                CamObj *object = &D_0022E2D0[player][i];
                s32 k;
                object->f84 = i;
                *(CamObj **)(source + 4) = &D_0022E2D0[player][i];
                object->f8E = 0;
                object->f89 = 0;
                object->f8A = 0;
                object->f82 = -1;
                object->f80 = -1;
                object->f7D = 0;
                object->f7E = 0;
                object->f78 = none;
                object->f7C = source[0x1C];
                D_0022E2D0[player][i].f74 = source[0x1F];
                D_0023A610[player][i] = 1;
                object->f86 = D_002220D0[i].fC;
                for (k = 1; k < 4; k++) {
                    D_0022E2D0[k][i].f86 = D_002220D0[i].fC;
                }
                object->f8C = func_L00_0059E998((s16)D_0022E2D0[player][i].f86);
                i++;
            } while (i < D_002220D4);
        }
        func_0043D780(player, 1);
        *(s16 *)(camera + 0x2B0) = 0;
        {
            *(s32 *)(tail + 0xC) = 0;
            *(s32 *)(tail + 4) = 0;
            *(s32 *)(camera + 0x400) = 0;
            *(s32 *)(tail + 0x10) = 0;
        }
        D_002220C0[player] = 0;
        player++;
    } while (player < 4);
}
