#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_0070C990(void *, void *);
extern s32 D_1725F0[];
extern s32 *match_setup;

/* collects the valid entries of a ten-slot table into the menu state */
void create_game_menu_remember_game(s32 *arg0) {
    s32 i;
    s32 v;
    s32 n;

    *(u8 *)((u8 *)arg0 + 0x2A0) = 1;
    func_0070C990((u8 *)arg0 + 0x2A4, D_1725F0);
    arg0[0x708 / 4] = 0;
    if (match_setup != 0) {
        i = 0;
        do {
            v = *(s32 *)((u8 *)match_setup + (i << 2) + 0x174);
            i++;
            if (v != -1) {
                s32 *out = arg0 + 0x70C / 4;
                n = arg0[0x708 / 4];
                *(s32 *)((u8 *)out + (n << 2)) = v;
                arg0[0x708 / 4] = n + 1;
            }
        } while (i < 10);
    }
}
