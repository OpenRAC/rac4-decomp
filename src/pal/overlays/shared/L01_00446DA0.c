#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} Snd_446DA0;

typedef struct {
    u8 pad0[0x24];
    Snd_446DA0 *x24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} Obj_446DA0;

typedef struct {
    u8 pad0[8];
    Obj_446DA0 *x8;
    f32 xC;
    u8 pad10[4];
    s16 x14;
    u8 x16;
    u8 pad17;
    s32 x18;
    s32 x1C;
} Vars_446DA0;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    Vars_446DA0 *xAC;
    u8 padB0[0xBE - 0xB0];
    u8 xBE;
} Moby_446DA0;

extern s32 D_00222B98;
extern u8 cameras[];
extern s32 D_0021DE3C;

extern s32 func_L01_00447100(Moby_446DA0 *);
extern void func_L01_00447448();
extern void func_00474368(void *, s32, s32);
extern s32 func_00453CE8(s32 *);
extern void func_00449A28(void *, void (*)(), void *);
extern s32 func_004E28D8(void *, s32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern s32 func_004E2EF0(s32, u32, void *);
extern void sound_stop_handle(s32);

void func_L01_00446DA0(Moby_446DA0 *m) {
    Vars_446DA0 *p;
    s32 first;

    if (m->x20 == 0) {
        func_L01_00447100(m);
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
            p->xC = 1.0f;
            p->x8->x98 = p->x8->x24->x10;
        }
        if (p->x16 == 1) {
            p->x8->x98 = 0;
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
            p->x1C = ((p->x18 << 2) + p->x18 + 2) / 6;
        }
        if (func_00453CE8(&p->x1C)) {
            if (p->x16 == 0) {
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
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            p->xC = 0.0f;
        }
        if (p->x16 == 0) {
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
            p->x1C = ((p->x18 << 2) + p->x18 + 2) / 6;
        }
        if (func_00453CE8(&p->x1C)) {
            if (p->x16 == 1) {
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
        func_00449A28(&D_00222B98, func_L01_00447448, m);
        if (p->x14 != -1) {
            if (func_004E28D8(m, p->x14) == 0) {
                p->x14 = -1;
            }
            if (p->x14 != -1) {
                return;
            }
        }
        if (D_0021DE3C == 1) {
            p->x14 = sound_play_class_at(0, 4, m, cameras, 0x20DC);
        } else {
            p->x14 = func_004E2EF0(0, 4, m);
        }
    } else if (p->x14 != -1) {
        sound_stop_handle(p->x14);
        p->x14 = -1;
    }
}
