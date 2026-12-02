/* cflags: -Wa,-G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s16 x80;
} Hud;

typedef struct {
    u8 on;
    u8 done;
} HudFlags;

extern Hud D_00237100;
extern HudFlags D_00222048;
extern void func_004F45A0(void);
extern s32 func_004F6080(void);
extern void func_004F63D0(void);
extern void func_004F60A8(s32, s32, s32, s32);

void func_004F7428(void) {
    if (D_00222048.on != 0) {
        func_004F45A0();
        if (func_004F6080() == 1) {
            func_004F63D0();
        }
        if (D_00222048.done == 0) {
            D_00222048.done = 1;
        }
    }
    func_004F60A8(D_00237100.x74, D_00237100.x80, 12, 12);
}
