/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"


typedef struct {
    void *key;
    void *value;
} StringPair;

typedef struct {
    StringPair pairs[128];
    s32 count;
} StringPairList;

extern char str_cquery_params_cpp[];
extern s32 web_string_size_with_terminator(void *);
extern void *web_get_heap(void);
extern void assert_fail(char *, s32);
extern void *heap_alloc(void *, s32, s32, s32, char *);
extern void web_copy_string(void *, void *, s32);

/* Appends copies of a key and value string to a list of up to 128 pairs, allocating from the
   given heap or the default one. */
void string_pair_list_add(StringPairList *list, void *key, void *value, void *heap) {
    void *alloc_heap;
    s32 key_size = web_string_size_with_terminator(key);
    s32 value_size = web_string_size_with_terminator(value);

    if (heap != 0) {
        alloc_heap = heap;
    } else {
        alloc_heap = web_get_heap();
    }
    if (list->pairs[list->count].key != 0) {
        assert_fail(str_cquery_params_cpp, 0x70);
    }
    if (list->pairs[list->count].value != 0) {
        assert_fail(str_cquery_params_cpp, 0x71);
    }
    list->pairs[list->count].key = heap_alloc(alloc_heap, key_size, 0, 0x74, str_cquery_params_cpp);
    list->pairs[list->count].value = heap_alloc(alloc_heap, value_size, 0, 0x75, str_cquery_params_cpp);
    web_copy_string(list->pairs[list->count].key, key, key_size);
    web_copy_string(list->pairs[list->count].value, value, value_size);
    list->count++;
}
