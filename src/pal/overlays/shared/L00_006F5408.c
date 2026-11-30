#include "overlay_table_00358FA0.h"

s32 D_00220774 = 0;
extern s32 D_L00_0035D0A8[7];
extern void func_00453E20(void *, s32, s32);

/* Reset the actor table and the seven companion slots. */
void func_L00_006F5408(void) {
    ActorEntry *entry;
    s32 i;

    D_00220774 = 0;
    func_00453E20(D_00358FA0, 0, sizeof(D_00358FA0));
    entry = D_00358FA0;
    do {
        entry->id = -1;
        entry->f250 = 0;
        entry->f260 = 0;
        entry->f2B0 = 0;
        entry->f2B4 = 0;
        entry->f2B8 = 0;
        entry->f2BC = 0;
        entry->f328 = 0;
        entry->f32C = 0;
        entry->f2D8 = 0;
        entry->f2E8 = 40.0f;
        entry->f2EC = 40.0f;
        entry->f2F0 = 0;
        entry->f2DC = -1;
        entry->f2E4 = -1;
        entry->f2F8 = 0;
        entry->f300 = 0;
        entry->f304 = 0;
        entry->f2E6 = 0;
        entry->f310 = 0;
        entry->f314 = 0;
        entry++;
    } while ((s32)entry < (s32)(D_00358FA0 + ACTOR_TABLE_CAPACITY));

    for (i = 6; i >= 0; i--) {
        D_L00_0035D0A8[i] = 0;
    }
}
