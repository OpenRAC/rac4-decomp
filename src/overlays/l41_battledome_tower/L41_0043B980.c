/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct { s32 id; u8 pad4[6]; s16 hA; s32 limit; s32 start; } PickupVars;
typedef struct { u8 pad0[0xA0]; vu0_q pos; } Player;
typedef struct { u8 pad0[0x10]; vu0_q pos; u8 state; u8 pad21[0x8B]; PickupVars *vars; } Pickup;
extern s32 func_L41_0043A5A8(s32);
extern s32 func_00546A20(s32);
extern s32 func_L41_0043A608(s32);
extern s32 func_L41_0043A348(Pickup *);
extern void func_L41_0043A370(Pickup *, s32);
extern s32 func_L41_0043A718(Player *, Pickup *);
extern void func_L41_0043A3E0(Pickup *, s32);
extern s32 func_L41_0043A428(Pickup *);
extern void func_L41_0043A450(Pickup *);
extern Player *D_00344C38[];
extern s32 D_00172378[];

static __inline__ f32 dist2(vu0_q d) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_square(d), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Once a frame, hands the pickup to a nearby player or renews it after its timer. */
s32 func_L41_0043B980(Pickup *pickup, s32 reset) {
    PickupVars *vars = pickup->vars;
    s32 obj;
    s32 i;
    Player *player;
    f32 range;

    if (reset != 0) {
        return 0;
    }
    obj = func_L41_0043A5A8(vars->id);
    if (obj == 0 || func_00546A20(obj) == 0) {
        {
            s32 next = func_L41_0043A608(vars->id);
            if (func_L41_0043A348(pickup) == 0) {
                func_L41_0043A370(pickup, next);
            }
            return 0;
        }
    }
    switch (pickup->state) {
    case 1:
    case 2:
        range = 4.0f;
        for (i = 0; i < 10; i++) {
            player = D_00344C38[i];
            if (player != 0 && dist2(vu0_sub_xyz(player->pos, pickup->pos)) < range && func_L41_0043A718(player, pickup) != 0) {
                func_L41_0043A3E0(pickup, *(s32 *)player);
                return 0;
            }
        }
        break;
    case 3:
        if (vars->hA != 0 && vars->limit > 0 && vars->limit < D_00172378[0] - vars->start) {
            if (func_L41_0043A428(pickup) == 0) {
                func_L41_0043A450(pickup);
            }
        }
        break;
    }
    return 0;
}
