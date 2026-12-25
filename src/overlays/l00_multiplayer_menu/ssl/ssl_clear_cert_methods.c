/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BB880). */
extern s32 ssl_cert_methods[];
extern void libc_memset(void *, s32, s32);

/* Zeroes the 0xE8-byte table of certificate method callbacks. */
void ssl_clear_cert_methods(void) {
    libc_memset(ssl_cert_methods, 0, 0xE8);
}
