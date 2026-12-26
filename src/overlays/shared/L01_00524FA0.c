#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2B3];
    u8 f2B3;
    u8 pad2B4[0x14];
    f32 f2C8;
    u8 pad2CC[0xC];
    f32 f2D8;
    u8 pad2DC[0x18C];
    s32 f468;
    u8 pad46C[4];
} Camera;

extern Camera cameras[];
extern s32 game_state;
extern s32 D_0021E814;

/* States 4 and 0x51 finish the entry. Other states reset both timers. */
void func_L01_00524FA0(u8 *obj)
{
    Camera *entry = &cameras[*(s32 *)(obj + 0x94)];
    u8 *sub = (u8 *)entry + 0x150;
    s32 index;
    s32 state;

    if (*(s32 *)(sub + 0xFC) == *(s16 *)(obj + 0x86) && game_state == 0) {
        if (D_0021E814 == 0 || D_0021E814 == -2)
            return;
    }
    state = *(s32 *)(sub + 0xFC);
    if (state != 4 && state != 0x51) {
        entry->f2B3 = 0;
        *(s16 *)(obj + 0x7E) = 2;
        index = *(s32 *)(obj + 0x94);
        (cameras + index)->f2D8 = 0.045f;
        cameras[*(s32 *)(obj + 0x94)].f2C8 = 0.045f;
    } else {
        entry->f468 = 2;
        *(s16 *)(obj + 0x7E) = 1;
    }
}
