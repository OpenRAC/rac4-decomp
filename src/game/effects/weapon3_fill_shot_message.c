#include "vu0.h"
#include "pal/message_00420E50.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 weapon_get_omega_mod(u8 *, s32);
extern s32 object_id_none;
extern s32 moby_guber_uid(void *);

typedef struct {
    u8 pad00[0xA8];
    u8 enabled[4];
} Options;

extern Options game_settings;
extern void hero_find_moby_owner(u8 *obj, u8 **owner);

/* Resolve the owner, unpack the vector and attach an eligible target ID. */
void weapon3_fill_shot_message(u8 *obj, Message *out)
{
    if (out->type == 8) {
        u8 *info = *(u8 **)(obj + 0xAC);
        u8 *player = *(u8 **)(info + 0x40);

        if (!player) {
            hero_find_moby_owner(obj, (u8 **)(info + 0x40));
            player = *(u8 **)(*(u8 **)(obj + 0xAC) + 0x40);
            if (!player)
                return;
        }
        out->value += weapon_get_omega_mod(*(u8 **)(player + 0x26E4), 3) * 10;
        vec_unpack(out->direction, *(vu0_q *)(player + 0x5C0));
        if (game_settings.enabled[*(s32 *)(player + 0x2F10)] &&
            *(void **)(player + 0x19FC) && *(f32 *)(player + 0x1A20) >= 0.8f)
            out->id = moby_guber_uid(*(void **)(player + 0x19FC));
        else
            out->id = object_id_none;
    }
}
