#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_clan_challenge_message_handlers[7];
extern s32 mp_clan_challenge_message_types_l00[7];
u8 mp_lobby_message_types_registered = 0;
extern s32 mp_message_type_register(s32, s32, s32);
extern void mp_message_type_allow_mode(s32, s32);

/* Register seven menu entries and enable both slots of each entry. */
void mp_clan_challenge_register_messages(void)
{
    s32 i;
    s32 slot;

    for (i = 0; i < 7; i++) {
        s32 value = mp_message_type_register(mp_clan_challenge_message_handlers[i], 0, 0);
        s32 *row = &mp_clan_challenge_message_types_l00[i];

        *row = value;
        for (slot = 0; slot < 2; slot++) {
            mp_message_type_allow_mode(mp_clan_challenge_message_types_l00[i], slot);
        }
    }
    mp_lobby_message_types_registered = 1;
}
