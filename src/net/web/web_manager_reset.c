/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0xA4];
    s32 first_page;
    s32 second_page;
    s32 fAC;
    char _pB0[0x3018];
    s32 url_aliases;
    s32 f30CC;
    char _p30D0[0x4];
    s32 f30D4;
    s32 f30D8;
    char _p30DC[0x5C];
    s32 f3138;
    s32 f313C;
};

void libc_memset(void *, s32, s32);
void web_manager_set_default_layout();

/* Resets the web interface manager's state and re-enables it. */
void web_manager_reset(WebManager *manager) {
    manager->f30CC = 1;
    manager->second_page = 0;
    manager->first_page = 0;
    manager->fAC = 0;
    manager->f30D4 = 0;
    manager->f30D8 = 0;
    manager->url_aliases = 0;
    web_manager_set_default_layout();
    manager->f30CC = 1;
    libc_memset((void *)((u8 *)manager + 0x2C), 0, 0x4C);
    manager->f3138 = 0xFF;
    manager->f313C = 0xFFFF;
}
