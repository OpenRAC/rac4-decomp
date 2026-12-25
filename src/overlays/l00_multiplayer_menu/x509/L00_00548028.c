/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"

extern s8 pem_prompt;
/* Returns the address of the prompt string, or null when it is empty. */
s32 func_L00_00548028(void)
{ return pem_prompt ? (s32)&pem_prompt : 0; }
