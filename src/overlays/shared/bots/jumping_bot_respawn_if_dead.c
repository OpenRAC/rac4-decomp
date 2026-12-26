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

s32 jumping_bot_respawn(void *);
s32 jumping_bot_start_spawn_effect(void *);
s32 jumping_bot_is_out(void *);


/* Resets the bot when the word at vars+0x410 is set and it is in mode 8, state 27 without the
   flag at vars+0x458. */
void jumping_bot_respawn_if_dead(Type1 *moby) {
    if ((moby->pvars->f410 != 0) && (jumping_bot_is_out(moby) != 0)) {
        jumping_bot_respawn(moby);
        jumping_bot_start_spawn_effect(moby);
    }
}
