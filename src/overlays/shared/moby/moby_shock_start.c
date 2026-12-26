#include "common.h"
#include "names/levels.h"

extern void *func_L00_005EAC30(void *);
extern void func_L00_005EB528(s32, s32, u32, s32);
extern s32 func_L00_0066D2C8(s32, s32, void *, s32);

/* If the object has a record, marks the object and raises the counter at +0x26 of the record to
   at least min_count. */
void moby_shock_start(s32 object, s32 min_count) {
    u8 *record = func_L00_005EAC30((void *)object);
    s32 count;

    if (record != NULL) {
        func_L00_005EB528(object, 3, 0x80F08000, 0);
        func_L00_0066D2C8(2, 4, (void *)object, 0x201C);
        count = *(s16 *)(record + 0x26);
        if (count < min_count) {
            count = min_count;
        }
        *(s16 *)(record + 0x26) = count;
    }
}
