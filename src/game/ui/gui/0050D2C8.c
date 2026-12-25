/* cflags: -mno-split-addresses */
#include "common.h"

/* As written it only calls itself. func_0050C5C0 calls it with a destination, a source and 0x1C8
   bytes, like a block copy. */
void func_0050D2C8(void) {
    func_0050D2C8();
}
