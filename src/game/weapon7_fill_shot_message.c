#include "vu0.h"
#include "pal/message_00420E50.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 weapon_get_omega_mod(u8 *, s32);
extern s32 moby_guber_uid(void *);
extern s32 object_id_none;

typedef struct {
    vu0_q position, f10, direction, f30;
    u8 *player;
    void *target;
} Info;

/* Fill the type-8 message with the direction, target and adjusted position. */
void weapon7_fill_shot_message(u8 *obj, Message *out)
{
    if (out->type == 8) {
        Info *info = *(Info **)(obj + 0xAC);

        u8 *player = info->player;
        vec_unpack(out->direction, info->direction);
        out->value += weapon_get_omega_mod(*(u8 **)(player + 0x26E4), 7) * 10;
        if (info->target) {
            out->id = moby_guber_uid(info->target);
        } else {
            if (info->player && *(s16 *)(info->player + 0x2F8))
                out->flags |= 0x80;
            out->id = object_id_none;
        }
        vec_unpack(out->position, info->position);
        out->position[2] -= 0.2f;
    }
}
