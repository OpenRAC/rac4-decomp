/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 mp_skill_eligible_flag;

/* Returns whether the byte `mp_skill_eligible_flag` is nonzero. */
s32 mp_skill_eligible(void) {
    return mp_skill_eligible_flag != 0;
}
