#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct MenuState {
    u8 opaque00[0x11E];
    u8 f11E;
} MenuState;
typedef struct MenuContext {
    u8 opaque00[0x64];
    MenuState *state;
} MenuContext;

extern s32 mp_session_disconnect(MenuState *);
extern s32 net_lobby_stop(void);
extern s32 net_shutdown(void);

s32 mp_lobby_stop(MenuContext *context);

/* Stops the network lobby: clears a profile byte, shuts down the lobby's connection if flagged,
   then shuts down networking. Returns 1. */
s32 mp_lobby_stop(MenuContext *context) {
    MenuState *state;

    ((u8 *)&online_session_state_pal)[0x2D4] = 0;
    state = context->state;
    if (state->f11E != 0) {
        mp_session_disconnect(state);
    }
    net_lobby_stop();
    net_shutdown();
    return 1;
}
