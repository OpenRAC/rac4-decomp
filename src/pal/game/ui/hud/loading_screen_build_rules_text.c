#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 pad4[6];
    s8 fA;
    s8 padB[0xE];
    s8 f19;
    s8 f1A;
    s8 f1B;
    s8 pad1C;
    s8 f1D;
    s8 f1E;
    s8 pad1F[3];
    s8 f22;
    s8 f23;
    s8 f24;
    s8 pad25;
    s8 f26;
    s8 pad27[2];
    s8 f29;
    s8 f2A;
    s8 pad2B;
    u8 f2C;
    s8 f2D;
    s8 f2E;
    s8 pad2F[4];
    s8 f33;
    s8 f34;
    s8 f35;
    s8 pad36;
    s8 f37;
    s8 pad38;
    s8 f39;
    s8 f3A;
} MatchRules;

typedef struct {
    s32 f0;
    char left[6][32];
    char right[6][32];
    s32 count;
} LoadingScreenRulesText;

extern u8 *D_L00_0021E070;
extern MatchRules local_match_rules;
extern LoadingScreenRulesText loading_screen_rule_columns;
extern char loading_screen_number_format[];

char D_00222188__pal[8] = { 0 };
char loading_screen_node_limit_text[8] = { 0 };
char D_00222198__pal[8] = { 0 };
char D_002221A0__pal[8] = { 0 };
char loading_screen_capture_limit_text[8] = { 0 };
char loading_screen_kill_limit_text[8] = { 0 };
char loading_screen_hill_time_limit_text[8] = { 0 };
char D_002221C0__pal[8] = { 0 };
char loading_screen_last_page_kill_limit_text[8] = { 0 };

extern const char *text_get(s32 id);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_sprintf(s8 *, s8 *, ...);

/* Fill the two text columns of the settings menu for the current mode. */
void loading_screen_build_rules_text(void)
{
    s32 n = 0;
    s32 on;
    const char *text;
    const char *name;
    char buf[16];

    switch (D_L00_0021E070[0x1A9]) {
    case 0:
        if (local_match_rules.fA == 0) {
            libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3421));
        }
        if (local_match_rules.f23 == 0 && local_match_rules.fA == 0) {
            libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EE2));
        }
        if (local_match_rules.fA == 0) {
            libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EA4));
        }
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EA5));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x311D));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3120));
        n = 0;
        if (local_match_rules.fA == 0) {
            libc_sprintf(D_00222188__pal, loading_screen_number_format, local_match_rules.f29);
            libc_strcpy(loading_screen_rule_columns.right[n++], D_00222188__pal);
        }
        if (local_match_rules.f23 == 0 && local_match_rules.fA == 0) {
            libc_sprintf(loading_screen_node_limit_text, loading_screen_number_format, local_match_rules.f1B * 10);
            libc_strcpy(loading_screen_rule_columns.right[n++], loading_screen_node_limit_text);
        }
        if (local_match_rules.fA == 0) {
            libc_sprintf(D_00222198__pal, loading_screen_number_format, local_match_rules.f26);
            libc_strcpy(loading_screen_rule_columns.right[n++], D_00222198__pal);
        }
        libc_sprintf(D_002221A0__pal, loading_screen_number_format, local_match_rules.f24);
        libc_strcpy(loading_screen_rule_columns.right[n++], D_002221A0__pal);
        text = text_get(local_match_rules.f2A > 0 ? 0x311B : 0x311C);
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        if (local_match_rules.f23 != 0) {
            text = text_get(0x311E);
        } else if (local_match_rules.fA != 0) {
            text = text_get(0x311F);
        } else {
            text = text_get(0x1328);
        }
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        loading_screen_rule_columns.count = n;
        break;
    case 1:
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC1));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC2));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC3));
        on = 0;
        if (local_match_rules.f2 > 0 || local_match_rules.f0 > 0 || local_match_rules.f1 > 0 || local_match_rules.f3 > 0) {
            on = 1;
        }
        if (on) {
            libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3121));
        }
        n = 0;
        if (local_match_rules.f1A > 0) {
            libc_sprintf(loading_screen_capture_limit_text, loading_screen_number_format, local_match_rules.f1A);
            libc_strcpy(loading_screen_rule_columns.right[n++], loading_screen_capture_limit_text);
        } else {
            libc_strcpy(loading_screen_rule_columns.right[n++], text_get(0x1328));
        }
        text = text_get(local_match_rules.f37 > 0 ? 0xF3F : 0xF3E);
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        text = text_get(local_match_rules.f39 > 0 ? 0xF3E : 0xF3F);
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        if (on) {
            text = text_get(local_match_rules.f3A != 0 ? 0xF3E : 0xF3F);
            libc_strcpy(loading_screen_rule_columns.right[n++], text);
        }
        loading_screen_rule_columns.count = n;
        break;
    case 2:
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC4));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3512));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC6));
        n = 0;
        if (local_match_rules.f19 > 0 && local_match_rules.f1E == 0) {
            libc_sprintf(loading_screen_kill_limit_text, loading_screen_number_format, local_match_rules.f19);
            libc_strcpy(loading_screen_rule_columns.right[n++], loading_screen_kill_limit_text);
        } else {
            libc_strcpy(loading_screen_rule_columns.right[n++], text_get(0x1328));
        }
        libc_strcpy(loading_screen_rule_columns.right[n++], text_get(local_match_rules.f1E != 0 ? 0xF3E : 0xF3F));
        libc_strcpy(loading_screen_rule_columns.right[n++], text_get(local_match_rules.f22 != 0 ? 0xF3E : 0xF3F));
        loading_screen_rule_columns.count = n;
        break;
    case 3:
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC9));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2ECA));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC6));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3122));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3123));
        n = 0;
        if (local_match_rules.f1D > 0) {
            libc_sprintf(loading_screen_hill_time_limit_text, loading_screen_number_format, local_match_rules.f1D * 30);
            libc_strcpy(loading_screen_rule_columns.right[n++], loading_screen_hill_time_limit_text);
        } else {
            libc_strcpy(loading_screen_rule_columns.right[n++], text_get(0x1328));
        }
        libc_sprintf(D_002221C0__pal, loading_screen_number_format, local_match_rules.f2C);
        libc_strcpy(loading_screen_rule_columns.right[n++], D_002221C0__pal);
        text = text_get(local_match_rules.f22 > 0 ? 0xF3E : 0xF3F);
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        text = text_get(local_match_rules.f2D > 0 ? 0xF3E : 0xF3F);
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        if (local_match_rules.f2E > 0) {
            libc_sprintf(buf, loading_screen_number_format, local_match_rules.f2E);
            libc_strcpy(loading_screen_rule_columns.right[n++], buf);
        } else {
            libc_strcpy(loading_screen_rule_columns.right[n++], text_get(0xF3F));
        }
        loading_screen_rule_columns.count = n;
        break;
    case 4:
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2EC4));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x2ECB));
        libc_strcpy(loading_screen_rule_columns.left[n++], text_get(0x3519));
        n = 0;
        if (local_match_rules.f19 > 0) {
            libc_sprintf(loading_screen_last_page_kill_limit_text, loading_screen_number_format, local_match_rules.f19);
            libc_strcpy(loading_screen_rule_columns.right[n++], loading_screen_last_page_kill_limit_text);
        } else {
            libc_strcpy(loading_screen_rule_columns.right[n++], text_get(0x1328));
        }
        if (local_match_rules.f34 != 0) {
            if (local_match_rules.f35 != 0) {
                name = text_get(0x3517);
            } else {
                name = text_get(0x3518);
            }
        } else {
            name = text_get(0x3487);
        }
        libc_strcpy(loading_screen_rule_columns.right[n++], name);
        switch (local_match_rules.f33) {
        case 0:
            text = text_get(0xF3F);
            break;
        case 2:
            text = text_get(0x3513);
            break;
        case 4:
            text = text_get(0xF2C);
            break;
        case 6:
            text = text_get(0x3514);
            break;
        default:
            text = text_get(0xF3F);
            break;
        }
        libc_strcpy(loading_screen_rule_columns.right[n++], text);
        loading_screen_rule_columns.count = n;
        break;
    default:
        loading_screen_rule_columns.count = n;
        break;
    }
}
