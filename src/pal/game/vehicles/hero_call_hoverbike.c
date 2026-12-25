/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Player Player;
typedef struct Vehicle Vehicle;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    struct { u8 pad00[0x10]; s32 f10; } *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[4];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    s16 cls;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
};

typedef struct {
    u8 pad00[0x90];
    void (*f90)(Moby *);
} Info;

struct Vehicle {
    u8 pad000[0x20];
    vu0_q f20;
    u8 pad030[0x2B0 - 0x30];
    Moby *f2B0;
    u8 pad2B4[4];
    Player *f2B8;
    Player *f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    u32 f2D8;
    u8 pad2DC[0x304 - 0x2DC];
    s32 f304;
    u8 pad308[0x324 - 0x308];
    Info *f324;
};

struct Player {
    u8 pad00[0xA0];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x2EF4 - 0xC0];
    Vehicle *f2EF4;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    Moby *f2F4C;
    s32 f2F50;
    u8 pad2F54[0x31F0 - 0x2F54];
};

typedef struct {
    void (*f0)(Moby *);
} Handler;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 D_001723F8[];
extern Player local_heroes[];

extern s32 func_0053E000(void);
extern Vehicle *func_0053E008(s32);
extern void func_00540998(Vehicle *);
extern void func_0053E580(Vehicle *, Player *);
extern void func_0054C578(vu0_q *, vu0_q *, s32);
extern Handler *func_0046DD08(s32, s32, s32);

/* The first player that is not p. */
static inline Player *other_player(Player *p) {
    Player *other = local_heroes;
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++, other = &local_heroes[i]) {
        if (other != p) {
            break;
        }
    }
    return other;
}

/* How long a player's use of a vehicle counts as recent, in frames: 45 seconds for the own one, 30 for the other's. */
s32 D_00220E70 = 2250;
s32 hoverbike_recall_retry_delay = 1500;

/* Hands p an unused vehicle of class 0x2054, placed at p, when its own last one or the other player's
 * use of one is recent. Takes a vehicle that is marked free, or else the farthest from the other player. */
s32 func_00540AB0__pal(Player *p) {
    if (is_online_game != 0) {
        return 0;
    }
    if (D_0021EE58 == 1 && p->f2F4C != NULL && p->f2F4C->cls == 0x2054) {
        Player *other = other_player(p);
        s32 recent;

        recent = game_frame_count < p->f2F50 + D_00220E70 ||
            (other->f2EF4 != NULL && other->f2EF4->f2B0->cls == 0x2054) ||
            (other->f2F4C != NULL && other->f2F4C->cls == 0x2054 && game_frame_count < other->f2F50 + hoverbike_recall_retry_delay);
        if (recent) {
            f32 best = 0.0f;
            Vehicle *found = NULL;
            Vehicle *v;
            s32 i;

            for (i = 0, v = func_0053E008(0); i < func_0053E000(); i++, v = func_0053E008(i)) {
                if (v != NULL && v->f2B0 != NULL && v->f2B0->cls == 0x2054 && v->f2B8 == NULL && v->f2BC == NULL) {
                    f32 dist;

                    if (v->f2B0->f67 == 7 || v->f2B0->f67 == 8 || (v->f2B0->f34 & 1)) {
                        found = v;
                        break;
                    }
                    dist = vu0_stored_x(vu0_reduce_xyz(vu0_square(vu0_sub_xyz(v->f2B0->pos, other->fA0)), vu0_ones()));
                    if (v->f2B0->f31 == 0) {
                        dist += 25.0f;
                    }
                    if (dist > best) {
                        best = dist;
                        found = v;
                    }
                }
            }
            if (found != NULL) {
                Info *info = found->f324;

                found->f2B0->pos = p->fA0;
                found->f2B0->fF0 = p->fB0;
                found->f2B0->f98 = found->f2B0->f24->f10;
                found->f2B0->f34 &= 0xFFBE;
                found->f2B0->f67 = 0;
                found->f304 = 0;
                found->f2B0->f2C = 0xFF;
                func_0054C578(&found->f20, &found->f2B0->pos, D_001723F8[0]);
                found->f2D8 |= 8;
                func_00540998(found);
                if (info->f90 != NULL) {
                    info->f90(found->f2B0);
                }
                func_0053E580(found, p);
                func_0046DD08(found->f2B0->cls, 0, 4)->f0(found->f2B0);
                return 1;
            }
        }
    }
    return 0;
}
