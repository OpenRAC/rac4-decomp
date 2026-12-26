#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Brings a moby back: clears the hidden mode flags, restores the collision from its class and
   enters state 2. */
void lesson_target_activate(Obj *object)
{
    u8 *bytes = (u8 *)object;
    u32 flags = *(u16 *)(bytes + 0x34);
    u8 *class_data = *(u8 **)(bytes + 0x24);
    u32 collision;

    flags &= 0xFFBE;
    *(u16 *)(bytes + 0x34) = flags;
    flags |= *(u16 *)(class_data + 0x44) & 0x1000;
    *(u16 *)(bytes + 0x34) = flags;
    flags &= 0xFFFD;
    collision = *(u32 *)(class_data + 0x10);
    *(u16 *)(bytes + 0x34) = flags;
    *(u32 *)(bytes + 0x98) = collision;
    *(u32 *)(bytes + 0x98) = *(u32 *)(class_data + 0x10);
    moby_set_state(object, 2, -1);
}
