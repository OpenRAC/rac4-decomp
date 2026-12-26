#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

struct Context;
extern struct Context *mp_menu_manager;

/* Switches screens when the player has no clan (state 7) or does not lead it (state 5), unless a
   message box is open. Returns whether either applies. */
s32 mp_clan_leader_screen_check(void)
{
    u8 *profile = *(u8 **)((u8 *)mp_session_pal + 0x3C);
    s32 kind = *(s32 *)profile;
    struct Context *context = mp_menu_manager;

    if (kind == -1) {
        u8 *node = *(u8 **)((u8 *)context + 0x108);
        u8 *selected = NULL;
        if (node != NULL) {
            if (node[0xA8] != 1) {
                node = NULL;
            }
            selected = node;
        }
        if (selected == NULL) {
            *(s32 *)((u8 *)context + 0x11C) = 7;
        }
        return 1;
    }

    if (profile[0x30] == 0) {
        u8 *node = *(u8 **)((u8 *)context + 0x108);
        u8 *selected = NULL;
        if (node != NULL) {
            if (node[0xA8] != 1) {
                node = NULL;
            }
            selected = node;
        }
        if (selected == NULL) {
            *(s32 *)((u8 *)context + 0x11C) = 5;
        }
        return 1;
    }
    return 0;
}
