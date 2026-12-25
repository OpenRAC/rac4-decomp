#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void func_00438CD0(u8 *arg0);
extern void func_00438F58(s32 arg0, void *arg1);
extern void func_0045CA60(s32 arg0, s32 arg1, s32 arg2);
extern void func_0045CC28(void);
extern void pad_update(s32);
extern void *local_hero_get(s32 arg0);
extern u8 D_00172435[];
extern s32 *hero_count_ptr;
extern s32 D_0021DDAC;
extern s32 D_0021DE80;

/* Message box callback: when accepted, resets every player's profile data, drops to a single
   player and requests level 0 (probably quitting to the title screen). */
void func_004B7A68(s32 accepted)
{
    s32 i;
    u8 *hero;

    if (accepted == 0)
        return;
    if (D_00172435[0] != 0) {
        D_0021DE80 = 1;
    } else {
        D_0021DE80 = 0;
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        hero = local_hero_get(i);
        if (hero != NULL) {
            if (*(u8 **)(hero + 0x2F00) != NULL) {
                func_00438F58(0, *(u8 **)(hero + 0x2F00));
                (*(u8 **)(hero + 0x2F00))[0x188] = 0;
                (*(u8 **)(hero + 0x2F00))[0x189] = 0;
                pad_update(*(s32 *)(hero + 0x2F00));
            }
            func_00438CD0(*(u8 **)(hero + 0x2F00));
        }
    }
    D_0021DDAC = *hero_count_ptr;
    *hero_count_ptr = 1;
    func_0045CC28();
    func_0045CA60(0, 1, -1);
}
