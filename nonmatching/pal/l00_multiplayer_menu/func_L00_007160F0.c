/* PAL SCES_532.85 near miss.
 * SIZE 192/196. The indirect release call schedules its object and method-table loads differently. A global address replaces a nop in the call delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007160F0 nonmatching/pal/l00_multiplayer_menu/func_L00_007160F0.c --diff
 */
#include "common.h"

typedef struct Actor Actor;

typedef struct ActorVt {
    char pad0[0xC];
    void (*fC)(Actor *);
} ActorVt;

struct Actor {
    char pad0[4];
    ActorVt *f4;
};

extern Actor *func_004A36F0(s32 index);

s32 D_00220CF0 = 0;
extern s32 D_00220CF4[];

/* Release the slot at +0x70. A set byte at +0x6C clears both globals through slots 0 and 1. */
void func_L00_007160F0(u8 *obj) {
    s32 index;
    Actor *actor;

    index = *(s32 *)(obj + 0x70);
    if (index < 0) {
        return;
    }
    if (*(u8 *)(obj + 0x6C) != 0) {
        actor = func_004A36F0(0);
        actor->f4->fC(actor);
        actor = func_004A36F0(1);
        actor->f4->fC(actor);
        D_00220CF0 = 0;
        D_00220CF4[0] = 0;
    } else {
        ActorVt *vt;
        s32 *slots;

        actor = func_004A36F0(index);
        slots = &D_00220CF0;
        vt = actor->f4;
        vt->fC(actor);
        slots[*(s32 *)(obj + 0x70)] = 0;
    }
    *(s32 *)(obj + 0x70) = -1;
}
