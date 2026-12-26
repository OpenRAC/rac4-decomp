/* cflags: -G0 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q r[3];
} Mtx3;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x10];
    f32 scale;
    u8 pad28[0x1C];
    u16 moby_flags;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad36[0x6A - 0x36];
    u16 state_frames;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct Hero **pvars;
    u8 padB0[0xC0 - 0xB0];
    Mtx3 fC0;
};

typedef struct Hero {
    u8 pad0[0x22A0];
    Moby *f22A0[4];
    u8 pad22B0[0x22F0 - 0x22B0];
    Moby *weapon_moby;
    u8 pad22F4[0x230A - 0x22F4];
    u8 weapon_busy;
    u8 pad230B[0x2318 - 0x230B];
    s32 weapon_id;
    u8 pad231C[0x25CC - 0x231C];
    s32 state;
    u8 pad25D0[0x2664 - 0x25D0];
    u8 item_switch_blocked;
    u8 pad2665[0x266B - 0x2665];
    u8 wrench_requested;
    u8 pad266C[0x2EF0 - 0x266C];
    u8 *moby;
    u8 pad2EF4[0x2FCC - 0x2EF4];
    Moby *wrench_effect_moby;
} Hero;

typedef struct {
    Mtx3 m;
    vu0_q pos;
} Bone;

extern s32 game_state;
extern u8 D_0021DEC4;
extern void sound_stop_moby_voices_ntsc(s32 object, s32 only_flagged);
extern s32 func_00526388(Hero *hero);
extern void moby_delete(void *);
extern void matrix_normalize_columns(Mtx3 *);
extern void evp_pkey_retain_forward(u8 *object);
extern void moby_joint_world_matrix_pal(u8 *, s32, Bone *);

static inline void copyRotation(Mtx3 *dst, const Mtx3 *src)
{
    dst->r[0] = src->r[0];
    dst->r[1] = src->r[1];
    dst->r[2] = src->r[2];
}

static inline void hide(Moby *m)
{
    m->collision = 0;
    m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
    sound_stop_moby_voices_ntsc((s32)m, 1);
}

/* Keeps an object attached to a hero: hides it or shows it by the hero's state, removes it when
   it is no longer wanted, and copies the position and axes of the hero's object or of bone 0. */
void hero_attachment_update(Moby *moby)
{
    Hero *hero = *moby->pvars;
    Bone bone;
    s32 i;

    if (moby->state == 0) {
        moby->f30 = 0xFF;
        hero->wrench_requested = 1;
        if (hero->weapon_id != 1) {
            hide(moby);
            if (hero->wrench_effect_moby == moby) {
                hero->wrench_effect_moby = NULL;
                moby_delete(moby);
                return;
            }
        } else {
            hero->weapon_moby->mode_flags |= 0x80;
            moby->state = 1;
            moby->mode_flags |= 0x100;
            moby->scale = moby->class_data->scale * 1.2f;
        }
        moby->state_frames = 0;
    }
    if (moby->state != 1)
        return;
    if (moby->state_frames < 200)
        moby->state_frames++;
    if (hero->weapon_id != 1) {
        hide(moby);
        if (hero->wrench_effect_moby == moby) {
            hero->wrench_effect_moby = NULL;
            moby_delete(moby);
            return;
        }
    } else {
        if (game_state == 2 || (hero->item_switch_blocked != 0 && hero->state != 0x37)) {
            hide(moby);
            return;
        }
        if ((func_00526388(hero) == 2 || hero->state == 1 || hero->state == 0x1D) && hero->weapon_busy == 0) {
            hide(moby);
        } else if (D_0021DEC4 == 0) {
            hide(moby);
            hero->weapon_moby->mode_flags &= ~0x80;
            if (hero->wrench_effect_moby == moby) {
                hero->wrench_effect_moby = NULL;
                moby_delete(moby);
                return;
            }
        } else {
            hero->weapon_moby->mode_flags |= 0x80;
            for (i = 0; i < 4; i++) {
                if (hero->f22A0[i] != NULL)
                    hero->f22A0[i]->mode_flags |= 0x80;
            }
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= moby->class_data->moby_flags & 0x1000;
            moby->collision = moby->class_data->collision;
        }
    }
    if (hero->weapon_id == 1) {
        moby->position = hero->weapon_moby->position;
        moby->fC0 = hero->weapon_moby->fC0;
        matrix_normalize_columns(&moby->fC0);
        evp_pkey_retain_forward((u8 *)moby);
    } else {
        moby_joint_world_matrix_pal(hero->moby, 0, &bone);
        moby->position = bone.pos;
        copyRotation(&moby->fC0, &bone.m);
        matrix_normalize_columns(&moby->fC0);
        evp_pkey_retain_forward((u8 *)moby);
    }
}
