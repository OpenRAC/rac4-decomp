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
    s32 moby_class;
    s32 count;
    s32 is_listed;
} KillKindCount;

typedef struct {
    s32 kind;
    s32 count;
} Pair;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad8[0x4BC - 8];
    u8 list[0x528 - 0x4BC];
} ResultsMenuPage;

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
} MatchStats;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x11];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
} PlayerProgress;

typedef struct {
    s32 f0;
    s32 f4;
} WinLossRecord;

extern s32 gui_context_current(void);
extern void ui_list_clear_rows(void *);
extern void text_format_signed_number(char *, s32, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern const char *text_get(s32);
extern s32 challenge_completed_count(void);
extern s32 mission_points_earned(void);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 results_count_listed_completions(void);
extern s32 results_count_four_listed_completions(void);
extern s32 mission_points_total(void);
extern void kill_counts_merge(KillKindCount *, s32, s32, s32);
extern const char *results_kill_label(s32);
extern ResultsMenuPage results_menus[];
extern Row results_menu_rows[];
extern PlayerProgress player_progress;
extern Pair moby_class_counts[];
extern WinLossRecord match_win_loss_record[];
extern const char results_menu_ratio_format[];
extern MatchStats hero_stats[];
extern s32 is_online_game[1];
extern s32 D_0021EDD8;
extern char results_menu_points_text[0x18];
extern char results_menu_challenges_completed_text[0x18];
extern char results_menu_win_loss_text[0x18];
extern char results_menu_listed_completions_text[0x18];
extern char results_menu_four_listed_completions_text[0x18];
extern char results_menu_kind_completions_total_text[0x18];
extern char results_menu_mission_points_earned_text[0x18];
extern char results_menu_mission_points_total_text[0x18];
extern char results_menu_mission_points_ratio_text[0x18];
extern char results_menu_class_count_texts[][0x14];
char D_00221A18[0x10] = {0};
char D_00221A28[0x10] = {0};
char results_total_text_22fb[0x10] = {0};
char results_total_text_22fc[0x10] = {0};
char results_total_text_22f8[0x10] = {0};
char results_total_text_22f7[0x10] = {0};
char results_total_text_22fd[0x10] = {0};
char results_total_text_22f9[0x10] = {0};
char results_total_text_25b7[0x10] = {0};
char results_total_text_25b6[0x10] = {0};
char results_total_text_22fa[0x10] = {0};
char results_total_text_25bc[0x10] = {0};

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
    func_004A1440(page->list, row, -1);                       \
    row->label = func_0045E038(id);                           \
    row->value = text;

/* Builds the page of a player's results: scores, kills by kind, and numbers of the match. */
void results_menu_fill_list(void) {
    KillKindCount kinds[30];
    s32 count = 0;
    ResultsMenuPage *page = &results_menus[gui_context_current()];
    s32 n = 0;
    s32 i;
    Row *row;

    ui_list_clear_rows(page->list);
    text_format_signed_number(results_menu_points_text, player_progress.fC, 0);
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    row->label = text_get(0x31D7);
    row->value = results_menu_points_text;
    text_format_signed_number(results_menu_challenges_completed_text, challenge_completed_count(), 0);
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    row->label = text_get(0x31D8);
    row->value = results_menu_challenges_completed_text;
    {
        s32 most = match_win_loss_record[0].f4;

        text_format_signed_number(D_00221A18, match_win_loss_record[0].f0, 0);
        text_format_signed_number(D_00221A28, most, 0);
    }
    libc_sprintf(results_menu_win_loss_text, results_menu_ratio_format, D_00221A18, D_00221A28);
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    row->label = text_get(0x31D9);
    row->value = results_menu_win_loss_text;
    text_format_signed_number(results_menu_listed_completions_text, results_count_listed_completions(), 0);
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    row->label = text_get(0x320A);
    row->value = results_menu_listed_completions_text;
    text_format_signed_number(results_menu_four_listed_completions_text, results_count_four_listed_completions(), 0);
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    row->label = text_get(0x31DA);
    row->value = results_menu_four_listed_completions_text;
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    text_format_signed_number(results_menu_kind_completions_total_text, player_progress.f25 + player_progress.f22 + player_progress.f23 + player_progress.f21 + player_progress.f24, 0);
    row->label = text_get(0x320B);
    row->value = results_menu_kind_completions_total_text;
    row = &results_menu_rows[count++];
    ui_list_insert_row(page->list, row, -1);
    text_format_signed_number(results_menu_mission_points_earned_text, mission_points_earned(), 0);
    text_format_signed_number(results_menu_mission_points_total_text, mission_points_total(), 0);
    libc_sprintf(results_menu_mission_points_ratio_text, results_menu_ratio_format, results_menu_mission_points_earned_text, results_menu_mission_points_total_text);
    row->label = text_get(0x3266);
    row->value = results_menu_mission_points_ratio_text;
    for (i = 0; moby_class_counts[i].kind != -1; i++) {
        kinds[i].moby_class = moby_class_counts[i].kind;
        kinds[i].count = moby_class_counts[i].count;
        if (kinds[i].moby_class != 0x26E1) {
            kinds[i].is_listed = 1;
        } else {
            kinds[i].is_listed = 0;
        }
        n++;
    }
    kill_counts_merge(kinds, 0x2758, 0x2051, n);
    kill_counts_merge(kinds, 0x2473, 0x242C, n);
    for (i = 0; i < n; i++) {
        if (kinds[i].is_listed != 0) {
            row = &results_menu_rows[count++];
            ui_list_insert_row(page->list, row, -1);
            row->label = results_kill_label(kinds[i].moby_class);
            text_format_signed_number(results_menu_class_count_texts[i], kinds[i].count, 0);
            row->value = results_menu_class_count_texts[i];
        }
    }
    ADD_TOTAL(fBC, results_total_text_22fb, 0x22FB)
    ADD_TOTAL(fC0, results_total_text_22fc, 0x22FC)
    ADD_TOTAL(fD0, results_total_text_22f8, 0x22F8)
    ADD_TOTAL(fC4, results_total_text_22f7, 0x22F7)
    ADD_TOTAL(fC8, results_total_text_22fd, 0x22FD)
    ADD_TOTAL(fCC, results_total_text_22f9, 0x22F9)
    ADD_TOTAL(fD4, results_total_text_25b7, 0x25B7)
    ADD_TOTAL(fD8, results_total_text_25b6, 0x25B6)
    ADD_TOTAL(fF0, results_total_text_22fa, 0x22FA)
    ADD_TOTAL(fDC, results_total_text_25bc, 0x25BC)
    page->flags = (page->flags | 2) & ~1;
}
