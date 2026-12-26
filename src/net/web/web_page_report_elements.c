/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 web_get_manager(void);
extern s32 web_get_heap(void);
extern s32 web_get_host(void);
extern void web_manager_dispatch_event(void *arg0, s32 arg1, s32 arg2);
extern s32 heap_alloc(s32, s32, s32, s32, s32);
extern s32 heap_free(s32 object, s32 pointer_word);
extern s32 ui_widget_get_name(s32 arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_cpage_cpp[];

typedef s32 (*Method)(void *);
typedef s32 (*Method3)(void *, void *, s32);

/* Count the non-empty slots of the table at page + 0x6358 and fill a 20-byte record per slot. */
void web_page_report_elements(u8 *page)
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
        assert_fail((char *)str_cpage_cpp, 0xAA3);
    }
    tbl = *(u8 **)(page + 0x6358);
    s1 = (u8 **)(tbl + 8);
    if (s1 == NULL) {
        assert_fail((char *)str_cpage_cpp, 0xAA5);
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
    records = (u8 *)heap_alloc(heap, size, 0, 0xAB7, (s32)str_cpage_cpp);
    if (records != NULL) {
        s4 = 0;
        libc_memset(records, 0, size);
        if (count > 0) {
            s0 = s1;
            out = records;
            do {
                if (*s0 == 0) {
                    assert_fail((char *)str_cpage_cpp, 0xAC2);
                }
                *(u8 **)(out + 0x10) = *s0;
                s4 += 1;
                *(s32 *)(out + 0xC) = ((Method)*(void **)(*(u8 **)(*s0 + 0xB0) + 0x38))(*s0);
                *(s32 *)out = ((Method)*(void **)(*(u8 **)(*s0 + 0xB0) + 0x3C))(*s0);
                *(s32 *)(out + 4) = ui_widget_get_name((s32)*s0);
                *(s32 *)(out + 8) = *(s32 *)(*s0 + 0xA0);
                s0++;
                out += 0x14;
            } while (s4 < count);
        }
        web_manager_dispatch_event((void *)web_get_manager(), 0xB, 0);
        obj = (u8 *)web_get_host();
        ((Method3)*(void **)(*(u8 **)(obj + 0x10) + 0x20))(obj, records, count);
        heap_free(heap, (s32)records);
    }
}
