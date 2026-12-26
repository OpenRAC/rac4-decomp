#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 moby_dynamic_slot_count = 0;
s32 D_0021E944 = 0;
s32 D_0021E954 = 0;
s32 moby_static_instance_count = 0;
s32 moby_static_spawned_count = 0;
s32 moby_dynamic_region_size = 0;
s32 moby_array = 0;

extern s32 is_multiplayer;
extern s32 D_00244218[];
extern s32 D_002442D8[];
extern void func_L00_005BCAE0(void *, s32, s32);
extern s32 func_L00_005D2B10(s32, s32);

/* Sets up the moby array for a level: records the static and spare counts (500 spares when
   `is_multiplayer` is 1), clears the slots and builds the groups of free ones. */
void moby_pool_init(s32 *header, s32 arg1, s32 *pool_address) {
    s32 *p;
    s32 static_count;
    s32 t;

    static_count = header[0];
    p = header + 2;
    moby_dynamic_slot_count = header[1];
    if (is_multiplayer == 1) {
        moby_dynamic_slot_count = 0x1F4;
    }
    moby_static_spawned_count = 0;
    moby_static_instance_count = static_count;
    t = *pool_address;
    moby_dynamic_region_size = (moby_dynamic_slot_count + D_0021E954) << 8;
    moby_array = t;
    func_L00_005BCAE0((void *)t, 0, (static_count + D_0021E944 + moby_dynamic_slot_count + D_0021E954) << 8);
    moby_static_spawned_count = func_L00_005D2B10((s32)p, static_count);
    func_L00_005BCAE0(D_00244218, 0, 0xC0);
    func_L00_005BCAE0(D_002442D8, 0, 0xC0);
}
