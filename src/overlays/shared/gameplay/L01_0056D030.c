#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005BC980(void *p);
extern s32 func_L01_0056CCC8();
extern s32 moby_list_for_each();
extern void func_L01_0056CE60();
extern s32 squad_task_search[];

/* When the encounter's cooldown has run out and reserves remain, picks the best member on its
   list that waits for a reinforcement and requests it. */
void func_L01_0056D030(u8 *encounter) {
    u8 *reinforce;
    s32 *search;

    if (encounter != 0) {
        reinforce = encounter + 0x1D0;
        if (func_L00_005BC980(encounter + 0x1F4) != 0) {
            if (reinforce[0x12] != 0) {
                if (*(s32 *)(encounter + 0x110) > 0) {
                    search = squad_task_search;
                    search[0] = 0;
                    search[1] = 0;
                    search[3] = (s32)encounter;
                    if (moby_list_for_each(encounter + 0xD0, func_L01_0056CE60, search) != 0) {
                        if (search[1] != 0) {
                            func_L01_0056CCC8(encounter, search[1], 0);
                        }
                    }
                }
            }
        }
    }
}
