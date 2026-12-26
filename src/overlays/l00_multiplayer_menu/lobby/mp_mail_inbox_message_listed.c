#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[8];
    u32 count;
} List;

typedef struct {
    u32 flags;
    s32 key[3];
    s32 value;
    s32 f14;
} InboxRow;

typedef struct {
    u8 pad00[0x98];
    s32 value;
} Source;

typedef struct {
    u8 pad00[4];
    s32 state;
    List *list;
    u32 last;
} Context;

extern s32 libc_sscanf(void *, const char *, ...);
extern InboxRow *mp_mail_pool_get(List *, u32);
extern InboxRow *mp_mail_pool_alloc(List *);
extern void mp_mail_entry_parse_path(InboxRow *, Source *);
extern void mp_mail_pool_free(List *, InboxRow *);
extern const char str_msgs_u_s_msg_2[];

/* The number of rows in a list. */
static __inline__ u32 count_of(List *list) {
    return list->count;
}

/* Reads the three numbers of the source's text. Returns whether all were there. */
static __inline__ s32 parse(Source *source, s32 *key) {
    return libc_sscanf(source, str_msgs_u_s_msg_2, &key[0], &key[1], &key[2]) == 3;
}

/* Updates the row that matches the three numbers in the source's text, adding one if none does, or, with no source,
   retires all marked rows. */
void mp_mail_inbox_message_listed(s32 unused, Source *source, s32 unused2, Context *context) {
    u32 i;
    u32 j;
    s32 found;
    InboxRow *row;
    InboxRow *added;
    s32 key[3];

    if (source != 0) {
        if (parse(source, key)) {
            found = 0;
            for (i = 0; !found && i < count_of(context->list); i++) {
                row = mp_mail_pool_get(context->list, i);
                if (row != 0 && row->flags != 0 && row->key[0] == key[0] && row->key[1] == key[1] && row->key[2] == key[2]) {
                    if (row->value != source->value) {
                        row->value = source->value;
                        row->flags |= 2;
                    }
                    row->f14 = 0;
                    found = 1;
                }
            }
            if (!found) {
                added = mp_mail_pool_alloc(context->list);
                if (added != 0) {
                    mp_mail_entry_parse_path(added, source);
                }
            }
        }
    } else {
        for (j = 0; j < count_of(context->list); j++) {
            InboxRow *entry = mp_mail_pool_get(context->list, j);

            if (entry != 0 && entry->flags != 0 && entry->f14 != 0) {
                mp_mail_pool_free(context->list, entry);
            }
        }
        context->state = 6;
        context->last = 0xFFFFFFFFU;
    }
}
