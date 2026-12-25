/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
typedef struct Player Player;
typedef struct { u8 pad[0x4C]; s32 (*get)(Player *); } Methods;
struct Player {
    u8 pad[0x14];
    Methods *methods;
    u8 pad18[0x88];
    vu0_q pos;
    u8 padB0[0x25BD];
    u8 active;
};
typedef struct { u8 pad00[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; u8 pad30[0x440]; } Slot;
typedef struct { u8 pad[0x10]; vu0_q pos; } Source;
extern Player *D_L01_003660F8[];
extern Slot cameras[];

/* Marks the slot of every active player within 50 units of the source. */
void func_L01_0047B2F0(Source *source)
{
    vu0_q scratch[2], ones;
    Player *pl;
    int i;
    Slot *slots = cameras;
    ones = vu0_ones();
    pl = D_L01_003660F8[0];
    for (i = 0; i < 10; pl = D_L01_003660F8[++i]) {
        if (pl && pl->active) {
            vu0_q d = vu0_sub_xyz(pl->pos, source->pos);
            d = vu0_mul(d, d);
            if (vu0_read_x(vu0_sqrt(vu0_reduce_xyz(d, ones), scratch)) < 50.0f) {
                slots[pl->methods->get(pl)].f20 = 0.25f;
                slots[pl->methods->get(pl)].f28 = 70;
                slots[pl->methods->get(pl)].f2C = 0;
            }
        }
    }
}
