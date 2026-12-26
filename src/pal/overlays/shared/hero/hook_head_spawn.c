#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct HookHeadLink {
    void *gadget;
    f32 step_length;
} HookHeadLink;

typedef struct HookHeadMoby {
    char pad0[0x10];
    char f10[0x10];
    u8 state;
    char pad21[0xF];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    char pad36[0x1E];
    u8 f54;
    char pad55[0x57];
    HookHeadLink *pvars;
    char padB0[0x10];
    u128 fC0;
    u128 fD0;
    u128 fE0;
} HookHeadMoby;

extern HookHeadMoby *moby_spawn_pal(s32, s32);
extern void moby_joint_world_position_pal(void *, s32, void *);
extern void moby_set_rgb_pal(HookHeadMoby *, s32, s32, s32);
extern void moby_update_bounds(HookHeadMoby *);
extern void moby_set_anim(HookHeadMoby *, s32, s32, f32);

/* Spawns the hook head (moby class 0x18E1) for the gadget at its first joint with its axes,
   storing the gadget and the distance it travels per frame. Returns null when no moby is free. */
HookHeadMoby *hook_head_spawn(HookHeadMoby *gadget, f32 step_length) {
    HookHeadMoby *head;
    HookHeadLink *vars;

    head = moby_spawn_pal(0x18E1, 0x80);
    if (head != NULL) {
        vars = head->pvars;
        vars->step_length = step_length;
        vars->gadget = gadget;
        head->f30 = 0xFF;
        head->f32 = 0xFF;
        head->f31 = 1;
        moby_set_rgb_pal(head, 0x80, 0x80, 0x80);
        moby_joint_world_position_pal(gadget, 0, head->f10);
        head->fC0 = gadget->fC0;
        head->fD0 = gadget->fD0;
        head->fE0 = gadget->fE0;
        if (head->f54 != 0) {
            moby_set_anim(head, 0, 0x8, 0.0f);
        }
        moby_update_bounds(head);
        head->state = 0;
        head->f34 |= 5;
    }
    return head;
}
