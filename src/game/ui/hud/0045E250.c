/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/0045EA68.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/resident_data.h"

extern u16 help_log_text_ids[];
extern s32 help_log_count;
extern s32 func_0045DF28(s32);
extern s32 func_0045DF58(s32);

// MRU list
s32 func_0045E250(s32 id) {
    s32 i;
    u16 key;

    if (func_0045DF28(id) != 0) {
        return 0;
    }
    if (func_0045DF58(id) != 0) {
        return 0;
    }
    key = id;
    for (i = 0; help_log_text_ids[i] != key && i < help_log_count; i++) {
    }
    if (i < help_log_count) {
        for (; i < help_log_count - 1; i++) {
            help_log_text_ids[i] = help_log_text_ids[i + 1];
        }
        help_log_text_ids[i] = 0;
        help_log_count--;
    }
    help_log_text_ids[help_log_count++] = key;
    return 1;
}
