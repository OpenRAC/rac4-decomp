/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern void web_page_open_address(void *, s8 *, s32);
extern s32 func_01EEE39C(void);
extern void ui_table_get_selected_cell(void *, void *);
extern s8 ui_table_link_anchor_mark[];
extern s8 ui_table_link_empty_argument[];

typedef struct {
    char pad0[0xD0];
    void *arr;
    char pad1[0xE8 - 0xD4];
    s32 idx;
} Obj0;

typedef struct {
    char pad0[0x5B10];
    s32 state;
} Obj1;

typedef struct {
    char pad0[4];
    s8 *link;
    char pad1[8];
    s32 f10;
} Ent;

typedef struct {
    char pad0[4];
    s8 *link;
} Arr;

typedef struct {
    char pad0[0xC];
    void (*fC)(void *, s32, s8 *);
} Vtbl;

typedef struct {
    Vtbl *vt;
} Base;

/* Looks up the action string of the selected entry and, when it differs from the string at
   `ui_table_link_anchor_mark`, runs it with `web_page_open_address`. */
void ui_table_follow_selected_link(Obj0 *self, Obj1 *state)
{
    void *local;

    if (state->state == 0) {
        ui_table_get_selected_cell(self, &local);
        if (local != 0) {
            if (((Ent *)local)->link != 0) {
                if (libc_strcmp(((Ent *)local)->link, ui_table_link_anchor_mark) != 0) {
                    Base *t = (Base *)func_01EEE39C();
                    void *vt = t->vt;
                    vt = *(void **)((char *)vt + 0xC);
                    ((void (*)(void *, s32, s8 *))vt)(t, 1, ui_table_link_empty_argument);
                    web_page_open_address(state, ((Ent *)local)->link, ((Ent *)local)->f10);
                }
            }
        } else {
            Arr *base = (Arr *)((self->idx << 5) + (s32)self->arr);
            if (base->link != 0) {
                if (libc_strcmp(base->link, ui_table_link_anchor_mark) != 0) {
                    Base *t = (Base *)func_01EEE39C();
                    void *vt = t->vt;
                    vt = *(void **)((char *)vt + 0xC);
                    ((void (*)(void *, s32, s8 *))vt)(t, 1, ui_table_link_empty_argument);
                    web_page_open_address(state, ((Arr *)((self->idx << 5) + (s32)self->arr))->link, 0);
                }
            }
        }
    }
}
