/* cflags: -ffast-math -fno-thread-jumps -G16 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 count;
} Sequence;

typedef struct {
    u8 pad0[0x48];
    Sequence *seqs[1];
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x44 - 0x28];
    f32 frame;
    u8 pad48[0x54 - 0x48];
    u8 anim;
} Moby;

typedef struct {
    u8 pad0[0x378];
    s32 f378;
    u8 pad37C[0x5F4 - 0x37C];
    s16 f5F4;
    u8 f5F6;
    u8 pad5F7[0x640 - 0x5F7];
    f32 rate;
    u8 pad644[0x1784 - 0x644];
    f32 speed;
    u8 pad1788[0x1AE0 - 0x1788];
    s32 f1AE0;
    u8 pad1AE4[0x1C8E - 0x1AE4];
    u8 f1C8E;
    u8 pad1C8F[0x2318 - 0x1C8F];
    s32 weapon;
    u8 pad231C[0x25C4 - 0x231C];
    f32 f25C4;
    u8 pad25C8[4];
    s32 state;
    s32 gait;
    u8 pad25D4[0x2E08 - 0x25D4];
    f32 f2E08;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *camera;
    u8 pad2F04[0x2FC0 - 0x2F04];
    f32 f2FC0;
} Hero;

typedef struct {
    f32 low;
    f32 high;
    f32 pad8[2];
} Band;

typedef struct {
    f32 value;
} Rate;

extern const Band D_003D3858[];
extern s32 D_00220CE0[2][2];
extern Rate seconds_per_frame;
extern s32 func_0048F878(s32, s32, void *, void *);
extern s32 func_00515718(Hero *);
extern void hero_set_anim(Hero *, s32, s32, f32, s32);

/* Keeps a value between a low and a high limit. */
static __inline__ f32 clamp(f32 value, f32 low, f32 high) {
    value = value < low ? low : value;
    return value > high ? high : value;
}

/* Sets the hero's walking or strafing animation and its playback rate from his speed. The gait goes down or up until
 * the speed fits its band; a new gait goes on at the matching frame of its own animation. */
void func_00521818(Hero *h) {
    if ((h->f5F4 != 0
         || (h->f1AE0 == 1 && func_0048F878(0x28, 2, 0, h->camera) != 0 && func_00515718(h) != 1
             && func_00515718(h) != 0xF))
        && h->state != 0x10 && h->f5F6 != 0) {
        s32 anim = 8;

        if (h->weapon == 6 || h->weapon == 7 || h->weapon == 3 || h->weapon == 8
            || h->weapon == 9 || h->weapon == 16)
            anim = 0x5B;
        else if (h->weapon == 5)
            anim = 0x5F;
        else if (h->weapon == 2)
            anim = 0x5D;
        else if (h->weapon == 4 || h->weapon == 10)
            anim = 0x61;
        if (h->moby->anim != anim)
            hero_set_anim(h, anim, 0, 11.0f, 0);
        h->rate = clamp(h->speed * 10.0f, 0.7f, 1.2f);
    } else {
        if (h->moby->anim == 8 || h->moby->anim == 0x5D || h->moby->anim == 0x5B) {
            s32 anim;

            hero_set_anim(h, h->gait + 6, 0, 7.0f, 0);
            anim = h->gait + 6;
            if (h->weapon == 2 && anim == 7)
                hero_set_anim(h, 0x56, 0, 7.0f, 0);
        } else if (h->f378 >= 5 && h->f1C8E == 0) {
            s32 old = h->gait;
            s32 below = h->speed < D_003D3858[h->gait].low * h->f2FC0 * seconds_per_frame.value * h->f25C4;

            if (below || D_003D3858[h->gait].high * h->f2FC0 * seconds_per_frame.value * h->f25C4 < h->speed) {
                s32 gait;
                s32 low;

                if (below) {
                    while (h->speed < D_003D3858[h->gait].low * h->f2FC0 * seconds_per_frame.value * h->f25C4)
                        h->gait--;
                } else {
                    while (D_003D3858[h->gait].high * h->f2FC0 * seconds_per_frame.value * h->f25C4 < h->speed)
                        h->gait++;
                }
                gait = h->gait > -1 ? h->gait : 0;
                low = gait < 2 ? gait : 1;
                h->gait = low;
                if (low == 0 && 0.22f < h->f2E08)
                    h->gait = -1;
                if (old != h->gait) {
                    s32 new_gait = h->gait;
                    s32 next = new_gait + 6;
                    s32 last = old + 6;
                    s32 key = (s32)h->moby->frame * h->moby->cls->seqs[next]->count
                              / h->moby->cls->seqs[last]->count;
                    s32 offset = D_00220CE0[old][new_gait];
                    s32 anim = next;

                    if (anim == 7) {
                        if (h->weapon == 6 || h->weapon == 7 || h->weapon == 3 || h->weapon == 8
                            || h->weapon == 9 || h->weapon == 16)
                            anim = 0x5C;
                        else if (h->weapon == 5)
                            anim = 0x5E;
                        else if (h->weapon == 4 || h->weapon == 10)
                            anim = 0x60;
                    }
                    key += offset;
                    hero_set_anim(h, anim, key % h->moby->cls->seqs[anim]->count, 8.0f, 0);
                    if (h->weapon == 2 && anim == 7)
                        hero_set_anim(h, 0x56, key % h->moby->cls->seqs[h->gait + 6]->count, 8.0f, 0);
                }
            }
        }
        switch (h->gait) {
        case 0:
            h->rate = clamp(h->speed * 157.0f, 0.6f, 2.0f);
            break;
        case 1: {
            s32 anim = 7;

            h->rate = clamp(h->speed * 13.0f, 0.6f, 2.2f);
            if (h->weapon == 6 || h->weapon == 7 || h->weapon == 3 || h->weapon == 8
                || h->weapon == 9 || h->weapon == 16)
                anim = 0x5C;
            else if (h->weapon == 5)
                anim = 0x5E;
            else if (h->weapon == 2)
                anim = 0x56;
            else if (h->weapon == 4 || h->weapon == 10)
                anim = 0x60;
            if (h->moby->anim != anim) {
                Sequence *seq = h->moby->cls->seqs[anim];
                s32 gait = h->gait;
                s32 key = (s32)h->moby->frame * h->moby->cls->seqs[gait + 6]->count
                              / h->moby->cls->seqs[gait + 6]->count
                          + D_00220CE0[gait][gait];

                hero_set_anim(h, anim, key % seq->count, 4.0f, 0);
            }
            break;
        }
        }
    }
}
