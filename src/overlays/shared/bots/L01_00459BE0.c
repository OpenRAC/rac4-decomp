#include "common.h"

typedef struct BotVars { u8 pad[0x604]; s32 f604; } BotVars;
typedef struct BotMoby { u8 pad[0xAC]; BotVars *fAC; } BotMoby;

extern s32 func_L01_0045B3A0(u8 *object);
extern void func_00591C70(BotMoby *object, s32 arg1);

/* Sets the bot's mode to 0 and clears +0x604 when func_L01_0045B3A0 allows it, otherwise sets
   mode 4. */
void func_L01_00459BE0(BotMoby *moby) {
    BotVars *vars;

    vars = moby->fAC;
    if (func_L01_0045B3A0((u8 *)moby) != 0) {
        vars->f604 = 0;
        func_00591C70(moby, 0);
    } else {
        func_00591C70(moby, 4);
    }
}
