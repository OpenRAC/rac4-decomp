/* cflags: -G0 */
#include "common.h"

extern u8 D_00170EB0;

/* Sets the object's virtual table to D_00170EB0. */
void func_01F07D54(void **self) {
    *self = &D_00170EB0;
}
