#include "common.h"
#include "names/levels.h"

typedef struct BotVars { u8 pad[0x604]; s32 f604; } BotVars;
typedef struct BotMoby { u8 pad[0xAC]; BotVars *vars; } BotMoby;

extern s32 bot_can_use_default_mode(u8 *object);
extern void func_00591C70(BotMoby *object, s32 arg1);

/* Sets the bot's mode to 0 and clears +0x604 when `bot_can_use_default_mode` allows it, otherwise sets
   mode 4. */
void bot_reset_mode(BotMoby *moby) {
    BotVars *vars;

    vars = moby->vars;
    if (bot_can_use_default_mode((u8 *)moby) != 0) {
        vars->f604 = 0;
        func_00591C70(moby, 0);
    } else {
        func_00591C70(moby, 4);
    }
}
