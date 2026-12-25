#include "common.h"
#include "names/level_00.h"
typedef struct { u32 words[7]; } Copy;
typedef struct { char pad[0x154]; u8 flag; char pad2[3]; Copy data; } Target;
typedef struct { char pad[0x1d]; u8 flag; char pad2[0x46]; Target *target; } Owner;
extern Owner *mp_session;
// Clear the flag and copy the record when the owner permits it.
void func_L00_007797B0(Copy *arg0) {
    Owner *owner = mp_session;
    Target *target = owner->target;
    if (!owner->flag) {
        target->flag = 0;
        target->data = *arg0;
    }
}
