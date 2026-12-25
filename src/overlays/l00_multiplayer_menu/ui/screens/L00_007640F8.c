#include "common.h"

/* Stores two floats at 0x278 and 0x27C, which the constructor sets to 0.5. */
void func_L00_007640F8(char *menu, float b, float c) {
    *(float *)(menu+632)=b;
    *(float *)(menu+636)=c;
}
