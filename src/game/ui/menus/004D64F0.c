/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* A line of the page: its text, its number as text. */
typedef struct {
    const char *label;
    char *value;
    s32 f8;
} Row;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Kind;

typedef struct {
    s32 kind;
    s32 count;
} Pair;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x4BC - 8];
    u8 f4BC[0x528 - 0x4BC];
} Page;

typedef struct {
    u8 pad0[0xBC];
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    u8 padE0[0x10];
    s32 fF0;
    u8 padF4[0x2A0 - 0xF4];
} Stats;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x11];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
} Save;

typedef struct {
    s32 f0;
    s32 f4;
} Score;

extern s32 gui_context_current(void);
extern void func_004A1170(void *);
extern void text_format_signed_number(char *, s32, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern const char *text_get(s32);
extern s32 challenge_completed_count(void);
extern s32 func_004FC518(void);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_004D6EC0(void);
extern s32 func_004D6DD0(void);
extern s32 func_004D7240(void);
extern void func_004D6E48(Kind *, s32, s32, s32);
extern const char *func_004D6F40(s32);
extern Page D_0031D100[];
extern Row D_0031E5A0[];
extern Save D_00171B40;
extern Pair moby_class_counts[];
extern Score D_0021DA90[];
extern const char D_0021FBD8[];
extern Stats hero_stats[];
extern s32 is_online_game[1];
extern s32 D_0021EDD8;
extern char D_0031CDD0[0x18];
extern char D_0031CDE8[0x18];
extern char D_0031CE00[0x18];
extern char D_0031CE18[0x18];
extern char D_0031CE30[0x18];
extern char D_0031CE48[0x18];
extern char D_0031CE60[0x18];
extern char D_0031CE78[0x18];
extern char D_0031CE90[0x18];
extern char D_0031CEA8[][0x14];
char D_00221A18[0x10] = {0};
char D_00221A28[0x10] = {0};
char D_00221A38[0x10] = {0};
char D_00221A48[0x10] = {0};
char D_00221A58[0x10] = {0};
char D_00221A68[0x10] = {0};
char D_00221A78[0x10] = {0};
char D_00221A88[0x10] = {0};
char D_00221A98[0x10] = {0};
char D_00221AA8[0x10] = {0};
char D_00221AB8[0x10] = {0};
char D_00221AC8[0x10] = {0};

/* A player's number, with the second player's added when two play. */
#define TOTAL(field)                                          \
    ({                                                        \
        s32 total_ = D_0020B480[0].field;                     \
        if (D_0021EDD4[0] == 0 && D_0021EDD8 == 1) {          \
            total_ += D_0020B480[1].field;                    \
        }                                                     \
        total_;                                               \
    })

#define ADD_TOTAL(field, text, id)                            \
    func_004979A8(text, TOTAL(field), 0);                     \
    row = &D_0031E5A0[count++];                               \
    func_004A1440(page->f4BC, row, -1);                       \
    row->label = func_0045E038(id);                           \
    row->value = text;

/* Builds the page of a player's results: scores, kills by kind, and numbers of the match. */
void func_004D64F0(void) {
    Kind kinds[30];
    s32 count = 0;
    Page *page = &D_0031D100[gui_context_current()];
    s32 n = 0;
    s32 i;
    Row *row;

    func_004A1170(page->f4BC);
    text_format_signed_number(D_0031CDD0, D_00171B40.fC, 0);
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    row->label = text_get(0x31D7);
    row->value = D_0031CDD0;
    text_format_signed_number(D_0031CDE8, challenge_completed_count(), 0);
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    row->label = text_get(0x31D8);
    row->value = D_0031CDE8;
    {
        s32 most = D_0021DA90[0].f4;

        text_format_signed_number(D_00221A18, D_0021DA90[0].f0, 0);
        text_format_signed_number(D_00221A28, most, 0);
    }
    libc_sprintf(D_0031CE00, D_0021FBD8, D_00221A18, D_00221A28);
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    row->label = text_get(0x31D9);
    row->value = D_0031CE00;
    text_format_signed_number(D_0031CE18, func_004D6EC0(), 0);
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    row->label = text_get(0x320A);
    row->value = D_0031CE18;
    text_format_signed_number(D_0031CE30, func_004D6DD0(), 0);
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    row->label = text_get(0x31DA);
    row->value = D_0031CE30;
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    text_format_signed_number(D_0031CE48, D_00171B40.f25 + D_00171B40.f22 + D_00171B40.f23 + D_00171B40.f21 + D_00171B40.f24, 0);
    row->label = text_get(0x320B);
    row->value = D_0031CE48;
    row = &D_0031E5A0[count++];
    ui_list_insert_row(page->f4BC, row, -1);
    text_format_signed_number(D_0031CE60, func_004FC518(), 0);
    text_format_signed_number(D_0031CE78, func_004D7240(), 0);
    libc_sprintf(D_0031CE90, D_0021FBD8, D_0031CE60, D_0031CE78);
    row->label = text_get(0x3266);
    row->value = D_0031CE90;
    for (i = 0; moby_class_counts[i].kind != -1; i++) {
        kinds[i].f0 = moby_class_counts[i].kind;
        kinds[i].f4 = moby_class_counts[i].count;
        if (kinds[i].f0 != 0x26E1) {
            kinds[i].f8 = 1;
        } else {
            kinds[i].f8 = 0;
        }
        n++;
    }
    func_004D6E48(kinds, 0x2758, 0x2051, n);
    func_004D6E48(kinds, 0x2473, 0x242C, n);
    for (i = 0; i < n; i++) {
        if (kinds[i].f8 != 0) {
            row = &D_0031E5A0[count++];
            ui_list_insert_row(page->f4BC, row, -1);
            row->label = func_004D6F40(kinds[i].f0);
            text_format_signed_number(D_0031CEA8[i], kinds[i].f4, 0);
            row->value = D_0031CEA8[i];
        }
    }
    ADD_TOTAL(fBC, D_00221A38, 0x22FB)
    ADD_TOTAL(fC0, D_00221A48, 0x22FC)
    ADD_TOTAL(fD0, D_00221A58, 0x22F8)
    ADD_TOTAL(fC4, D_00221A68, 0x22F7)
    ADD_TOTAL(fC8, D_00221A78, 0x22FD)
    ADD_TOTAL(fCC, D_00221A88, 0x22F9)
    ADD_TOTAL(fD4, D_00221A98, 0x25B7)
    ADD_TOTAL(fD8, D_00221AA8, 0x25B6)
    ADD_TOTAL(fF0, D_00221AB8, 0x22FA)
    ADD_TOTAL(fDC, D_00221AC8, 0x25BC)
    page->f4 = (page->f4 | 2) & ~1;
}
