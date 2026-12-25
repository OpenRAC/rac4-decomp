/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Player Player;
typedef struct {
    u8 pad00[0x4C];
    s32 (*index)(Player *);
} Methods;

struct Player {
    u8 pad00[0x14];
    Methods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x266D - 0xB0];
    u8 active;
};

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    s32 pad24;
    s32 f28;
    s32 f2C;
    u8 pad30[0x470 - 0x30];
} Slot;

extern Player *D_003660F8[];
extern Slot D_00230380[];

static __inline__ Slot *playerSlot(Player *player)
{
    return &D_00230380[player->methods->index(player)];
}

/* Set three fields of the slot of every active player within 50 units. */
void func_L01_0047C848(vu0_q *object)
{
    vu0_q scratch[2], ones;
    Player *player;
    s32 i;

    ones = vu0_ones();
    player = D_003660F8[0];
    for (i = 0; i < 10; player = D_003660F8[++i]) {
        if (player && player->active) {
            vu0_q delta = vu0_sub_xyz(player->position, object[1]);

            delta = vu0_square(delta);
            scratch[1] = vu0_sqrt_x(&scratch[0], vu0_reduce_xyz(delta, ones));
            if (vu0_read_x(scratch[1]) < 50.0f) {
                playerSlot(player)->f20 = 0.25f;
                playerSlot(player)->f28 = 58;
                playerSlot(player)->f2C = 0;
            }
        }
    }
}
