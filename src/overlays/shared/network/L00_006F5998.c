#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *guber_alloc_level(s32, s32, s32);
extern s32 guber_local_creator_id;
void *guber_shared_record = 0;

// Create the record, remember it globally and clear its +0x2C byte.
void func_L00_006F5998(void) {
    void *value = guber_alloc_level(6, guber_local_creator_id, -2);
    guber_shared_record = value;
    *(u8 *)((u8 *)value + 0x2C) = 0;
}
