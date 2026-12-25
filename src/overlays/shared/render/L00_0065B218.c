#include "common.h"
#include "names/resident_data.h"

extern void func_L00_005B0ED8(s32, s32, s32, s32);
extern void func_L00_006796D0(s32, s32, s32);
extern s32 D_004CAC20[];
extern s32 game_state;
extern s32 D_001DFCF4[];
extern s32 D_001D3F44[];

/* While the game state is 3 and D_004CAC20 is set, uploads that image buffer back to GS memory
   and calls func_L00_005B0ED8. */
void func_L00_0065B218(void) {
    if (D_004CAC20[0] != 0 && game_state == 3) {
        func_L00_006796D0(D_004CAC20[0], D_001DFCF4[0], D_001D3F44[0] << 11);
        func_L00_005B0ED8(0, 0, 0, 0x60);
    }
}
