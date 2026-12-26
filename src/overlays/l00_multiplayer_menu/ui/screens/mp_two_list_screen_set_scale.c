#include "common.h"
#include "names/levels.h"

/* Stores two floats at 0x278 and 0x27C, which the constructor sets to 0.5. */
void mp_two_list_screen_set_scale(char *menu, float b, float c) {
    *(float *)(menu+632)=b;
    *(float *)(menu+636)=c;
}
