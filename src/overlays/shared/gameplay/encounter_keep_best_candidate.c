/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Info {
    u8 pad0[0x1D0];
    vu0_q position;
} Info;

typedef struct Score {
    f32 score;
    struct Moby *moby;
    s32 f8;
    Info *fC;
} Score;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xBC - 0x20];
    s16 class_id;
} Moby;

typedef struct Hit {
    u8 pad0[0xC];
    s32 fC;
    s16 f10;
    u8 f12;
    u8 f13;
} Hit;

typedef struct Home {
    vu0_q position;
    void *f10;
} Home;

typedef Hit *(*HitOf)(Moby *);

extern s32 game_frame_count;
extern s32 text_id_remap(s16);
extern HitOf *class_vtable_get(s32, s32, s32);
extern Home *moby_pvar_header_word0c(Moby *);

/* The larger of the two. */
static __inline__ f32 max_f(f32 a, f32 b) { return a < b ? b : a; }

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Keeps the object in the score record when its own score is higher. */
void encounter_keep_best_candidate(Moby *m, Score *s) {
    if (m != 0 && s != 0) {
        Info *info = s->fC;
        HitOf *slot = class_vtable_get(text_id_remap(m->class_id), 0xE, 0x1C);
        if (slot != 0 && *slot != 0) {
            Hit *hit = (*slot)(m);
            if (hit != 0) {
                Home *home = moby_pvar_header_word0c(m);
                if (home != 0 && hit->f12 != 0 && hit->f13 == 0 && hit->f10 <= 0) {
                    f32 score = 0.0f;
                    score += length(vu0_sub_xyz(m->position, info->position)) * 3.0f;
                    score += (game_frame_count - hit->fC) * 0.1f;
                    if (home->f10 != 0) {
                        score += max_f(10.0f - length(vu0_sub_xyz(m->position, home->position)), 0.0f) * 3.0f;
                    }
                    if (score > s->score) {
                        s->score = score;
                        s->moby = m;
                    }
                }
            }
        }
    }
}
