/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void *web_copy_string(void *, const void *, s32);
extern s32 func_01EEFB08(char *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019C588[];
extern char D_0019C598[];

/* Steps back in the history: decrements the count and returns the entry at it. With one entry it
   reloads the default address into the first slot and returns NULL. */
void *func_01EF094C(void *history) {
    s32 default_url;
    s32 count;

    count = *(s32 *)((u8 *)history + 0x2020);
    if (count <= 0) {
        assert_fail(D_0019C588, 0x6E);
        count = *(s32 *)((u8 *)history + 0x2020);
        return (u8 *)history + ((count << 8) + count);
    }
    if (count == 1) {
        default_url = func_01EEFB08(D_0019C598);
        if (default_url != 0) {
            web_copy_string(history, (void *)default_url, 0x101);
        }
        return 0;
    }
    count = count - 1;
    *(s32 *)((u8 *)history + 0x2020) = count;
    return (u8 *)history + ((count << 8) + count);
}
