/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern void *(*xml_allocate_callback[])(s32);
extern void (*xml_free_func[])(u8 *);

/* Grows the parser's attribute pointer array by 12 entries when it is half full. Returns 1 if
   out of memory, else 0. */
s32 xml_parser_grow_attributes(u8 *parser) {
    u32 capacity = *(u32 *)(parser + 0x34);
    u32 new_capacity;
    u8 *buf;

    if (*(u32 *)(parser + 0x38) < capacity * 2) {
        return 0;
    }
    new_capacity = capacity + 12;
    *(u32 *)(parser + 0x34) = new_capacity;
    buf = (u8 *)xml_allocate_callback[0](new_capacity * 8);
    if (buf == 0) {
        return 1;
    }
    libc_memset(buf, 0, *(s32 *)(parser + 0x34) * 8);
    libc_memcpy(buf, *(u8 **)(parser + 0x40), *(s32 *)(parser + 0x38) * 4);
    xml_free_func[0](*(u8 **)(parser + 0x40));
    *(u8 **)(parser + 0x40) = buf;
    return 0;
}
