#include "common.h"
#include "names/resident_data.h"

extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_005C9F50(s32);
extern void func_L00_00764E68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L01_00585BB0(u8 *object);
extern s32 func_L01_00585D40(void *arg0);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_00580010(s32 arg0, s32 arg1, s32 arg2);
extern void func_L06_004C8248(void *arg0);
extern s32 game_state;
extern s32 game_difficulty;
extern s32 D_0021E694;
extern s32 D_0021E698;

/* Updates the score objective's timers, shows the score and goal (also for the second player in
   split screen) and the double-points time, and advances to state 2 when told to. */
void func_L06_004C80D0(u8 *moby) {
    u8 *vars;
    u8 *goals;
    s32 var_v0;

    if (game_state != 2 && func_L01_00585D40(moby) == 0) {
        if (moby[0x20] == 0) {
            func_L06_004C8248(moby);
        }
        vars = *(u8 **)(moby + 0xAC);
        func_L00_005BC9B8(vars + 0x90);
        if (*(s16 *)(vars + 0x8C) != -1) {
            func_L00_005BC9B8(vars + 0x8E);
        }
        if (moby[0x20] == 1) {
            if (func_L01_00585BB0(moby) != 0) {
                func_L01_00591BD8(moby, 2, -1);
            }
        }
        goals = vars + 0x74;
        func_L00_00764E68(0, func_L00_005C9F50(0x255C), *(s32 *)(vars + 0x88), *(s32 *)(goals + (game_difficulty << 2)));
        if (*(s16 *)(vars + 0x90) != 0) {
            func_00580010(0, func_L00_005C9F50(0x255E), *(s16 *)(vars + 0x90));
            var_v0 = D_0021E694;
        } else {
            var_v0 = D_0021E694;
        }
        if (var_v0 == 0 && D_0021E698 == 1) {
            func_L00_00764E68(1, func_L00_005C9F50(0x255C), *(s32 *)(vars + 0x88), *(s32 *)(goals + (game_difficulty << 2)));
            if (*(s16 *)(vars + 0x90) != 0) {
                func_00580010(1, func_L00_005C9F50(0x255E), *(s16 *)(vars + 0x90));
            }
        }
    }
}
