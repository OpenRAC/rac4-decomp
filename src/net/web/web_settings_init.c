/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct WebServerConfig WebServerConfig;
struct WebServerConfig {
    char _p0[0x40];
    s32 port;
    char _p44[0x100];
    s32 is_valid;
};

s32 libc_memset(void *, s32, s32);

/* Resets the record: clears its name and address and sets the number at 0x40 to -1. */
void web_settings_init(WebServerConfig *record) {
    record->port = -1;
    record->is_valid = 0;
    libc_memset((void *)((u8 *)record + 0x44), 0, 0x100);
    libc_memset(record, 0, 0x40);
}
