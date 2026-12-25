/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BFAD0 (src/levels/39_multiplayer_menu/L39_004BF3A0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

typedef struct S_004BFAD0 {
    u8 pad0[0x54];
    s32 f54;
} S_004BFAD0;
extern S_004BFAD0 D_00498EC0;
extern s32 func_L00_00507D60(void);

/* Sets the negotiating method's timeout from a base value plus 16 the first time it runs. */
void func_L00_004FB8D0(void) {
    s32 base = func_L00_00507D60();
    if (D_00498EC0.f54 == 0) {
        D_00498EC0.f54 = base + 0x10;
    }
}
