#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Clears the license wait flag and the first byte of the assembled license text. */
void mp_news_clear_license(void) {
    void *news;

    news = (*(void **)((u8 *)mp_session + 0x68));
    (*(s8 *)((u8 *)(news) + 0x60)) = 0;
    (*(s8 *)((u8 *)(news) + 0x6C)) = 0;
}
