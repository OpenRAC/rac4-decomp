/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
/* Return 0x40 when the global byte flag is nonzero; otherwise the other global. */

/* Returns the number of lines held in the chat log: 0x40 once it has wrapped, otherwise the next
   write index. */
s32 mp_chat_log_count(void) {
    return (mp_chat_log_wrapped != 0) ? 0x40 : mp_chat_log_next;
}
