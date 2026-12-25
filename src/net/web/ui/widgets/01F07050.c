/* cflags: -G0 */
#include "common.h"

extern u8 D_00170E40;

/* Sets the object's virtual table to D_00170E40. */
void func_01F07050(void **self) {
    *self = &D_00170E40;
}
