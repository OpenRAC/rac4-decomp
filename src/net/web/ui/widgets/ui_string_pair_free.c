/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct UiStringPair UiStringPair;
struct UiStringPair {
    s32 key_text;
    s32 value_text;
};

s32 web_get_heap();
void heap_free(s32, s32);

/* Frees both strings of a pair. */
void ui_string_pair_free(UiStringPair *pair) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = web_get_heap();
    temp_v0_2 = pair->key_text;
    temp_a0 = temp_v0;
    if (temp_v0_2 != 0) {
        heap_free(temp_a0, temp_v0_2);
    }
    temp_a1 = pair->value_text;
    if (temp_a1 != 0) {
        heap_free(temp_v0, temp_a1);
    }
}
