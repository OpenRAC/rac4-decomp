#include "common.h"

typedef void (*Action)(s32);
typedef s32 (*Predicate)(s32);
typedef struct State {
    s32 phase;
    s32 selected;
    s32 first;
    s32 second;
    s32 third;
} State;
extern u8 D_0030A490[];
extern u8 D_001CDAC8[];
extern u8 D_003D9538[];
extern s32 D_002217E0;
extern s32 func_00505B20(void);
extern void func_004BA958(void);
extern s32 func_00499CA0(void *descriptor, s32 owner);
extern s32 func_004A1A60(s32 *group, s32 index);
extern s32 func_005054F8(s32 handle, u32 value);
extern s32 func_00506120(u32 handle, u32 resource);
extern void func_004BA620(void);
extern s32 func_00497628(s32 *selected, s32 count, Predicate predicate);
extern s32 func_004BA600(s32 index);
extern void func_0049D170(s32 context, s32 index, s32 handle);
extern void func_0049D280(s32 context, s32 count);
extern void func_0049C400(s32 context, s32 index, s32 group, s32 handle, s32 mode);
extern void func_0049C290(s32 context, s32 count);
extern void func_004BA6D8(void);

void func_004B9BE8(void)
{
    s32 context = func_00505B20();
    State *state = (State *)((u32)context * 20 + (u32)D_0030A490);
    u32 descriptor;
    Action action;
    s32 group;

    func_004BA958();
    descriptor = (u32)D_001CDAC8;
    state->first = func_00499CA0((void *)descriptor, -1);
    descriptor += 8;
    func_005054F8(func_004A1A60(&D_002217E0, 7), 1);
    func_00506120((u32)func_004A1A60(&D_002217E0, 7), (u32)state->first);
    state->second = func_00499CA0((void *)descriptor, -1);
    func_005054F8(func_004A1A60(&D_002217E0, 4), 1);
    func_00506120((u32)func_004A1A60(&D_002217E0, 4), (u32)state->second);
    state->third = func_00499CA0((void *)(descriptor - 0x18), -1);
    func_005054F8(func_004A1A60(&D_002217E0, 1), 1);
    func_00506120((u32)func_004A1A60(&D_002217E0, 1), (u32)state->third);
    state->phase = 1;
    state->selected = 0;
    do {
        func_004BA620();
        action = *(Action *)((u32)D_003D9538 + (u32)state->selected * 20);
        action(0);
        state->selected = (s32)((u32)state->selected + 1);
    } while (state->selected < 8);
    func_00497628(&state->selected, 8, func_004BA600);
    func_0049D170(context, 0, func_004A1A60(&D_002217E0, 0x12));
    func_0049D280(context, 1);
    group = D_002217E0;
    func_0049C400(context, 0, group, func_004A1A60(&D_002217E0, 0x12), 0);
    func_0049C290(context, 1);
    func_004BA6D8();
}
