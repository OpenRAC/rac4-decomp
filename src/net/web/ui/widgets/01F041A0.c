/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 D_0019E050[];
extern s32 libc_strlen(u8 *);
extern void *web_copy_string(void *, const void *, s32);
extern s32 web_get_heap(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, void *);
extern void assert_fail(char *, s32);

typedef struct {
    void *unk0;
    void *unk4;
} S;

/* Frees any old strings, then stores copies of the key and value. */
void func_01F041A0(S *pair, u8 *key, u8 *value) {
    s32 heap;

    if (pair->unk0 != 0 || pair->unk4 != 0) {
        assert_fail((char *)D_0019E050, 0x38);
    }
    heap = web_get_heap();
    pair->unk0 = (void *)func_01EF04A4(heap, libc_strlen(key) + 1, 0, 0x3A, D_0019E050);
    pair->unk4 = (void *)func_01EF04A4(heap, libc_strlen(value) + 1, 0, 0x3B, D_0019E050);
    if (key == 0 || value == 0) {
        assert_fail((char *)D_0019E050, 0x3E);
    }
    web_copy_string(pair->unk0, key, libc_strlen(key) + 1);
    web_copy_string(pair->unk4, value, libc_strlen(value) + 1);
}
