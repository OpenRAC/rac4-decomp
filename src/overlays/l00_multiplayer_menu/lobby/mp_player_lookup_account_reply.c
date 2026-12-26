#include "common.h"

#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct {
    char text[0x148];
} Record;

typedef struct {
    u8 pending;
    u8 pad1[3];
    Record primary;
    u8 pad14C[0x1E8 - 0x14C];
    u32 ids[20];
    u8 waiting[20];
    Record *records[20];
} LookupTable;

typedef struct {
    u8 pad0[0x5C];
    LookupTable *table;
} MenuContext;

extern char mp_player_lookup_id_format[];
extern s32 libc_sscanf(const char *, const char *, ...);

/* Account reply callback: reads the request id from the record's text; id 0 fills the primary
   record, other ids are matched against the 20 waiting slots and copied to the slot's record. */
void mp_player_lookup_account_reply(const Record *reply)
{
    LookupTable *lookup = ((MenuContext *)mp_session)->table;
    u32 id;
    s32 slot;
    s32 i;

    if (libc_sscanf(reply->text, mp_player_lookup_id_format, &id) != 1) return;
    if (id == 0) {
        lookup->pending = 0;
        lookup->primary = *reply;
    } else {
        slot = -1;
        for (i = 0; i < 20; i++) {
            if (id == lookup->ids[i]) slot = i;
        }
        if (slot != -1) {
            lookup->waiting[slot] = 0;
            if (lookup->records[slot]) {
                *lookup->records[slot] = *reply;
            }
        }
    }
}
