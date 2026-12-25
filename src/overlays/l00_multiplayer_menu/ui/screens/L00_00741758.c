#include "common.h"

/* Returns the keyboard's basic-layout flag. */
u8 func_L00_00741758(void *keyboard) {
    return *(u8 *)((u8 *)keyboard + 616);
}
