#include "common.h"
#include "names/levels.h"

s32 func_L01_0045C038(void);
s32 func_L01_0045C068(void *);
s32 func_L00_005E6058(void *, s32, s32);
s32 func_L01_0056CCC8(s32, void *, s32);
void func_L01_00591BD8(void *, s32, s32);
typedef struct { u8 pad[0x310]; u8 sub[0x10]; s32 f320; u8 pad2[0xEC]; s32 f410; u8 pad3[0x1EC]; s32 target_cuboid; } BotVars;
/* Chooses the bot's next state: a cuboid-holding state (0x15 or 0x16), state 0x1A, or otherwise
   state 0xF. */
void bot_choose_next_state(unsigned char *moby) {
    BotVars *vars = *(BotVars **)(moby + 0xAC);
    if (func_L01_0045C038() != 0) {
        s32 cuboid = vars->target_cuboid;
        if (vars->f320 != 0 &&
            func_L00_005E6058(vars->sub, cuboid, 0) != 0 &&
            func_L01_0056CCC8(vars->f410, moby, 0) != 0) {
            func_L01_00591BD8(moby, 0x16, 4);
        } else {
            func_L01_00591BD8(moby, 0x15, 4);
        }
        return;
    }
    if (func_L01_0045C068(moby) != 0 && moby[0x69] == 5) {
        func_L01_00591BD8(moby, 0x1A, -1);
        return;
    }
    func_L01_00591BD8(moby, 0xF, 4);
}
