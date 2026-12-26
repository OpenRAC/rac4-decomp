/* cflags: @ee296 @eeas -O2 -G0 -mno-split-addresses -fno-strict-aliasing */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/levels.h"

typedef struct {
    u32 tag;
    s32 offset;
} RelocationIndex;

typedef struct {
    s32 count;
    RelocationIndex entries[0];
} RelocationDirectory;

extern RelocationDirectory D_L00_004FA688;

void dnas_menu_block_info(u32 id, s32 *origin, s32 *count, const void **payload)
{
    const RelocationDirectory *directory;
    u32 minimum = 0;
    s32 offset;
    s32 i;
    const s32 *record = NULL;
    const RelocationDirectory *index;

    if (id > minimum) {
        directory = &D_L00_004FA688;
        if (directory == NULL) {
            directory = NULL;
        }
        offset = -1;
        index = directory;

        for (i = 0; i < index->count; i++) {
            if ((directory->entries[i].tag >> 1) == id) {
                offset = directory->entries[i].offset;
                break;
            }
        }
        if (offset >= 0) {
            record = (const s32 *)index;
            record = (const s32 *)&((const RelocationDirectory *)record)->entries[((const RelocationDirectory *)record)->count];
            record = (const s32 *)((const u8 *)record + offset);

            *origin = record[0];
            *count = record[1];
            *payload = record + 2;
            return;
        }
    }
    *origin = 0;
    *count = 0;
    *payload = NULL;
}
