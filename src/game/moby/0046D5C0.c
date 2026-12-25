/* C adapted from rac3-decomp func_003C3C98 (NTSC-U func_003C3B80, commit 403f30a9) */
#include "common.h"
#include "names/game_data.h"

extern int moby_array;
extern int moby_list_end;
/* Walks every moby slot, reading its class pointer, and returns the last one read; probably a
   leftover debug check. */
int func_0046D5C0(void) {
    unsigned char *moby = (unsigned char *)(*(volatile int *)&moby_array);
    unsigned char *end = (unsigned char *)(*(volatile int *)&moby_list_end);
    int result = (int)end;

    if (moby != end) {
        do {
            result = *(int *)(moby + 0x24);
            moby += 0x100;
        } while (moby != end);
    }
    return result;
}
