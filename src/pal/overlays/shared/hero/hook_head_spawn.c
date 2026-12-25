#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct HookHeadLink {
    void *gadget;
    f32 step_length;
} HookHeadLink;

typedef struct Obj {
    char pad0[0x10];
    char f10[0x10];
    u8 f20;
    char pad21[0xF];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    char pad36[0x1E];
    u8 f54;
    char pad55[0x57];
    HookHeadLink *fAC;
    char padB0[0x10];
    u128 fC0;
    u128 fD0;
    u128 fE0;
} Obj;

extern Obj *func_0046C1F0(s32, s32);
extern void func_0046D258(void *, s32, void *);
extern void func_00470990(Obj *, s32, s32, s32);
extern void moby_update_bounds(Obj *);
extern void func_00474148(Obj *, s32, s32, f32);

/* Spawns the hook head (moby class 0x18E1) for the gadget at its first joint with its axes,
   storing the gadget and the distance it travels per frame. Returns null when no moby is free. */
Obj *hook_head_spawn(Obj *gadget, f32 step_length) {
    Obj *head;
    HookHeadLink *vars;

    head = func_0046C1F0(0x18E1, 0x80);
    if (head != NULL) {
        vars = head->fAC;
        vars->step_length = step_length;
        vars->gadget = gadget;
        head->f30 = 0xFF;
        head->f32 = 0xFF;
        head->f31 = 1;
        func_00470990(head, 0x80, 0x80, 0x80);
        func_0046D258(gadget, 0, head->f10);
        head->fC0 = gadget->fC0;
        head->fD0 = gadget->fD0;
        head->fE0 = gadget->fE0;
        if (head->f54 != 0) {
            func_00474148(head, 0, 0x8, 0.0f);
        }
        moby_update_bounds(head);
        head->f20 = 0;
        head->f34 |= 5;
    }
    return head;
}
