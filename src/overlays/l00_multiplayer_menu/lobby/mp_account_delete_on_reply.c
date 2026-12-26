#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { int words[7]; } Data;
typedef struct { char pad[0x2A]; unsigned char flag; char pad2[0xE9]; Data data; } Target;
typedef struct { char pad[0x1D]; unsigned char flag; char pad2[0x16]; Target *target; } Global;
extern Global *mp_session;
/* Copies the supplied data when the global state permits it. */
void mp_account_delete_on_reply(Data *arg) {
    Global *g = mp_session;
    Target *t = g->target;
    if (!g->flag) {
        t->data = *arg;
        t->flag = 0;
    }
}
