/* cflags: -G0 -mno-split-addresses */
/* Not matched: PAL SCES_532.85.
 * BYTES 17/804 (9 words differ).
 * All differences are in the final bone copy after func_0046D160: retail loads matrix row 0, the
 * position and matrix row 1, stores those three, then loads row 2; ours loads all four quadwords first. Retail's order needs the destination
 * pointer assigned twice, which no natural C form found gives.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_0047F3F0 nonmatching/pal/shared/func_L01_0047F3F0.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q r[3];
} Mtx3;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 f44;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0x6A - 0x36];
    u16 f6A;
    u8 pad6C[4];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    struct Hero **fAC;
    u8 padB0[0xC0 - 0xB0];
    Mtx3 fC0;
};

typedef struct Hero {
    u8 pad0[0x22A0];
    Moby *f22A0[4];
    u8 pad22B0[0x22F0 - 0x22B0];
    Moby *f22F0;
    u8 pad22F4[0x230A - 0x22F4];
    u8 f230A;
    u8 pad230B[0x2318 - 0x230B];
    s32 f2318;
    u8 pad231C[0x25CC - 0x231C];
    s32 f25CC;
    u8 pad25D0[0x2664 - 0x25D0];
    u8 f2664;
    u8 pad2665[0x266B - 0x2665];
    u8 f266B;
    u8 pad266C[0x2EF0 - 0x266C];
    u8 *f2EF0;
    u8 pad2EF4[0x2FCC - 0x2EF4];
    Moby *f2FCC;
} Hero;

typedef struct {
    Mtx3 m;
    vu0_q pos;
} Bone;

extern s32 D_0021DE3C;
extern u8 D_0021DEC4;
extern void func_004E1A58(s32 object, s32 only_flagged);
extern s32 func_00526388(Hero *hero);
extern void func_0046BDD0(void *);
extern void func_004FED80(Mtx3 *);
extern void func_L00_00508378(u8 *object);
extern void func_0046D160(u8 *, s32, Bone *);

static inline void hide(Moby *m)
{
    m->f98 = 0;
    m->f34 = (m->f34 | 0x41) & ~0x1000;
    func_004E1A58((s32)m, 1);
}

/* Per-frame update: on the first call shows owner->f22F0 or hides itself; while f20 == 1 it hides itself or flags owner->f22F0 and f22A0[] (0x80), then copies position and matrix from owner->f22F0 or from func_0046D160(owner->f2EF0). */
void func_L01_0047F3F0(Moby *m)
{
    Hero *hero = *m->fAC;
    Bone bone;
    s32 i;
    Mtx3 *mtx;

    if (m->f20 == 0) {
        m->f30 = 0xFF;
        hero->f266B = 1;
        if (hero->f2318 != 1) {
            hide(m);
            if (hero->f2FCC == m) {
                hero->f2FCC = 0;
                func_0046BDD0(m);
                return;
            }
        } else {
            hero->f22F0->f34 |= 0x80;
            m->f20 = 1;
            m->f34 |= 0x100;
            m->f70 = m->f24->f24 * 1.2f;
        }
        m->f6A = 0;
    }
    if (m->f20 != 1)
        return;
    if (m->f6A < 200)
        m->f6A++;
    if (hero->f2318 != 1) {
        hide(m);
        if (hero->f2FCC == m) {
            hero->f2FCC = 0;
            func_0046BDD0(m);
            return;
        }
    } else {
        if (D_0021DE3C == 2 || (hero->f2664 != 0 && hero->f25CC != 0x37)) {
            hide(m);
            return;
        }
        if ((func_00526388(hero) == 2 || hero->f25CC == 1 || hero->f25CC == 0x1D) && hero->f230A == 0) {
            hide(m);
        } else if (D_0021DEC4 == 0) {
            hide(m);
            hero->f22F0->f34 &= ~0x80;
            if (hero->f2FCC == m) {
                hero->f2FCC = 0;
                func_0046BDD0(m);
                return;
            }
        } else {
            hero->f22F0->f34 |= 0x80;
            for (i = 0; i < 4; i++) {
                if (hero->f22A0[i] != 0)
                    hero->f22A0[i]->f34 |= 0x80;
            }
            m->f34 &= ~0x41;
            m->f34 |= m->f24->f44 & 0x1000;
            m->f98 = m->f24->f10;
        }
    }
    if (hero->f2318 == 1) {
        m->f10 = hero->f22F0->f10;
        m->fC0 = hero->f22F0->fC0;
        func_004FED80(&m->fC0);
        func_L00_00508378((u8 *)m);
    } else {
        func_0046D160(hero->f2EF0, 0, &bone);
        mtx = &m->fC0;
        m->f10 = bone.pos;
        *mtx = bone.m;
        func_004FED80(mtx);
        func_L00_00508378((u8 *)m);
    }
}
