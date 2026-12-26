#include "common.h"
#include "names/levels.h"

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

extern HookHeadMoby *func_L00_005DD000(s32, s32);
extern void func_L00_005DE048(void *, s32, void *);
extern void func_L00_005E3648(HookHeadMoby *, s32, s32, s32);
extern void func_L00_005E4118(HookHeadMoby *);
extern void func_L00_005E75B0(HookHeadMoby *, s32, s32, f32);

/* Spawns the hook head (moby class 0x18E1) for the gadget at its first joint with its axes,
   storing the gadget and the distance it travels per frame. Returns null when no moby is free. */
HookHeadMoby *hook_head_spawn(HookHeadMoby *gadget, f32 step_length) {
    HookHeadMoby *head;
    HookHeadLink *vars;

    head = func_L00_005DD000(0x18E1, 0x80);
    if (head != NULL) {
        vars = head->pvars;
        vars->step_length = step_length;
        vars->gadget = gadget;
        head->f30 = 0xFF;
        head->f32 = 0xFF;
        head->f31 = 1;
        func_L00_005E3648(head, 0x80, 0x80, 0x80);
        func_L00_005DE048(gadget, 0, head->f10);
        head->fC0 = gadget->fC0;
        head->fD0 = gadget->fD0;
        head->fE0 = gadget->fE0;
        if (head->f54 != 0) {
            func_L00_005E75B0(head, 0, 0xA, 0.0f);
        }
        func_L00_005E4118(head);
        head->state = 0;
        head->f34 |= 5;
    }
    return head;
}
