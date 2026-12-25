#include "common.h"
#include "names/level_00.h"
typedef struct { unsigned int words[7]; } Payload;
typedef struct { char pad[0x2b]; unsigned char flag; char pad2[0xe8]; Payload payload; } Target;
typedef struct { char pad[0x1d]; unsigned char flag; char pad2[0x16]; Target *target; } Global;
extern Global *mp_session;
/* Copies the supplied payload when the global mode permits it. */
void func_L00_00766010(Payload *arg) {
    Global *g = mp_session;
    Target *target = g->target;
    if (!g->flag) {
        target->payload = *arg;
        target->flag = 0;
    }
}
