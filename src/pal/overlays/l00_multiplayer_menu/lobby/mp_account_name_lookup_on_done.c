/* cflags: -G16 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct {
    u32 low_word, high_word;
} NetworkId;

typedef struct __attribute__((packed)) {
    NetworkId id;
} PackedId;

typedef struct {
    PackedId ids[16];
    s32 count;
    s32 status;
} MenuIdList;

extern s32 rt_address_to_string(u8 *, u64);
extern char *libc_strncpy(char *, const char *, u32);
extern char mp_looked_up_account_name[16];
u8 mp_name_lookup_pending = 0;
extern s32 mp_name_lookup_status;

/* Resolve the listed IDs and keep the first name on success. */
void mp_account_name_lookup_on_done(const MenuIdList *list)
{
    s32 status = list->status;
    s32 i;
    u8 name[16];
    PackedId id;

    mp_name_lookup_pending = 0;
    mp_name_lookup_status = status;
    if (status == 0) {
        for (i = 0; i < list->count; i++) {
            id = list->ids[i];
            rt_address_to_string(name, ((u64)id.id.high_word << 32) | id.id.low_word);
            if (i == 0) {
                libc_strncpy(mp_looked_up_account_name, (const char *)name, 16);
                mp_looked_up_account_name[15] = 0;
            }
        }
    }
}
