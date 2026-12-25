#include "common.h"
#include "names/level_00.h"
extern void *mp_session;
/* Reply callback that clears the wait flag at +0x2F54 of the news service and saves the status. */
void func_L00_0077C700(void *reply) {
    void *news;

    news = (*(void **)((u8 *)mp_session + 0x68));
    (*(s8 *)((u8 *)(news) + 0x2F54)) = 0;
    (*(s32 *)((u8 *)(news) + 0x2F58)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
