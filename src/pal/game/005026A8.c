#include "common.h"

typedef struct {
    u8 **entries[8];
} Slots;

typedef struct Manager {
    void *unknown0;
    Slots *table;
} Manager;

extern Manager D_00222138[];
extern s32 func_00501810(void);
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern void *func_005010E0(void);
extern s32 func_004FF8E0(u8 **a0);
extern s32 func_00502940(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

// Creates *slot if unset, switches to player, calls func_00502940 on its table entry, restores the player.
void func_005026A8(s32 *slot, s32 arg1, s32 player)
{
    s32 previous;
    Manager *manager;
    u32 index;
    u8 **entry;

    if (*slot == 0)
        *slot = func_00501810();
    if (player < 0)
        player = func_00505B20();
    previous = func_00505B20();
    func_00505AD8(player);
    if (D_00222138->table != 0)
        manager = D_00222138;
    else
        manager = func_005010E0();
    index = func_00505B20();
    if (manager->table != 0 && index < 8)
        entry = manager->table->entries[index];
    else
        entry = 0;
    func_00502940(func_004FF8E0(entry), 0, arg1, 0, 0, *slot);
    func_00505AD8(previous);
}
