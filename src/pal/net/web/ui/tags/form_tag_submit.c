/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"

#include "network_registration.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "core_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    NetworkStringPair entries[128];
    s32 count;
} TextPairList;

typedef struct {
    u8 pad00[0x3C];
    char *(*name)(void *);
    u8 pad40[0x10];
    char *(*value)(void *);
} Methods;

typedef struct {
    u8 pad00[0xB0];
    Methods *ops;
    union {
        char text[0x80];
        struct { s32 unused, active; } state;
        struct { u8 pad[0x34]; s32 fE8; } choice;
    } data;
    u8 pad134[0x50];
    s32 submit_as_encrypted;
    u8 pad188[8];
    s32 f190;
    u8 pad194[0x378];
    s32 f50C;
} Item;

typedef struct {
    Item *items[64];
    char name[128];
    s32 count;
} Group;

struct NetworkRegistry {
    u8 pad00[0xB4];
    s32 count, countB8, countBC, countC0, countC4, countC8, countCC;
    char path[512];
    s32 f2D0, f2D4, canceled, ready, f2E0;
    Group groups[64];
    Item *entriesB8[64], *entriesBC[64], *entriesC0[64];
    void *single;
    Item *entriesC4[64], *entriesC8[64], *entriesCC[64];
};

extern char str_form_tag_cpp[];
extern char str_unset[];
extern void *string_pair_list_init(TextPairList *);
extern void string_pair_list_destroy(void *, s32);
extern s32 func_01EFF2DC(void *, void *);
extern void string_pair_list_add(TextPairList *, char *, char *, s32);
extern s32 select_tag_get_current_value(void *);
extern s32 string_pair_list_count(void *);
extern s32 web_page_post_url(s32, char *, void *, s32, s32);

/* Collect the selected names and values before dispatching the current path. */
void form_tag_submit(void *registry, s32 destination)
{
    NetworkRegistry *r = registry;
    TextPairList fields, extra;
    s32 i = 0, j, count, flag;
    Item *item;

    string_pair_list_init(&fields);
    string_pair_list_init(&extra);
    if (!r->ready) {
        string_pair_list_destroy(&extra, 2);
        string_pair_list_destroy(&fields, 2);
        return;
    }
    if (i < r->count) do {
        if (!libc_strcmp(r->groups[i].name, str_unset))
            break;
        count = r->groups[i].count;
        for (j = 0; j < count; j++) {
            char *name, *value;
            item = r->groups[i].items[j];
            if (!item)
                assert_fail(str_form_tag_cpp, 0x218);
            if (item->data.state.active) {
                name = item->ops->name(item);
                value = (char *)item + 0x120;
                if (item->f190 && func_01EFF2DC(r, item))
                    string_pair_list_add(&extra, name, value, 0);
                else
                    string_pair_list_add(&fields, name, value, 0);
                break;
            }
        }
    } while (++i < r->count);
    for (i = 0; i < r->countB8; i++) {
        char *name, *value;
        item = r->entriesB8[i];
        if (!item)
            assert_fail(str_form_tag_cpp, 0x23e);
        if (!item->data.state.active)
            continue;
        name = item->ops->name(item);
        value = (char *)item + 0x120;
        if (item->f190 && func_01EFF2DC(r, item))
            string_pair_list_add(&extra, name, value, 0);
        else
            string_pair_list_add(&fields, name, value, 0);
    }
    for (i = 0; i < r->countBC; i++) {
        char *name, *value;
        item = r->entriesBC[i];
        if (!item)
            assert_fail(str_form_tag_cpp, 0x255);
        name = item->ops->name(item);
        value = item->ops->value(item);
        if (item->f50C && func_01EFF2DC(r, item))
            string_pair_list_add(&extra, name, value, 0);
        else
            string_pair_list_add(&fields, name, value, 0);
    }
    for (i = 0; i < r->countC0; i++) {
        char *name, *value;
        item = r->entriesC0[i];
        name = item->ops->name(item);
        value = item->ops->value(item);
        if (item->f50C && func_01EFF2DC(r, item))
            string_pair_list_add(&extra, name, value, 0);
        else
            string_pair_list_add(&fields, name, value, 0);
    }
    for (i = 0; i < r->countC4; i++) {
        char *name;
        item = r->entriesC4[i];
        name = item->ops->name(item);
        string_pair_list_add(&fields, name, item->data.text, 0);
    }
    for (i = 0; i < r->countC8; i++) {
        char *name, *value;
        item = r->entriesC8[i];
        name = item->ops->name(item);
        value = (char *)select_tag_get_current_value(item);
        if (item->data.choice.fE8 && func_01EFF2DC(r, item))
            string_pair_list_add(&extra, name, value, 0);
        else
            string_pair_list_add(&fields, name, value, 0);
    }
    for (i = 0; i < r->countCC; i++) {
        char *name, *value;
        item = r->entriesCC[i];
        name = item->ops->name(item);
        value = item->ops->value(item);
        if (item->submit_as_encrypted && func_01EFF2DC(r, item))
            string_pair_list_add(&extra, name, value, 0);
        else
            string_pair_list_add(&fields, name, value, 0);
    }
    for (i = 0; i < string_pair_list_count(&fields); i++) {
    }
    flag = r->f2D4 != 0;
    if (!r->canceled)
        web_page_post_url(destination, r->path, &fields, r->f2D0, flag);
    string_pair_list_destroy(&extra, 2);
    string_pair_list_destroy(&fields, 2);
}
