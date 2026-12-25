/* cflags: @ee296 -O2 -G0 -fno-schedule-insns -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { s32 x[6]; } Type1;
extern s32 web_get_heap(void);
extern Type1 *func_01EF04A4(s32, s32, s32, s32, void *);
extern char D_0019C7B8[];
/* Allocates the widget's context block and copies the given six words into it. */
void func_01EF3C70(u8 *widget, Type1 *context) {
    Type1 *copy = func_01EF04A4(web_get_heap(), 0x18, 0, 0xE0, D_0019C7B8);
    *(Type1 **)(widget + 0x80) = copy;
    *copy = *context;
}
