#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { unsigned int x[8]; } __attribute__((packed)) Block;
typedef struct { char pad[0x15]; char flag; char pad2[2]; Block data; } Target;
typedef struct { char pad[0x50]; Target *target; } Root;
extern Root *mp_session;
/* Clears a flag and copies a 32-byte record. */
void mp_ladder_get_entry_count_reply(Block *p) {
    Target *t = mp_session->target;
    t->flag = 0;
    t->data = *p;
}
