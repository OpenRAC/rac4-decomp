/* cflags: -G0 */
#include "common.h"
#include "names/game.h"

/* Clears the word at address 0x221EF0. */
void movie_display_stop(void) {
    (*(s32 *)(0x221EF0)) = 0;
}
