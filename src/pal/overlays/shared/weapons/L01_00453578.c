#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} Snd_453578;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0x24 - 0x20];
    Snd_453578 *x24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} Obj_453578;

typedef struct {
    s32 x0;
    Obj_453578 *x4;
    u8 pad8[4];
    f32 xC;
    s16 x10;
    u8 x12;
    u8 pad13[0x18 - 0x13];
    s32 x18;
    s32 x1C;
} Vars_453578;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    Vars_453578 *xAC;
    u8 padB0[0xBE - 0xB0];
    u8 xBE;
} Moby_453578;

extern s32 D_00222B98;
extern u8 cameras[];
extern s32 D_0021DE3C;
extern u8 *level_cuboids;

extern void func_L01_00453948(Moby_453578 *);
extern void func_L01_00453B90();
extern void func_00474368(void *, s32, s32);
extern s32 func_00453CE8(s32 *);
extern void func_00449A28(void *, void (*)(), void *);
extern s32 func_004E28D8(void *, s32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern s32 func_004E2EF0(s32, u32, void *);
extern void sound_stop_handle(s32);

void func_L01_00453578(Moby_453578 *m) {
    Vars_453578 *p;
    s32 first;

    if (m->x20 == 0) {
        func_L01_00453948(m);
    }
    p = m->xAC;
    switch (m->x20) {
    case 1:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            p->x4->x98 = p->x4->x24->x10;
        }
        if (p->x10 != -1) {
            if (func_004E28D8(m, p->x10) == 0) {
                p->x10 = -1;
            }
            if (p->x10 != -1) {
                goto playing;
            }
        }
        if (D_0021DE3C == 1) {
            p->x10 = sound_play_class_at(1, 4, m, cameras, 0x2108);
        } else {
            p->x10 = func_004E2EF0(1, 4, m);
        }
    playing:
        if (p->x12 == 0) {
            p->x4->x98 = 0;
            if (p->x10 != -1) {
                sound_stop_handle(p->x10);
                p->x10 = -1;
            }
            func_00474368(m, 2, -1);
        }
        break;
    case 2:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            if (D_0021DE3C == 1) {
                sound_play_class_at(2, 0, m, cameras, 0x2108);
            } else {
                func_004E2EF0(2, 0, m);
            }
            p->x1C = ((p->x18 << 2) + p->x18 + 2) / 6;
        }
        if (func_00453CE8(&p->x1C)) {
            if (p->x12 == 1) {
                func_00474368(m, 4, -1);
            } else {
                p->xC -= 0.060000002f;
                if (p->xC <= 0.0f) {
                    p->xC = 0.0f;
                    func_00474368(m, 3, -1);
                }
            }
        }
        break;
    case 3:
        if (p->x12 == 1) {
            func_00474368(m, 4, -1);
        }
        break;
    case 4:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            if (D_0021DE3C == 1) {
                sound_play_class_at(0, 0, m, cameras, 0x2108);
            } else {
                func_004E2EF0(0, 0, m);
            }
            p->x1C = ((p->x18 << 2) + p->x18 + 2) / 6;
        }
        if (func_00453CE8(&p->x1C)) {
            if (p->x12 == 0) {
                func_00474368(m, 2, -1);
            } else {
                p->xC += 0.060000002f;
                if (1.0f <= p->xC) {
                    p->xC = 1.0f;
                    func_00474368(m, 1, -1);
                }
            }
        }
        break;
    }
    if (0.0f < p->xC) {
        p->x4->x10 = *(u128 *)((p->x0 << 7) + level_cuboids + 0x30);
        func_00449A28(&D_00222B98, func_L01_00453B90, m);
    }
}
