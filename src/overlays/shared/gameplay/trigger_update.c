#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void trigger_init(u8 *object);
extern s32 trigger_conditions_met(u8 *object);
extern void trigger_set_links(u8 *object, s32 flag);
extern void camera_scene_start(s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Updates a trigger object: in state 1 it counts frames until its test passes, then applies its
   switch to the linked objects and moves to state 2. */
void trigger_update(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) {
        trigger_init(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        (*(u16 *)(moby + 0x6A))++;
        if (trigger_conditions_met(moby) != 0) {
            if (*(u16 *)(moby + 0x6A) >= 5 && *(s32 *)(vars + 0x34) != -1) {
                camera_scene_start(*(s32 *)(vars + 0x34));
            }
            trigger_set_links(moby, vars[0x39] != 0);
            moby_set_state_level(moby, 2, -1);
        }
        break;
    case 2:
        func_L00_005DD4A0(moby);
        break;
    }
}
