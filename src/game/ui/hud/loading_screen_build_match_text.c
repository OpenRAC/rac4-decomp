#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct LoadingScreenMatchText {
    char headings[2][32];
    char lines[14][32];
    s32 line_count;
} LoadingScreenMatchText;

typedef struct MatchSetup {
    u8 _p0[0x1A6];
    u8 f1A6;
    u8 _p1A7[2];
    u8 game_mode;
} MatchSetup;

typedef struct MatchRules {
    u8 _p0[0x18];
    s8 f18;
    u8 _p19[6];
    s8 f1F;
    s8 f20;
    s8 f21;
    u8 _p22[0xD];
    s8 f2F;
    s8 f30;
} MatchRules;

extern LoadingScreenMatchText loading_screen_match_text;
extern char loading_screen_rule_value_texts[][32];
extern MatchSetup *match_setup;
extern MatchRules local_match_rules;
extern char loading_screen_number_format[];
extern char loading_match_time_format[];
char loading_screen_setup_number_text[8] = { 0 };
char loading_screen_rule_number_text[8] = { 0 };

extern const char *text_get(s32 id);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 unlock_bit_is_set(u32 index);

/* Copy a string into line i of the settings value table. */
static inline void set_value(s32 i, const char *str) {
    libc_strcpy(loading_screen_rule_value_texts[i], str);
}

/* Fill the two text tables with the localised strings of the current settings. */
void loading_screen_build_match_text(void) {
    const char *off;
    const char *on;
    const char *str;
    s32 n = 2;

    libc_strcpy(loading_screen_match_text.headings[0], text_get(0x116D));
    libc_strcpy(loading_screen_match_text.headings[1], text_get(0xF41));
    libc_strcpy(loading_screen_match_text.lines[0], text_get(0x2EA3));
    libc_strcpy(loading_screen_match_text.lines[1], text_get(0x1005));
    if (match_setup->game_mode != 0) {
        libc_strcpy(loading_screen_match_text.lines[n++], text_get(0xF51));
    }
    libc_strcpy(loading_screen_match_text.lines[n++], text_get(0x2EC5));
    libc_strcpy(loading_screen_match_text.lines[n++], text_get(0x3486));
    libc_strcpy(loading_screen_match_text.lines[n++], text_get(0x341F));
    libc_strcpy(loading_screen_match_text.lines[n++], text_get(0x3420));
    loading_screen_match_text.line_count = n;

    n = 0;
    off = text_get(0xF3F);
    on = text_get(0xF3E);
    switch (match_setup->game_mode) {
    case 0:
        str = text_get(0x2EA1);
        break;
    case 1:
        str = text_get(0x23F3);
        break;
    case 2:
        str = text_get(0xF31);
        break;
    case 3:
        str = text_get(0x2EC7);
        break;
    case 4:
        str = text_get(0x2EC8);
        break;
    default:
        str = off;
        break;
    }
    libc_strcpy(loading_screen_rule_value_texts[n++], str);
    libc_sprintf((s8 *)loading_screen_setup_number_text, (s8 *)loading_screen_number_format, match_setup->f1A6);
    libc_strcpy(loading_screen_rule_value_texts[n++], loading_screen_setup_number_text);
    if (match_setup->game_mode != 0) {
        if (local_match_rules.f18 != 0) {
            libc_sprintf((s8 *)loading_screen_rule_number_text, (s8 *)loading_match_time_format, local_match_rules.f18);
            libc_strcpy(loading_screen_rule_value_texts[n++], loading_screen_rule_number_text);
        } else {
            libc_strcpy(loading_screen_rule_value_texts[n++], text_get(0x1328));
        }
    }
    if (local_match_rules.f30 != 0) {
        str = text_get(0x311A);
    } else {
        str = local_match_rules.f2F > 0 ? on : off;
    }
    libc_strcpy(loading_screen_rule_value_texts[n++], str);
    set_value(n, local_match_rules.f1F != 0 ? text_get(0x3487)
               : unlock_bit_is_set(0x11) ? text_get(0xF2C)
               : text_get(0x3488));
    n++;
    libc_strcpy(loading_screen_rule_value_texts[n++], local_match_rules.f21 <= 0 ? off : on);
    libc_strcpy(loading_screen_rule_value_texts[n], local_match_rules.f20 <= 0 ? off : on);
}
