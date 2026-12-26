/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x410];
    s32 f410;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
};

s32 func_00494F80(void *);
s32 func_00495A60();

/* Respawns the bot when the word at pvars +0x410 is set and it is out of play. */
void combat_bot_check_respawn(Type1 *moby) {
    if ((moby->pvars->f410 != 0) && (func_00495A60() != 0)) {
        func_00494F80(moby);
    }
}
