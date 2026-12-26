#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x98];
    u32 f98;
    u8 pad9C[0x22];
    u8 fBE;
} Type1;

typedef struct {
    u8 pad0[0x2E8];
    f32 f2E8;
} Type2;

extern s32 is_online_game;
extern Type2 *func_0053E038(Type1 *);

/* Checks the live interface payload and the object's two flag bits. */
s32 vehicle_moby_is_targetable_by_team(Type1 *moby, s32 side)
{
    Type2 *payload;
    s32 mode;
    u8 flags;

    if (moby->f98 == 0) {
        return 0;
    }
    payload = func_0053E038(moby);
    if (payload != NULL) {
        if (!(payload->f2E8 <= 0.0f)) {
            mode = is_online_game;
            if (mode == 1) {
                flags = moby->fBE;
                if (flags & 0x18) {
                    if (!(flags & 8) || side != mode) {
                        if (flags & 0x10) {
                            if (side == 0) {
                                return 0;
                            }
                        }
                        return 1;
                    }
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}
