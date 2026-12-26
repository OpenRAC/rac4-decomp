#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type2 {
    u8 _p0[0x64];
    f32 f64;
} Type2;

typedef struct Type1 {
    u8 _p0[0x20];
    u8 f20;
    u8 _p21[0x15];
    u16 f36;
    u8 _p38[0x1D];
    u8 f55;
    u8 _p56[0x56];
    Type2 *fAC;
    u8 _pB0[0xE];
    u8 fBE;
} Type1;

extern void riser_init(Type1 *);
extern s32 sound_voice_is_active(s32 id, s32 owner);
extern s32 sound_play_moby(s32, s32, void *);
extern f32 moby_compute_anim_time(void *);
extern void sound_stop_by_index(s32, s32);
extern void func_L01_00493B48(void *object, s32 action);
extern void riser_place_part(Type1 *);

/* Set bit 0 of fBE; return whether it was clear before. */
static inline s32 first_time(Type1 *o) {
    u8 v = o->fBE;

    if ((v ^ 1) & 1) {
        o->fBE = v | 1;
        return 1;
    }
    return 0;
}

/* Updates a moby with a part that rises and sinks: keeps the progress at pvars +0x64 (0 lowered,
   1 raised) through the lowered, rising, raised and sinking states, then places the linked part. */
void riser_update(Type1 *o) {
    Type2 *s = o->fAC;

    switch (o->f20) {
    case 0:
        riser_init(o);
        break;
    case 1:
        if (first_time(o)) {
            o->f36 &= ~0x10;
            s->f64 = 0.0f;
        }
        break;
    case 2:
        if (!sound_voice_is_active(0, (s32)o)) {
            sound_play_moby(0, 4, o);
        }
        s->f64 = moby_compute_anim_time(o) / 12.0f;
        if (o->f55 & 2) {
            sound_stop_by_index(0, (s32)o);
            func_L01_00493B48(o, 3);
        }
        break;
    case 3:
        if (first_time(o)) {
            o->f36 |= 0x10;
            s->f64 = 1.0f;
        }
        break;
    case 4:
        if (!sound_voice_is_active(0, (s32)o)) {
            sound_play_moby(0, 4, o);
        }
        s->f64 = 1.0f - moby_compute_anim_time(o) / 5.0f;
        if (o->f55 & 2) {
            sound_stop_by_index(0, (s32)o);
            func_L01_00493B48(o, 1);
        }
        break;
    case 5:
        break;
    }
    riser_place_part(o);
}
