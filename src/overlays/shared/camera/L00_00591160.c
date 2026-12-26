/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q normal;
} Surface;

typedef struct {
    u8 pad0[0xF0];
    Surface *surface;
    u8 padF4[8];
    s32 state;
} Hold;

typedef struct {
    u8 pad0[0x90];
    vu0_q axis;
    u8 padA0[0xB0];
    Hold hold;
    u8 pad250[0x60];
    s16 holding;
    u8 pad2B2;
    u8 flag2B3;
    u8 pad2B4[0x2C8 - 0x2B4];
    f32 ground_height;
    f32 height_above_ground;
    f32 unk2D0;
    u8 pad2D4[4];
    f32 unk2D8;
    f32 unk2DC;
    u8 pad2E0[0x470 - 0x2E0];
} Player;

typedef struct {
    vu0_q up;
    u8 pad10[0x7E - 0x10];
    s16 mode;
    u8 pad80[0x94 - 0x80];
    s32 index;
} Object;

extern Player mp_players[];
extern f32 fast_asin(f32);

/* The x lane of a sum, kept on the stack as well. */
static __inline__ f32 keep_x(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    s32 acc;

    return keep_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc));
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Lets go of the hold and sets the values that bring the player back. */
static __inline__ void release(Object *object, Player *player) {
    object->mode = 2;
    mp_players[object->index].unk2DC = 0.25f;
    mp_players[object->index].height_above_ground = 0.25f;
    mp_players[object->index].unk2D8 = 0.018f;
    mp_players[object->index].ground_height = 0.018f;
    player->unk2D0 = 0.5f;
}

/* Ends the player's hold on the object when it is no longer possible, and checks the angle
   between its up direction and the surface's normal in the plane across the player's axis. */
void func_L00_00591160(Object *object) {
    Player *player = &mp_players[object->index];
    Hold *hold = &player->hold;

    if (hold->state == 0x51 || hold->state == 4) {
        return;
    }
    if (player->holding == 0) {
        player->flag2B3 = 0;
        release(object, player);
    } else {
        vu0_q across;
        vu0_q wanted;
        f32 size;
        f32 along;
        f32 product;

        along = dot(player->axis, object->up);
        across = vu0_sub_xyz(object->up, vu0_scale_xyz(player->axis, vu0_float_x(along)));
        along = dot(player->axis, hold->surface->normal);
        wanted = vu0_sub_xyz(hold->surface->normal, vu0_scale_xyz(player->axis, vu0_float_x(along)));
        size = length(wanted);
        product = size;
        if (product != 0.0f) {
            product = size * length(across);
        }
        if (product != 0.0f) {
            if (1.3962634f <= 1.5707964f - fast_asin(dot(wanted, across) / product)) {
                player->holding = 0;
                object->mode = 4;
                return;
            }
        }
        player->flag2B3 = 0;
        release(object, player);
    }
}
