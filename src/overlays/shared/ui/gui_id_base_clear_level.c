/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_00699148(s32, s32);

/* Clears the base of the GUI ids by setting it to 0 with func_L00_00699148. */
s32 gui_id_base_clear_level(s32 value) {
    return func_00699148(value, 0);
}
