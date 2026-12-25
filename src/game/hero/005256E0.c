/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x390];
    vu0_q f390;
} View;

typedef struct {
    u8 pad0[0x5F4];
    s16 f5F4;
    u8 pad5F6[0x1960 - 0x5F6];
    vu0_q f1960;
    u8 pad1970[0x1A24 - 0x1970];
    f32 f1A24, f1A28;
    s32 f1A2C;
    vu0_q f1A30, f1A40;
    u16 f1A50;
    u8 pad1A52[0x1A94 - 0x1A52];
    f32 f1A94;
    u8 pad1A98[0x1AE0 - 0x1A98];
    s32 f1AE0;
    u8 pad1AE4[0x1AFC - 0x1AE4];
    f32 f1AFC;
    u8 pad1B00[0x2EFC - 0x1B00];
    View *f2EFC;
    u8 pad2F00[0x10];
    s32 f2F10;
} Player;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[8];
} Options;

extern Options D_00171D38;
extern s32 current_level[1];
extern s32 D_0021EE28[1];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Sets the camera of a player to one of three modes: normal, behind the view or fixed. */
void func_005256E0(Player *p, s32 mode) {
    if (mode == 0) {
        D_00171D38.fA8[p->f2F10] = 0;
        p->f1A30 = 0;
        p->f1A40 = 0;
        p->f1A50 |= 1;
        p->f1AFC = 1.15f;
        p->f1A24 = 1.553343f;
        p->f1A28 = -1.553343f;
        p->f1AE0 = 0;
        p->f5F4 = 0;
    } else {
        p->f1960 = unit_of(p->f2EFC->f390);
        p->f1A30 = 0;
        p->f1A40 = 0;
        p->f1A50 &= ~1;
        switch (mode) {
        case 2:
            D_00171D38.fA8[p->f2F10] = mode;
            p->f1AE0 = mode;
            if (D_0021EE28[0] != 0) {
                p->f1A24 = 1.2217305f;
                p->f1A28 = -1.2217305f;
            } else {
                p->f1A24 = 1.553343f;
                p->f1A28 = -1.553343f;
            }
            p->f1AFC = 1.15f;
            break;
        case 1:
            D_00171D38.fA8[p->f2F10] = mode;
            p->f1AE0 = mode;
            if (current_level[0] == mode) {
                p->f1A30 = vu0_set_x(p->f1A30, vu0_const_x(0xC0C00000));
                p->f1A94 = 6.0f;
            } else {
                p->f1A30 = vu0_set_x(p->f1A30, vu0_const_x(0xC0C00000));
                p->f1A94 = 6.0f;
            }
            p->f1A30 = vu0_set_z(p->f1A30, vu0_const_x(0));
            p->f1A24 = 1.2217305f;
            p->f1A28 = -1.2217305f;
            p->f1AFC = 2.0f;
            break;
        }
    }
}
