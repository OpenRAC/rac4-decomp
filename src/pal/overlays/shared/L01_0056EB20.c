/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x9B];
    s16 fBC;
    u8 padBE[0x42];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    Moby *f14;
    f32 f18;
} Query;

typedef struct {
    f32 f0;
    Moby *f4;
    Query *f8;
    void *fC;
    s32 f10;
} Search;

typedef struct {
    u8 pad0[0x10];
    Moby *f10;
    u8 pad14[0x38];
    f32 f4C;
} Focus;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x14];
    s32 f1C;
    u8 pad20[2];
    u8 f22;
} Link;

typedef struct {
    f32 f0;
    s32 f4;
} Health;

typedef struct {
    u8 pad0[0xA0];
    f32 fA0;
} Motion;

typedef struct {
    Moby *(*f0)(Moby *);
    u8 pad4[0xC];
    s32 (*f10)(Moby *, s32);
} Hook;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
} Weight;

extern Moby *D_002214F4;
extern Weight D_L01_003B7460[];
extern Focus *func_0047C510(Moby *);
extern Motion *func_00476ED0(Moby *);
extern Link *func_0045D890(Moby *);
extern Health *func_00476F70(Moby *);
extern s32 func_L01_00571388(void *, void *);
extern s32 func_0047C378(vu0_q, s32);
extern s32 func_0045D6C0(s32);
extern Hook *func_0046DD08(s32, s32, s32);
extern f32 func_L01_005A6520(Moby *, Moby *);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* Rates an object as the target of a search by its distance from the focus and by its health, and keeps it when it is
 * better than the best so far. */
void func_L01_0056EB20(Moby *moby, Search *search) {
    if (moby != 0 && search != 0) {
        void *seeker = search->fC;
        Query *query = search->f8;
        Moby *focus = 0;
        f32 score = 0.0f;
        Focus *aim = func_0047C510(moby);
        Motion *motion = func_00476ED0(moby);
        Link *link = func_0045D890(moby);
        Health *health = func_00476F70(moby);
        Hook *hook;

        if (seeker == 0 || query == 0 || search->fC == 0 || link == 0) {
            return;
        }
        if (link->f1C != 0) {
            s32 seen;

            if (link->f22 == 0) {
                return;
            }
            seen = func_L01_00571388(query, link->f4);
            if (func_L01_00571388(link->f4, query) != 0) {
                return;
            }
            if (seen == 0 && search->f10 == 0) {
                return;
            }
        }
        if (query->fC != -1 && func_0047C378(moby->f10, query->fC) == 0) {
            return;
        }
        if (query->f10 != -1 && func_0045D6C0(moby->fBC) != query->f10) {
            return;
        }
        hook = func_0046DD08(func_0045D6C0(moby->fBC), 14, 28);
        if (hook != 0) {
            if (hook->f0 != 0) {
                Moby *other = hook->f0(moby);

                if (other != 0 && other->f20 != 0) {
                    return;
                }
            }
            if (hook->f10 != 0 && hook->f10(moby, query->f8) == 0) {
                return;
            }
        }
        if (query->f8 == 1 || query->f8 == 2 || query->f8 == 4 || query->f8 == 3 || query->f8 == 5) {
            if (query->f4 != -1) {
                focus = &D_002214F4[query->f4];
            } else if (aim != 0 && aim->f10 != 0 && func_L01_005A6520(moby, aim->f10) > aim->f4C) {
                focus = aim->f10;
            }
            if (focus != 0) {
                f32 speed = 0.120000005f;

                if (motion != 0) {
                    speed = motion->fA0;
                }
                score += D_L01_003B7460[query->f8].f8 * (distance(&focus->f10, &moby->f10) + 0.001f - D_L01_003B7460[query->f8].f0)
                         / (speed * 50.0f);
            }
        }
        if (health != 0 && health->f0 > 0.0f && health->f4 > 0) {
            score += D_L01_003B7460[query->f8].f4 * (health->f0 / (f32)health->f4);
        }
        if (moby == query->f14) {
            query->f18 = score;
        }
        if (score <= 0.0f || score <= search->f0) {
            return;
        }
        search->f0 = score;
        search->f4 = moby;
    }
}
