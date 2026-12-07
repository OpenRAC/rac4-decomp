#include "common.h"

typedef struct {
    u8 **entries[8];
} Slots;

typedef struct Manager {
    void *unknown0;
    Slots *table;
} Manager;

extern Manager D_00222138[];
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern void *func_005010E0(void);
extern s32 func_004FF8E0(u8 **a0);
extern s32 func_00503EE0(void *context, u32 id, f32 time);

// When *slot is set, switches to player, calls func_00503EE0 on its table entry with time, restores the player.
void func_005027A0(s32 *slot, s32 player, f32 time)
{
    s32 previous;
    Manager *manager;
    u32 index;
    u8 **entry;

    if (*slot == 0)
        return;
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
    func_00503EE0((void *)func_004FF8E0(entry), *slot, time);
    func_00505AD8(previous);
}
