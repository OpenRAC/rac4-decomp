/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 near;
    f32 far;
    u8 pad08[4];
    s32 fC;
    s32 low;
    s32 high;
    u8 loops;
    u8 flags;
    s16 kind;
} Sound;

typedef struct {
    u32 f0;
    Sound *sound;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8 f10;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    s32 f1C;
    vu0_q pos;
    vu0_q f30;
    s32 f40;
    u8 pad44[8];
    f32 f4C;
    s32 f50;
    u32 f54;
    u8 pad58[0x28];
} Voice;

typedef struct {
    u8 pad000[0x2C0];
    Voice voices[32];
} Bank;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xB8 - 0x20];
    struct Moby *parent;
} Moby;

typedef struct {
    u32 f0;
    u8 pad4[0x266D - 0x4];
    u8 f266D;
} Hero;

typedef struct {
    vu0_q pos;
    u8 pad10[0x460];
} Camera;

extern Bank D_001D2200;
extern s32 D_0021DD88;
extern s32 split_screen_mode;
extern s32 is_online_game;
u8 D_0021FCC6 = 0;
s32 D_0021FCE0 = 0;
extern s32 D_00220B88;
extern u32 D_00220B90;
extern Camera cameras[];

extern s32 rand_below(s32);
extern s32 func_004E0148(const void *, s32, f32, f32, f32);
extern s32 func_004E0248(Voice *, vu0_q *, vu0_q *, s32);
extern s32 sound_voice_find_free(Moby *);
extern Hero *func_005112C8(Moby *);
extern s32 func_00525190(Hero *);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* The player that a moby hangs on, or none. */
static __inline__ Hero *hero_of(Moby *moby) {
    Hero *hero = func_005112C8(moby);
    Hero *found = 0;

    if (hero != 0) {
        found = (hero->f0 & D_00220B90) >> D_00220B88 ? 0 : hero;
    }
    return found;
}

/* Takes a free voice for a sound and queues it to start, at a moby (one unit up), at a position, or without one.
   Returns the voice's index, or -1 if none is free, if it would be too quiet to hear, or if the sound loops and flag 4
   does not say so. */
s32 func_004E1C00(Sound *sound, u32 flags, Moby *moby, vu0_q *position, s32 volume) {
    s32 heard = 0;
    s32 once = sound->loops == 0;
    s32 index;
    s32 pitch;

    if (!(flags & 4) ? (once ^ 1) != 0 : once) {
        return -1;
    }
    index = sound_voice_find_free(moby);
    if (index >= 0) {
        if (D_0021FCE0 != 0) {
            sound->fC = sound->fC > 0x400 ? 0x400 : sound->fC;
        }
        D_001D2200.voices[index].f50 = 0;
        D_001D2200.voices[index].sound = sound;
        D_001D2200.voices[index].f8 = sound->kind;
        D_001D2200.voices[index].fA = -1;
        D_001D2200.voices[index].fC = volume;
        D_001D2200.voices[index].f1C = 0;
        D_001D2200.voices[index].f40 = 0;
        D_001D2200.voices[index].f4C = -1.0f;
        D_001D2200.voices[index].f30 = 0;
        if (position != 0 || moby != 0) {
            if (moby != 0) {
                D_001D2200.voices[index].pos = moby->pos;
                D_001D2200.voices[index].pos = vu0_add_z(D_001D2200.voices[index].pos, vu0_const_x(0x3F800000));
            } else {
                D_001D2200.voices[index].pos = *position;
            }
        } else {
            flags |= 0x11;
            qzero_r(&D_001D2200.voices[index].pos);
        }
        if ((sound->flags & 0x40) && moby != 0 && moby->parent != 0) {
            Hero *hero = hero_of(moby->parent);

            if (hero != 0 && (is_online_game != 1 || hero->f266D != 0) && func_00525190(hero)) {
                D_001D2200.voices[index].f54 |= 0x100;
            }
        }
        if (!(flags & 0x10)) {
            if (split_screen_mode != 0) {
                s32 i;
                s32 limit;

                for (i = 0; i < split_screen_mode + 1; i++) {
                    f32 far = distance(&D_001D2200.voices[index].pos, &cameras[i].pos);
                    Sound *s = D_001D2200.voices[index].sound;

                    heard += func_004E0148(s, 1, far, s->near, s->far);
                }
                limit = 0x400 - D_0021DD88;
                if (limit < heard) {
                    heard = limit;
                }
            } else {
                heard = func_004E0248(&D_001D2200.voices[index], &D_001D2200.voices[index].pos, 0, 0);
            }
        } else {
            heard = volume;
        }
        if (heard < 0x20) {
            return -1;
        }
        D_001D2200.voices[index].f54 = flags;
        D_001D2200.voices[index].f10 = 7;
        D_001D2200.voices[index].fE = 0;
        if (sound->high != sound->low) {
            pitch = rand_below(sound->high - sound->low) + sound->low;
        } else {
            pitch = sound->high;
        }
        D_001D2200.voices[index].f18 = 0;
        D_001D2200.voices[index].f14 = pitch;
        D_001D2200.voices[index].f0 = 0xFFFFFFFF;
        D_001D2200.voices[index].f13 = D_0021FCC6++;
    } else {
        index = -1;
    }
    return index;
}
