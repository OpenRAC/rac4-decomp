/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"


typedef struct Ctx_1EF04A4 Ctx_1EF04A4;

typedef struct {
    u8 pad0[0xC];
    s32 (*send)(Ctx_1EF04A4 *, u16 *, u32);
} Ops_1EF04A4;

struct Ctx_1EF04A4 {
    u8 pad0[0x10414];
    s32 sent;
    u8 pad10418[4];
    Ops_1EF04A4 *ops;
};

extern char D_0019C540[];
extern void assert_fail(char *, s32);

/* Allocates from a heap with the given alignment through its allocate method, adding padding to
   the size (at least 8 bytes), and counts the allocation. */
s32 func_01EF04A4(Ctx_1EF04A4 *heap, u16 *size, u32 alignment) {
    s32 padding = 4;
    s32 block;

    if (alignment >= 0x100) {
        assert_fail(D_0019C540, 0x52);
    }
    if (alignment != 0) {
        if (alignment >= 5) {
            padding = alignment;
        }
    }
    block = heap->ops->send(heap, size + padding, alignment);
    heap->sent++;
    return block;
}
