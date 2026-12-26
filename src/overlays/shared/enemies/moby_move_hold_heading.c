#include "common.h"
#include "names/levels.h"

/* Look up the global object; if it exists, hand arg0's 16-byte payload plus the
   object's own float to the setter helper and return its result, else return 0. */
typedef int u128 __attribute__((mode(TI)));

extern void *func_00595D00(void);
extern s32 func_005A9968(void *arg0, u128 arg1, s32 arg2, f32 arg3, f32 arg4);

/* If the object has a record, calls func_005A9968 with the object's position, mode 1 and the
   record's yaw at +0xD4, and returns the result; otherwise 0. */
s32 moby_move_hold_heading(void *moby) {
    void *record;
    s32 result;

    record = func_00595D00();
    if (record != 0) {
        result = func_005A9968(moby, *(u128 *)((char *)moby + 0x10), 1, 0.0f,
                               *(f32 *)((char *)record + 0xD4));
    } else {
        result = 0;
    }
    return result;
}
