/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 rsa_verify_method_override;
/* Update an observed global or memory field. */

/* Stores the value in the global at 0x004A19B8. */
void rsa_set_verify_method(s32 arg0) {
    rsa_verify_method_override = arg0;
}
