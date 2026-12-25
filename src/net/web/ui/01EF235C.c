/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"


typedef struct {
    void *key;
    void *value;
} Pair_1EF235C;

typedef struct {
    Pair_1EF235C pairs[128];
    s32 count;
} Pool_1EF235C;

extern char D_0019C5D8[];
extern s32 func_01EEDFE0(void *);
extern void *web_get_heap(void);
extern void assert_fail(char *, s32);
extern void *func_01EF04A4(void *, s32, s32, s32, char *);
extern void web_copy_string(void *, void *, s32);

/* Appends copies of a key and value string to a list of up to 128 pairs, allocating from the
   given heap or the default one. */
void func_01EF235C(Pool_1EF235C *list, void *key, void *value, void *heap) {
    void *alloc_heap;
    s32 key_size = func_01EEDFE0(key);
    s32 value_size = func_01EEDFE0(value);

    if (heap != 0) {
        alloc_heap = heap;
    } else {
        alloc_heap = web_get_heap();
    }
    if (list->pairs[list->count].key != 0) {
        assert_fail(D_0019C5D8, 0x70);
    }
    if (list->pairs[list->count].value != 0) {
        assert_fail(D_0019C5D8, 0x71);
    }
    list->pairs[list->count].key = func_01EF04A4(alloc_heap, key_size, 0, 0x74, D_0019C5D8);
    list->pairs[list->count].value = func_01EF04A4(alloc_heap, value_size, 0, 0x75, D_0019C5D8);
    web_copy_string(list->pairs[list->count].key, key, key_size);
    web_copy_string(list->pairs[list->count].value, value, value_size);
    list->count++;
}
