#include "common.h"
#include "names/level_15.h"

typedef struct Obj Obj;

extern void func_00560F28(Obj *o, u8 state, s32 type);

s32 mission_complete_object = 0;

// Stores the object pointer in the global slot and asks the helper to switch its state.
void func_L15_004EC258(Obj *o) {
    mission_complete_object = (s32)o;
    func_00560F28(o, 1, -1);
}
