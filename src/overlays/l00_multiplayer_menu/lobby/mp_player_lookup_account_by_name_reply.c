#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct __attribute__((packed)) { unsigned char bytes[32]; } Block;
typedef struct { char pad[0x1c0]; char flag; char pad2[3]; Block block; } Target;
typedef struct { char pad[0x5c]; Target *target; } Context;
extern Context *mp_session;
/* Clear the flag and copy the block. */
void mp_player_lookup_account_by_name_reply(Block *source) {
    Target *target = mp_session->target;
    target->flag = 0;
    target->block = *source;
}
