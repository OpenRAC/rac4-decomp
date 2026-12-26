#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    unsigned char pad0[0x20];
    unsigned int player_count;
    unsigned char pad1[0x63C - 0x24];
    unsigned short f63C;
} OnlineSessionState;

extern OnlineSessionState online_session_state;
extern unsigned char *match_setup;

/* Update callback for the replicated session object: unless the third argument is -2, copies the
   session's bytes at +0x1A6 and +0x1A7 into the network state. */
void net_session_on_update(int unused0, int unused1, int field) {
    if (field != -2) {
        unsigned char *session = match_setup;
        online_session_state.player_count = session[0x1A6];
        online_session_state.f63C = session[0x1A7];
    }
}
