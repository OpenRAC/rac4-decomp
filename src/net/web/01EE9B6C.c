/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s32 func_01EEE12C(void);
extern s32 web_get_heap(void);
extern s32 func_01EEE45C(void);
extern void func_01EEF814(void *arg0, s32 arg1, s32 arg2);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern s32 func_01EF0550(s32 object, s32 pointer_word);
extern s32 func_01EF3E04(s32 arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 D_0019B460[];

typedef s32 (*Method)(void *);
typedef s32 (*Method3)(void *, void *, s32);

/* Count the non-empty slots of the table at page + 0x6358 and fill a 20-byte record per slot. */
void func_01EE9B6C(u8 *page)
{
    s32 heap;
    u8 **s1;
    u8 **v1;
    u8 **s0;
    u8 *records;
    u8 *out;
    u8 *obj;
    u8 *tbl;
    s32 count;
    s32 s4;
    s32 size;

    heap = web_get_heap();
    if (heap == 0) {
        assert_fail((char *)D_0019B460, 0xAA3);
    }
    tbl = *(u8 **)(page + 0x6358);
    s1 = (u8 **)(tbl + 8);
    if (s1 == NULL) {
        assert_fail((char *)D_0019B460, 0xAA5);
    }
    count = 0;
    if (*(s32 *)(tbl + 8) != 0) {
        v1 = s1;
        do {
            count += 1;
            v1++;
        } while (count < 0x100 && *v1 != 0);
    }
    size = ((count << 2) + count) << 2;
    records = (u8 *)func_01EF04A4(heap, size, 0, 0xAB7, (s32)D_0019B460);
    if (records != NULL) {
        s4 = 0;
        libc_memset(records, 0, size);
        if (count > 0) {
            s0 = s1;
            out = records;
            do {
                if (*s0 == 0) {
                    assert_fail((char *)D_0019B460, 0xAC2);
                }
                *(u8 **)(out + 0x10) = *s0;
                s4 += 1;
                *(s32 *)(out + 0xC) = ((Method)*(void **)(*(u8 **)(*s0 + 0xB0) + 0x38))(*s0);
                *(s32 *)out = ((Method)*(void **)(*(u8 **)(*s0 + 0xB0) + 0x3C))(*s0);
                *(s32 *)(out + 4) = func_01EF3E04((s32)*s0);
                *(s32 *)(out + 8) = *(s32 *)(*s0 + 0xA0);
                s0++;
                out += 0x14;
            } while (s4 < count);
        }
        func_01EEF814((void *)func_01EEE12C(), 0xB, 0);
        obj = (u8 *)func_01EEE45C();
        ((Method3)*(void **)(*(u8 **)(obj + 0x10) + 0x20))(obj, records, count);
        func_01EF0550(heap, (s32)records);
    }
}
