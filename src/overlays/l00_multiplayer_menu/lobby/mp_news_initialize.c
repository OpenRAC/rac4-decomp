#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
/* Clears the news service's wait flags, invalidates its timestamps and pages, zeroes its
   0x2EE0-byte text area and returns it. */
void *mp_news_initialize(void *news) {
    (*(s8 *)((u8 *)(news) + 0)) = 0;
    (*(s8 *)((u8 *)(news) + 0x60)) = 0;
    (*(s8 *)((u8 *)(news) + 0x2F4C)) = 0;
    (*(s8 *)((u8 *)(news) + 0x2F54)) = 0;
    (*(s8 *)((u8 *)(news) + 0x2F5C)) = 0;
    (*(s8 *)((u8 *)(news) + 0x2F5D)) = 0;
    (*(s8 *)((u8 *)(news) + 0x2F88)) = 0;
    (*(s8 *)((u8 *)(news) + 0x2F89)) = 0;
    (*(s32 *)((u8 *)(news) + 0x2F8C)) = -1;
    (*(s32 *)((u8 *)(news) + 0x2F90)) = -1;
    (*(s32 *)((u8 *)(news) + 0x2F94)) = -1;
    libc_memset(news + 0x2FBC, 0, 0x2EE0);
    return news;
}
