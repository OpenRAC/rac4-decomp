#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern u16 help_log_text_ids[];
extern s32 help_log_count;
extern s32 func_0045E740(s32);
extern s32 help_log_id_is_excluded(s32);

// MRU list
s32 help_log_add(s32 id) {
    s32 i;
    u16 key;

    if (func_0045E740(id) != 0) {
        return 0;
    }
    if (help_log_id_is_excluded(id) != 0) {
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
