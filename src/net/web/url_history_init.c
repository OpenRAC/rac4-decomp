/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct UrlHistory UrlHistory;
struct UrlHistory {
    char _p0[0x2020];
    s32 url_count;
};

void libc_memset(void *, s32, s32);

/* Clears a history of 32 addresses and sets its count to 0. */
void url_history_init(UrlHistory *history) {
    libc_memset(history, 0, 0x2020);
    history->url_count = 0;
}
