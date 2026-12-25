#include "common.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;
extern s32 func_00540020(s32);
extern void func_005C1C60(s32, s32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 func_L41_0040E4E8(s32, s32);
extern Type1 D_00375B50[][4];
extern s32 D_00381550[];
s32 D_002212B0[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
/* Sets the icon on each of the player's four command menu buttons for which the slot check
   returns 0. */
void func_L41_0040EA88(s32 player) {
    s32 i;
    s32 *root_id;
    s32 previous_context;
    previous_context = func_L00_0069DC90();
    func_L00_0069DC48(player);
    root_id = &D_00381550[func_00540020(player)];
    for (i = 0; i < 4; i++) {
        if (func_L41_0040E4E8(player, i) == 0) {
            func_005C1C60(*root_id + D_002212B0[i], D_00375B50[player][i].fC);
        }
    }
    func_L00_0069DC48(previous_context);
}
