#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern void func_005C17B0(void *, void *, s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern f32 gui_element_get_width_level(s32 handle);
extern void text_copy_truncated(char *out, const char *text, s32 preserve, f32 scale, f32 width, f32 fraction);
extern s32 mp_clan_request_members(u8 *arg0);
extern u8 mp_clan_empty_label[];
extern u8 *mp_session;

typedef struct MpWidget MpWidget;

typedef struct {
    u8 pad00[0x24];
    s32 (*notify_state)(MpWidget *, s32, s32);
    u8 pad28[0x58];
    void (*set_lines)(MpWidget *, s32, char **);
    u8 pad84[0x20];
    void (*set_cursor)(MpWidget *, s32);
    s32 (*get_cursor)(MpWidget *);
    u8 padAC[0x74];
    f32 (*get_text_scale)(MpWidget *);
} MpWidgetVtable;

struct MpWidget {
    u8 pad00[0x58];
    MpWidgetVtable *vtable;
};

typedef struct {
    u8 pad00[0x1C];
    s32 player_id;
    char name[1];
} ClanMember;

typedef struct {
    s32 f0;
    s32 count;
    ClanMember **member_entries;
} ClanMemberList;

typedef struct {
    u8 pad00[0x34];
    s32 player_id;
    u8 pad38[0x398];
    u8 is_valid;
    u8 pad3D1[3];
    s32 list_index;
    u8 f3D8;
    u8 pad3D9[7];
    s32 revision;
    u8 pad3E4[4];
    ClanMemberList lists[1];
} ClanState;

typedef struct {
    u8 pad00[0xBC];
    MpWidget *member_list;
    u8 padC0[0x180];
    s32 widget_id_base;
    u8 pad244[0x30];
    u8 refresh_pending;
    u8 pad275[3];
    s32 shown_revision;
    s32 member_count;
    s32 member_ids[0x40];
} MpClanScreen;

/* Rebuild the menu list from the current category when the selection counter changes. */
void mp_clan_screen_refresh_members(MpClanScreen *arg0) {
    char *strings[0x40];
    ClanState *st = *(ClanState **)(mp_session + 0x3C);
    ClanMemberList *cat = NULL;

    if (st->is_valid && st->list_index >= 0) {
        cat = &st->lists[st->list_index];
    }
    if (arg0->refresh_pending && !st->f3D8) {
        arg0->shown_revision = st->revision;
        mp_clan_request_members((u8 *)st);
        arg0->refresh_pending = 0;
    }
    if (cat != NULL && st->revision != arg0->shown_revision) {
        s32 prev = -1;
        s32 n;
        s32 sel;
        s32 i;

        arg0->shown_revision = st->revision;
        {
            s32 v = cat->count;
            s32 max = v;
            if (v > 0x40) {
                max = 0x40;
            }
            arg0->member_count = max;
        }
        {
            s32 cur = arg0->member_list->vtable->get_cursor(arg0->member_list);
            if (cur != -1) {
                prev = arg0->member_ids[cur];
            }
        }
        n = 1;
        arg0->member_ids[0] = st->player_id;
        sel = 0;
        for (i = 0; i < arg0->member_count; i++) {
            ClanMember *item = cat->member_entries[i];
            if (item->player_id == arg0->member_ids[0]) {
                strings[0] = item->name;
            } else {
                strings[n] = item->name;
                arg0->member_ids[n] = item->player_id;
                n++;
            }
            if (prev == item->player_id) {
                sel = n;
            }
        }
        if (arg0->member_count > 0) {
            {
                char buf[0x40][0x50];
                s32 j;
                for (j = 0; j < arg0->member_count;) {
                    s32 len = libc_strlen((u8 *)strings[j]);
                    func_005C17B0(buf[j], strings[j], len);
                    text_copy_truncated(strings[j], buf[j], 0, arg0->member_list->vtable->get_text_scale(arg0->member_list),
                                      gui_element_get_width_level(arg0->widget_id_base | 0x24), 0.95f);
                    j++;
                }
            }
            arg0->member_list->vtable->notify_state(arg0->member_list, 4, 0);
            arg0->member_list->vtable->set_lines(arg0->member_list, arg0->member_count, strings);
            arg0->member_list->vtable->set_cursor(arg0->member_list, sel);
        } else {
            char *items[2] = { (char *)mp_clan_empty_label, (char *)func_L00_005C9F50(0x101B) };
            MpWidget *obj = arg0->member_list;
            obj->vtable->notify_state(obj, 3, 0);
            arg0->member_list->vtable->set_lines(arg0->member_list, 2, items);
            arg0->member_list->vtable->set_cursor(arg0->member_list, sel);
        }
    }
}
