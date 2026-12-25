#include "common.h"
#include "names/game.h"

extern u8 D_30B7F8[];
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 func_004978C0(s32);
extern s32 alpha_mod_uninstall(s32, s32, s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void func_004C2610(void);
extern void func_0049C328(s32, s32, s32);
extern s32 func_0049C390(s32, s32);
extern void func_004C33D0(void);
extern void func_004C34D8(void);
extern void func_00497980(s32);

/* Installs the alpha mod under the cursor on the selected weapon; on success it refreshes the
   mod widgets, plays sound 0x14 and requests redraws. */
void func_004C40C8(void) {
    s32 context = gui_context_current();
    u8 *menu = D_30B7F8 + context * 0x74;
    void *hero = local_hero_get(context);
    s32 weapon = func_004978C0(*(s32 *)(menu + 0xC));
    s32 cursor = *(s32 *)(menu + 0x18);
    s32 mod = cursor + 1;
    if (alpha_mod_uninstall(*(s32 *)((u8 *)hero + 0x26E4), weapon, mod, 1) != 0) {
        func_004C2610();
        if (menu[0x62] == 0) {
            if ((s8)menu[0x58] <= 0) {
                menu[0x62] = 1;
                func_0049C328(context, 3, 1);
                func_0049C390(context, 2);
            } else if (alpha_mod_installed_count(*(s32 *)((u8 *)hero + 0x26E4), weapon, mod) <= 0) {
                cursor = (s8)menu[0x58] - 1;
            }
        }
        func_004C33D0();
        *(s32 *)(menu + 0x18) = cursor;
        func_004C34D8();
        func_00497980(0x14);
        *(s32 *)(menu + 8) |= 0x32;
    }
}
