#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { u8 bytes[32]; } Block;
typedef struct { u8 pad[0x29]; u8 f29; u8 pad2[6]; Block f30; } Target;
typedef struct { u8 pad[0x1d]; u8 f1d; u8 pad2[0x16]; Target *f34; } Global;
extern Global *mp_session;
/* Copy the supplied block when enabled. */
void mp_account_register_on_reply(Block *arg) {
    Global *g = mp_session;
    Target *t = g->f34;
    if (g->f1d == 0) {
        t->f30 = *arg;
        t->f29 = 0;
    }
}
