/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x98 - 0x20];
    s32 field98;
} Moby;

typedef struct {
    u8 pad00[0xE0];
    vu0_q target;
    u8 padF0[0x2662 - 0xF0];
    u8 flag2662;
    u8 pad2663;
    u8 flag2664;
    u8 pad2665[0x2EF0 - 0x2665];
    Moby *moby;
} Player;

typedef struct {
    u8 pad00[0x2BC];
    Player *player;
} PlayerLink;

typedef struct {
    u8 pad00[0x2E0];
    PlayerLink *link;
} Context;

/* Place the target half a unit above the source. */
void ridden_vehicle_carry_hero(Moby *source, Context *ctx)
{
    Player *player = ctx->link->player;
    Moby *moby;
    u64 xy, zw;
    vu0_q offset;

    if (!player)
        return;

    xy = vu0_xy_zero();
    zw = vu0_zw_const(0x3F000000);
    offset = vu0_pack(xy, zw);
    player->target = vu0_add_xyz(source->position, offset);
    moby = player->moby;
    player->flag2662 = 1;
    player->flag2664 = 1;
    moby->field98 = 0;
}
