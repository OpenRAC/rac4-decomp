#include "common.h"
#include "names/game.h"

extern void *viewport_get_record();

/* Reads the two floats at offsets 0x10 and 0x14 of a viewport record into the outputs. */
void viewport_get_scale(void *view, float *first_out, float *second_out) {
    void *result;

    result = viewport_get_record();
    *first_out = *(float *)((char *)result + 0x10);
    *second_out = *(float *)((char *)result + 0x14);
}
