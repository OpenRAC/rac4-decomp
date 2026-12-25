/* cflags: -G0 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern s32 game_state;
extern u8 D_0021DE3C;
extern void func_004E1A58(s32 object, s32 only_flagged);
extern s32 func_00525190(Hero *hero);
extern void moby_delete(void *);
extern void func_004FDD10(Mtx3 *);
extern void func_L00_00520F68(u8 *object);
extern void moby_joint_world_matrix(u8 *, s32, Bone *);

static inline void copyRotation(Mtx3 *dst, const Mtx3 *src)
{
    dst->r[0] = src->r[0];
    dst->r[1] = src->r[1];
    dst->r[2] = src->r[2];
}

static inline void hide(Moby *m)
{
    m->f98 = 0;
    m->f34 = (m->f34 | 0x41) & ~0x1000;
    func_004E1A58((s32)m, 1);
}

/* Keeps an object attached to a hero: hides it or shows it by the hero's state, removes it when
   it is no longer wanted, and copies the position and axes of the hero's object or of bone 0. */
void func_L01_0047DE90(Moby *moby)
{
    Hero *hero = *moby->fAC;
    Bone bone;
    s32 i;

    if (moby->f20 == 0) {
        moby->f30 = 0xFF;
        hero->f266B = 1;
        if (hero->f2318 != 1) {
            hide(moby);
            if (hero->f2FCC == moby) {
                hero->f2FCC = NULL;
                moby_delete(moby);
                return;
            }
        } else {
            hero->f22F0->f34 |= 0x80;
            moby->f20 = 1;
            moby->f34 |= 0x100;
            moby->f70 = moby->f24->f24 * 1.2f;
        }
        moby->f6A = 0;
    }
    if (moby->f20 != 1)
        return;
    if (moby->f6A < 200)
        moby->f6A++;
    if (hero->f2318 != 1) {
        hide(moby);
        if (hero->f2FCC == moby) {
            hero->f2FCC = NULL;
            moby_delete(moby);
            return;
        }
    } else {
        if (game_state == 2 || (hero->f2664 != 0 && hero->f25CC != 0x37)) {
            hide(moby);
            return;
        }
        if ((func_00525190(hero) == 2 || hero->f25CC == 1 || hero->f25CC == 0x1D) && hero->f230A == 0) {
            hide(moby);
        } else if (D_0021DE3C == 0) {
            hide(moby);
            hero->f22F0->f34 &= ~0x80;
            if (hero->f2FCC == moby) {
                hero->f2FCC = NULL;
                moby_delete(moby);
                return;
            }
        } else {
            hero->f22F0->f34 |= 0x80;
            for (i = 0; i < 4; i++) {
                if (hero->f22A0[i] != NULL)
                    hero->f22A0[i]->f34 |= 0x80;
            }
            moby->f34 &= ~0x41;
            moby->f34 |= moby->f24->f44 & 0x1000;
            moby->f98 = moby->f24->f10;
        }
    }
    if (hero->f2318 == 1) {
        moby->f10 = hero->f22F0->f10;
        moby->fC0 = hero->f22F0->fC0;
        func_004FDD10(&moby->fC0);
        func_L00_00520F68((u8 *)moby);
    } else {
        moby_joint_world_matrix(hero->f2EF0, 0, &bone);
        moby->f10 = bone.pos;
        copyRotation(&moby->fC0, &bone.m);
        func_004FDD10(&moby->fC0);
        func_L00_00520F68((u8 *)moby);
    }
}
