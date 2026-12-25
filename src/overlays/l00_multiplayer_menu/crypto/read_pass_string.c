/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_00551E10(s32, s32, s8 *, s32);
extern s8 pem_prompt[];

/* Reads a password, using the stored prompt when none is given. */
s32 read_pass_string(s32 buffer, s32 length, s8 *prompt, s32 verify) {
    if (prompt == NULL) {
        prompt = (pem_prompt[0] == 0) ? NULL : pem_prompt;
    }
    return func_00551E10(buffer, length, prompt, verify);
}
