/* cflags: @divpad -G16 -ffast-math -fno-thread-jumps */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 frames;
} Sequence;

typedef struct {
    u8 pad0[0x48];
    Sequence *sequences[128];
} Animations;

typedef struct {
    u8 pad0[0x24];
    Animations *animations;
    u8 pad28[0x1C];
    f32 frame;
    u8 pad48[0xC];
    u8 sequence;
} Model;

typedef struct {
    u8 pad0[0x378];
    s32 ticks;
    u8 pad37C[0x5F4 - 0x37C];
    s16 grounded;
    u8 moving;
    u8 pad5F7[0x640 - 0x5F7];
    f32 rate;
    u8 pad644[0x1784 - 0x644];
    f32 speed;
    u8 pad1788[0x1AE0 - 0x1788];
    s32 mode;
    u8 pad1AE4[0x1C8E - 0x1AE4];
    u8 locked;
    u8 pad1C8F[0x2318 - 0x1C8F];
    s32 kind;
    u8 pad231C[0x25C4 - 0x231C];
    f32 scale;
    u8 pad25C8[4];
    s32 action;
    s32 gait;
    u8 pad25D4[0x2E08 - 0x25D4];
    f32 f2E08;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Model *model;
    u8 pad2EF4[12];
    void *controller;
    u8 pad2F04[0x2FC0 - 0x2F04];
    f32 factor;
} Player;

typedef struct {
    f32 low, high, f8, fC;
} Range;

/* Speed limits of the gaits, indexed from zero. */
extern const Range hero_gait_speed_bands[];
extern f32 seconds_per_frame;
/* Frame offset between two gaits: [old gait][new gait]. */
extern s32 walk_anim_phase_offsets[2][2];
extern s32 pad_pressed_within(s32, s32, s32 *, void *);
extern s32 hero_get_held_weapon_id(Player *);
extern void hero_set_anim(void *, s32, f32, s32, s32);

static inline f32 clampRate(f32 f, f32 low, f32 high)
{
    f = f < low ? low : f;
    return f > high ? high : f;
}

static inline f32 divide(f32 a, f32 b)
{
    return a / b;
}

static inline void add(s32 *value, s32 n)
{
    *value += n;
}

/* Select a movement animation, preserving the frame phase across gait changes. */
void hero_update_walk_anim(Player *p)
{
    s32 old, next, clipped, down;
    s32 seq, baseSeq, scaled, shift, phase;
    s32 runSeq, runPhase;

    if (p->grounded == 0) {
        if (p->mode != 1 || !pad_pressed_within(0x28, 2, NULL, p->controller) ||
            hero_get_held_weapon_id(p) == 1 || hero_get_held_weapon_id(p) == 15) {
            goto normal;
        }
    }
    if (p->action != 16 && p->moving) {
        s32 movingSeq;

        movingSeq = 8;
        if (p->kind == 6 || p->kind == 7 || p->kind == 3 || p->kind == 8 || p->kind == 9 || p->kind == 16) movingSeq = 91;
        else if (p->kind == 5) movingSeq = 95;
        else if (p->kind == 2) movingSeq = 93;
        else if (p->kind == 4 || p->kind == 10) movingSeq = 97;
        if (p->model->sequence != movingSeq) {
            hero_set_anim(p, movingSeq, 9.0f, 0, 0);
        }
        p->rate = clampRate(divide(p->speed * 5.0f, 6.0f) * 10.0f, 0.7f, 1.2f);
        return;
    }
normal:
    if (p->model->sequence == 8 || p->model->sequence == 93 || p->model->sequence == 91) {
        hero_set_anim(p, p->gait + 6, 6.0f, 0, 0);
        next = p->gait + 6;
        if (p->kind == 2 && next == 7) {
            hero_set_anim(p, 86, 6.0f, 0, 0);
        }
    } else if (p->ticks >= 4 && !p->locked) {
        old = p->gait;
        down = p->speed < hero_gait_speed_bands[p->gait].low * p->factor * seconds_per_frame * p->scale;
        if (down || p->speed > hero_gait_speed_bands[p->gait].high * p->factor * seconds_per_frame * p->scale) {
            if (down) {
                while (p->speed < hero_gait_speed_bands[p->gait].low * p->factor * seconds_per_frame * p->scale) {
                    add(&p->gait, -1);
                }
            } else {
                while (p->speed > hero_gait_speed_bands[p->gait].high * p->factor * seconds_per_frame * p->scale) {
                    add(&p->gait, 1);
                }
            }
            clipped = p->gait < 0 ? 0 : p->gait;
            p->gait = clipped > 1 ? 1 : clipped;
            if (p->gait == 0 && p->f2E08 > 0.22f) {
                p->gait = -1;
            }
            if (old != p->gait) {
                baseSeq = p->gait + 6;
                scaled = (s32)p->model->frame * p->model->animations->sequences[p->gait + 6]->frames / p->model->animations->sequences[old + 6]->frames;
                shift = walk_anim_phase_offsets[old][p->gait];
                seq = baseSeq;
                if (seq == 7) {
                    if (p->kind == 6 || p->kind == 7 || p->kind == 3 || p->kind == 8 || p->kind == 9 || p->kind == 16) seq = 92;
                    else if (p->kind == 5) seq = 94;
                    else if (p->kind == 4 || p->kind == 10) seq = 96;
                }
                phase = scaled + shift;
                hero_set_anim(p, seq, 7.0f, phase % p->model->animations->sequences[seq]->frames, 0);
                if (p->kind == 2 && seq == 7) {
                    hero_set_anim(p, 86, 7.0f, phase % p->model->animations->sequences[p->gait + 6]->frames, 0);
                }
            }
        }
    }
    switch (p->gait) {
    case 0:
        p->rate = clampRate(p->speed * 130.83333f, 0.6f, 2.0f);
        break;
    case 1:
        p->rate = clampRate(p->speed * 10.833333f, 0.6f, 2.2f);
        runSeq = 7;
        if (p->kind == 6 || p->kind == 7 || p->kind == 3 || p->kind == 8 || p->kind == 9 || p->kind == 16) runSeq = 92;
        else if (p->kind == 5) runSeq = 94;
        else if (p->kind == 2) runSeq = 86;
        else if (p->kind == 4 || p->kind == 10) runSeq = 96;
        if (p->model->sequence != runSeq) {
            runPhase = (s32)p->model->frame * p->model->animations->sequences[p->gait + 6]->frames / p->model->animations->sequences[p->gait + 6]->frames;
            runPhase += walk_anim_phase_offsets[p->gait][p->gait];
            hero_set_anim(p, runSeq, 3.0f, runPhase % p->model->animations->sequences[runSeq]->frames, 0);
        }
        break;
    }
}
