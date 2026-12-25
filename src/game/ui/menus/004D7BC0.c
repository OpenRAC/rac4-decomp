#include "common.h"
#include "names/game.h"

typedef struct {
    u32 kind;
    s32 value;
    s32 icon;
} Item;

typedef struct {
    s32 pad0;
    s32 flags;
    u8 pad8[0x4B4];
    u8 list[0x6C];
} View;

extern s32 gui_context_current(void);
extern void func_004D7D40(void);
extern void func_004D7EE0(void);
extern s32 func_004D8058(void);
extern void func_004A1170(void *);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, Item *, s32);
extern void text_format_signed_number(char *, s32, s32);

extern View D_0031E898[];
extern Item D_0031FD38[];
extern Item D_0031FDBC;
extern Item D_0031FF90[];
extern char D_00320030[][15];

s32 D_0021FC14 = 0;
u8 D_0021FC10 = 0;
char D_00221AF8[8] = {0};

/* Selects a numbered row, if n is one. */
static __inline__ void choose(void *l, s32 n) { if (n < 11) { D_0021FC10 = 1; ui_list_set_selected(l, n); } }

/* Appends a row to the menu. */
static __inline__ void add(void *l, Item *i) { ui_list_insert_row(l, i, -1); }

/* Fills the player's menu with its eleven numbered rows and a last row for the current choice. */
void func_004D7BC0(void) {
    View *view = &D_0031E898[gui_context_current()];
    void *list;
    Item *row;
    s32 i;

    func_004D7D40();
    func_004D7EE0();
    list = view->list;
    D_0021FC14 = func_004D8058();
    func_004A1170(list);
    for (i = 0; i < 11; i++) {
        ui_list_insert_row(view->list, &D_0031FD38[i], -1);
        D_0031FD38[i].kind = D_0031FF90[i].kind;
        D_0031FD38[i].icon = D_0031FF90[i].icon;
        text_format_signed_number(D_00320030[i], D_0031FF90[i].value, 0);
        D_0031FD38[i].value = (s32)D_00320030[i];
    }
    /* FAKEMATCH: this first value of row is not used. The disc loads the size of a row (li $s2, 12) before the test in choose() and
     * keeps it for the reads of D_0031FF90 behind the last call: cse joins equal constants across a skipped block, so an index into a table
     * of such rows has to stand in front of the test; the index itself is dead and goes away. */
    row = &D_0031FD38[D_0021FC14];
    choose(view->list, D_0021FC14);
    row = &D_0031FDBC;
    add(view->list, row);
    text_format_signed_number(D_00221AF8, D_0031FF90[D_0021FC14].value, 0);
    row->value = (s32)D_00221AF8;
    view->flags &= ~1;
    row->kind = D_0031FF90[D_0021FC14].kind;
    row->icon = D_0031FF90[D_0021FC14].icon;
}
