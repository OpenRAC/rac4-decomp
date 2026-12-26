/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 str_sequence_scalable_extension_is_not_implement[];
extern void mpeg_error(s32, void *);

/* from rac3-decomp's func_001347D0 */
void mpeg_sequence_scalable_extension(s32 arg0) {
    mpeg_error(arg0, str_sequence_scalable_extension_is_not_implement);
}
