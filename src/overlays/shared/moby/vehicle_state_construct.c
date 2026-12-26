#include "common.h"
#include "names/levels.h"

s32 func_L01_006B3B20(void *);
extern s32 D_003B14E0_[];
#define D_003B14E0 (D_003B14E0_[0])

/* Constructs the object: stores the table address at offset 0x14 and constructs the member at
   offset 0x20. Returns the object. */
void *vehicle_state_construct(void *object) {
    *(s32 *)((u32)object + 0x14) = (s32)&D_003B14E0;
    func_L01_006B3B20((void *)((u32)object + 0x20));
    return object;
}
