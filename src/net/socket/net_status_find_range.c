/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 lo; s32 hi; s32 f8; s32 fC; } StatusRange;
extern void kprintf(char *, ...);
extern char net_status_prompt_format[];
extern char str_get_msg_entry[];
extern char str_no_match_for[];
/* Searches the table for the first entry whose inclusive range contains key and returns it, or
   logs the key and returns null. */
StatusRange *net_status_find_range(s32 key, StatusRange *entry) {
    for (; entry->f8 != 0; entry++) {
        if (key >= entry->lo && key <= entry->hi) {
            return entry;
        }
    }
    kprintf(net_status_prompt_format, str_get_msg_entry);
    kprintf(str_no_match_for, key);
    return 0;
}
