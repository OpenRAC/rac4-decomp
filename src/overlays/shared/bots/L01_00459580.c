/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct BotMoby BotMoby;
typedef struct BotVars BotVars;
struct BotVars {
    char _p0[0x410];
    s32 f410;
};
struct BotMoby {
    char _p0[0xAC];
    BotVars *fAC;
};

s32 func_L01_00459978(void *);
s32 func_L01_0045BF60(void *);
s32 func_L01_0045C0A0();

/* Respawns a bot that is dead and due, when its field at +0x410 is set. */
void func_L01_00459580(BotMoby *moby) {
    if ((moby->fAC->f410 != 0) && (func_L01_0045C0A0() != 0)) {
        func_L01_00459978(moby);
        func_L01_0045BF60(moby);
    }
}
