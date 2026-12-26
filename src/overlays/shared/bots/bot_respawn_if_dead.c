/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct BotMoby BotMoby;
typedef struct BotVars BotVars;
struct BotVars {
    char _p0[0x410];
    s32 f410;
};
struct BotMoby {
    char _p0[0xAC];
    BotVars *pvars;
};

s32 bot_respawn(void *);
s32 bot_start_spawn_effect(void *);
s32 bot_is_dead();

/* Respawns a bot that is dead and due, when its field at +0x410 is set. */
void bot_respawn_if_dead(BotMoby *moby) {
    if ((moby->pvars->f410 != 0) && (bot_is_dead() != 0)) {
        bot_respawn(moby);
        bot_start_spawn_effect(moby);
    }
}
