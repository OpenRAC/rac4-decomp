/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_svuristore_cpp[];
extern s32 libc_strlen(u8 *);
extern void *web_copy_string(void *, const void *, s32);
extern s32 web_get_heap(void);
extern s32 heap_alloc(s32, s32, s32, s32, void *);
extern void assert_fail(char *, s32);

typedef struct {
    void *key_text;
    void *value_text;
} UiStringPair;

/* Frees any old strings, then stores copies of the key and value. */
void ui_string_pair_set(UiStringPair *pair, u8 *key, u8 *value) {
    s32 heap;

    if (pair->key_text != 0 || pair->value_text != 0) {
        assert_fail((char *)str_svuristore_cpp, 0x38);
    }
    heap = web_get_heap();
    pair->key_text = (void *)heap_alloc(heap, libc_strlen(key) + 1, 0, 0x3A, str_svuristore_cpp);
    pair->value_text = (void *)heap_alloc(heap, libc_strlen(value) + 1, 0, 0x3B, str_svuristore_cpp);
    if (key == 0 || value == 0) {
        assert_fail((char *)str_svuristore_cpp, 0x3E);
    }
    web_copy_string(pair->key_text, key, libc_strlen(key) + 1);
    web_copy_string(pair->value_text, value, libc_strlen(value) + 1);
}
