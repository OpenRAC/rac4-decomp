#include "common.h"

extern void *func_00448A20();

/* Reads the two floats at offsets 0x10 and 0x14 of a viewport record into the outputs. */
void func_00448C10(void *view, float *first_out, float *second_out) {
    void *result;

    result = func_00448A20();
    *first_out = *(float *)((char *)result + 0x10);
    *second_out = *(float *)((char *)result + 0x14);
}
