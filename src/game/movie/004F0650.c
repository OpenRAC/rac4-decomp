/* cflags: -G0 */
#include "common.h"

/* Clears the word at address 0x221EF0. */
void func_004F0650(void) {
    (*(s32 *)(0x221EF0)) = 0;
}
