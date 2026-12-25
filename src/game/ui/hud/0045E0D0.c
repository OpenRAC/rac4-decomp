#include "common.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x1A4];
    u32 flags;
} PlayerFlags;

typedef struct {
    u8 pad00[0x2F00];
    const PlayerFlags *settings;
    u8 pad2F04[0xC];
    s32 slot;
} Player;

typedef struct {
    s32 kind;
    u8 pad04[0x18];
} Slot;

typedef struct {
    s32 f0, f4, f8, fC, f10;
} State;

extern State message_state[];
extern Player *hero_list[];
extern const Slot D_003D7D88[];

/* Check for an active player whose slot has the requested state. */
s32 func_0045E0D0(void)
{
    s32 i;
    const Player *player;

    if (message_state[0].f10 == -1)
        return 0;

    for (i = 0, player = hero_list[0]; i < 10; player = hero_list[++i]) {
        if (player != NULL && D_003D7D88[player->slot].kind == 0x11 &&
            (player->settings->flags & 0x10)) {
            return 1;
        }
    }
    return 0;
}
