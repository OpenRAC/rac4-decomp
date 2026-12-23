/* cflags: @ee296 -O2 -G0 */
#include "menu_record_memory.h"

typedef struct { u8 data[0x8]; s32 f8; } Type1;

// Clears the trailing word and the first 12 bytes.
void func_00403210__pal(Type1 *p) {
    p->f8 = 0;
    func_00403308(p, 0, 0xC);
}
