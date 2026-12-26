/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 pem_prompt;
/* Returns the address of the prompt string, or null when it is empty. */
s32 pem_get_prompt(void)
{ return pem_prompt ? (s32)&pem_prompt : 0; }
