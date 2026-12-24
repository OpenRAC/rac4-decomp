#include "common.h"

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

extern State D_0023F280[];
extern Player *D_003367B8[];
extern const Slot D_003D7D88[];

/* Check for an active player whose slot has the requested state. */
s32 func_0045E0D0(void)
{
    s32 i;
    const Player *player;

    if (D_0023F280[0].f10 == -1)
        return 0;

    for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
        if (player != NULL && D_003D7D88[player->slot].kind == 0x11 &&
            (player->settings->flags & 0x10)) {
            return 1;
        }
    }
    return 0;
}
