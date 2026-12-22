/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
} Moby;

typedef struct {
    u8 pad00[0x25D4];
    s32 mode;
} Player;

typedef struct {
    u8 pad00[0x14];
    f32 height;
} ObjectInfo;

extern ObjectInfo *func_00476690(Moby *);
extern void func_005241C0(f32, Player *, vu0_q *, const vu0_q *);

vu0_q func_L01_00410AB0(Moby *object, Player *player)
{
    vu0_q position;
    ObjectInfo *info;
    f32 offset;

    if (!object || object->state == 0xFE || object->state == 0xFD)
        return 0;

    position = object->position;
    info = func_00476690(object);
    if (info) {
        if (player) {
            offset = 0.5f;
            if (player->mode == 12)
                offset = -0.1f;
            offset = -(info->height + offset);
            do {
                func_005241C0(offset, player, &position, &object->position);
            } while (0);
        } else {
            position = vu0_add_z(position, vu0_from_float(info->height));
        }
    }
    return position;
}
