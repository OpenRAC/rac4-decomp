#include "common.h"
#include "names/levels.h"

extern void func_L00_005E77D0(void *, s32, s32);
extern void item_stand_spawn_model(void *);
extern void item_stand_remove_model(void *object);

// Calls the three helpers on the object at arg0 unless it is NULL or its byte at 0x20 is 0xFE or 0xFD.
void item_stand_reset_model(void *arg0) {
    u8 temp_v1;

    if (arg0 == 0) {
        return;
    }
    temp_v1 = *((u8 *)arg0 + 0x20);
    if (temp_v1 == 0xFE) {
        return;
    }
    if (temp_v1 == 0xFD) {
        return;
    }
    func_L00_005E77D0(arg0, 1, -1);
    item_stand_remove_model(arg0);
    item_stand_spawn_model(arg0);
}
