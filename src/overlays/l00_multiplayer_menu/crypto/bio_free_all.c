/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 bio_free(void *);                  /* extern */

/* Frees each stream of a chain in order, stopping after one that was still referenced elsewhere. */
void bio_free_all(void *bio) {
    s32 references;
    void *current;

    while (bio != NULL) {
        current = bio;
        references = (*(s32 *)((u8 *)(bio) + 0x2C));
        bio = (*(void **)((u8 *)(bio) + 0x24));
        bio_free(current);
        if (references >= 2) {
            break;
        }
    }
}
