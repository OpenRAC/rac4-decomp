#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session;

typedef struct { u8 b[0x1A0]; } Blob1;

/* Copies a 0x1A0-byte block into the state and sets two flag bytes. */
void mp_game_get_info_reply(Blob1 *arg0) {
    u8 *p = *(u8 **)(mp_session + 0x48);
    *(Blob1 *)(p + 0x284) = *arg0;
    p[0x10] = 0;
    p[3] = 1;
}
