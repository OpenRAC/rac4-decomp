/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Key { s32 len; s32 pad4; s32 data; } Key;
typedef struct Item { s32 pad0; s32 sub; Key *key; s32 val; } Item;
typedef struct List { s32 count; Item **items; } List;
typedef struct Obj { s32 pad0; List *list; } Obj;

extern s32 libc_memcmp(s32 a, s32 b, s32 n);
extern s32 obj_cmp_encoding(s32 a, s32 b);

/* Orders two distinguished names by entry count, then by each entry's value and set, then by
   each entry's object; returns 0 when they are equal. */
s32 x509_name_cmp(Obj *name_a, Obj *name_b) {
    s32 i;
    s32 diff;
    Item *entry_a;
    Item *entry_b;

    if (name_a->list->count != name_b->list->count) {
        return name_a->list->count - name_b->list->count;
    }
    for (i = name_a->list->count - 1; i >= 0; i--) {
        entry_a = name_a->list->items[i];
        entry_b = name_b->list->items[i];
        diff = entry_a->key->len - entry_b->key->len;
        if (diff != 0) {
            return diff;
        }
        diff = libc_memcmp(entry_a->key->data, entry_b->key->data, entry_a->key->len);
        if (diff != 0) {
            return diff;
        }
        diff = entry_a->val - entry_b->val;
        if (diff != 0) {
            return diff;
        }
    }
    for (i = name_a->list->count - 1; i >= 0; i--) {
        entry_a = name_a->list->items[i];
        entry_b = name_b->list->items[i];
        diff = obj_cmp_encoding(entry_a->sub, entry_b->sub);
        if (diff != 0) {
            return diff;
        }
    }
    return 0;
}
