/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_L00_0051AB48(u8 *);

/* Passes the block at offset 0x2C of the object on to its handler. */
void func_L00_0052DB78(u8 *object)
{
    func_L00_0051AB48(object + 0x2C);
}
