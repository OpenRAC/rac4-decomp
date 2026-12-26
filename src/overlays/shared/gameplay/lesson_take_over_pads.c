#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u128 d[0x5C];
} PadCopy;
extern void func_005D72F8(s32, s32);
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_006068B0();
extern s32 current_level;
extern s32 game_state;
extern s32 D_0021E814;
extern s32 current_mission;
extern s32 control_layout_short[];
extern u8 *moby_array_short;
extern u8 *moby_array_end_short;
extern u8 *hero_pointers_short[];
extern PadCopy lesson_pad_copies[];

/* In levels 1 and 21 under certain game modes, finds each running lesson object (class 0x2120)
   that has a player but no saved pad, clears that pad's input, copies it into a private buffer
   and points the player at the copy. It also sets a 30-tick value on every hero. */
void lesson_take_over_pads(void) {
    u8 *moby;
    u8 *vars;
    u8 *hero;
    u8 *player;
    u8 *pad;
    s32 i;
    s32 level;

    level = current_level;
    if (level == 1 || level == 0x15) {
        if (current_mission == 8 || game_state == 2 || game_state == 1 || D_0021E814 == 2 || D_0021E814 == 1) {
            for (moby = moby_array_short; moby < moby_array_end_short; moby += 0x100) {
                if (*(s16 *)(moby + 0xBC) != 0x2120) {
                    continue;
                }
                vars = *(u8 **)(moby + 0xAC);
                if (*(s32 *)(vars + 0x48) == 0 || *(s32 *)(vars + 0x4C) != 0 || moby[0x20] >= 0xE) {
                    continue;
                }
                func_L00_006068B0(*(void **)(*(u8 **)(vars + 0x48) + 0x2F00));
                func_L00_005BCAE0(*(u8 **)(*(u8 **)(vars + 0x48) + 0x2F00) + 0x354, 0, 0x1C);
                *(u128 *)(*(u8 **)(vars + 0x48) + 0x120) = 0;
                i = 0;
                hero = hero_pointers_short[0];
                do {
                    if (hero != 0) {
                        *(s16 *)(hero + 0x3BA) = 0x1E;
                        func_005D72F8(*(s32 *)(hero + 0x2F10), 0x1E);
                    }
                    i++;
                    hero = hero_pointers_short[i];
                } while (i < 10);
                pad = *(u8 **)(*(u8 **)(vars + 0x48) + 0x2F00);
                *(u8 **)(vars + 0x4C) = pad;
                lesson_pad_copies[vars[0x3C]] = *(PadCopy *)pad;
                *(PadCopy **)(*(u8 **)(vars + 0x48) + 0x2F00) = &lesson_pad_copies[vars[0x3C]];
                player = *(u8 **)(vars + 0x48);
                vars[0x3E] = *(u8 *)&control_layout_short[*(s32 *)(player + 0x2F10)];
                if (control_layout_short[*(s32 *)(player + 0x2F10)] == 0) {
                    control_layout_short[*(s32 *)(player + 0x2F10)] = 1;
                }
            }
        }
    }
}
