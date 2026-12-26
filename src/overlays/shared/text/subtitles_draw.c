#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* C adapted from rac3-decomp func_U_00385E40 */
typedef struct { s16 start, end, text[7]; } SubtitleRecord;
typedef struct { u8 pad[0x74]; s32 time; u8 pad78[0x40]; u8 *subs; } ScriptedScene;
typedef struct { s32 w, h; } TextSize;
extern ScriptedScene scripted_scene[];
extern u8 game_settings_short[];
extern TextSize screen_info_short[];
extern void func_L00_005C09D8(s32, s32, u64, u8 *, s32);
extern void func_L00_005C0BE0(s32, s32, u64, u8 *, s32);
extern void func_L00_005C0CF0(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_005C0D38(u16 *, u64, u8 *, s32);
extern u32 libc_strlen(u8 *);
extern void func_L00_005B23D8(s32, s32, s32, s32, s32, s32);

/* Draws the subtitles active at the current time in the selected language: a text starting with
   '*' is drawn as a fading line without a panel, any other as a panel that fades in and out over
   8 ticks. */
void subtitles_draw(void) {
    SubtitleRecord *subtitles_end;
    SubtitleRecord *subtitle;
    s32 language;
    s32 line_y;
    s32 t, start_time, end_time;

    if (!scripted_scene[0].subs) return;
    language = 0;
    if (game_settings_short[0xBD] >= 2 && game_settings_short[0xBD] < 6) language = game_settings_short[0xBD] - 1;

    subtitles_end = (SubtitleRecord *)(scripted_scene[0].subs + ((SubtitleRecord *)scripted_scene[0].subs)->text[0]);
    subtitle = (SubtitleRecord *)scripted_scene[0].subs;
    line_y = 0xD0;
    for (; subtitle < subtitles_end; subtitle++) {
        start_time = subtitle->start;
        t = scripted_scene[0].time;
        if (t < start_time) continue;
        end_time = subtitle->end;
        if (end_time < t) continue;
        if (!game_settings_short[6] && scripted_scene[0].subs[subtitle->text[language]] != '*') continue;
        if (scripted_scene[0].subs[subtitle->text[language]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (scripted_scene[0].subs[subtitle->text[language] + 1] != '*') y = screen_info_short[0].h - 0xC8;
            else if (game_settings_short[0xB3]) y = 0x18;
            now = scripted_scene[0].time;
            if (subtitle->end - now < 0x12)
                alpha = (s32)(subtitle->end - (long)(now - 1)) << 27;
            else if (now - subtitle->start < 0x12)
                alpha = (s32)(now - (long)(subtitle->start - 1)) << 27;
            if ((scripted_scene[0].subs + subtitle->text[language])[1] != '*') {
                func_L00_005C09D8(0x100, line_y, alpha | 0xE0E0E0, (scripted_scene[0].subs + subtitle->text[language]) + 1, -1);
                line_y += 0x14;
            } else {
                func_L00_005C0BE0(0x20, y, alpha | 0xE0E0E0, (scripted_scene[0].subs + subtitle->text[language]) + 2, -1);
            }
        } else {
            u16 text_window[16];
            s32 fade = 0x80;
            s32 color, hh, hw, w, n;
            s32 ext = screen_info_short[0].h;
            n = game_settings_short[0xB3] ? ext - 0x36 : ext - 0x64;
            if (end_time - t < 8) fade = (s32)(end_time - (long)(t - 1)) << 4;
            else if (t - start_time < 8) fade = (s32)(t - (long)(start_time - 1)) << 4;
            func_L00_005C0CF0(text_window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100, n, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            func_L00_005C0D38(text_window, color, scripted_scene[0].subs + subtitle->text[language], -1);
            text_window[5] -= 4;
            hh = ((s16)text_window[7] >> 1) + 5;
            w = (s16)text_window[6] >> 1;
            hw = w + 10;
            if ((s16)text_window[5] + hh > screen_info_short[0].h - 0x14)
                text_window[5] = screen_info_short[0].h - (((s16)text_window[7] >> 1) + 0x19);
            text_window[9] &= ~4;
            if (libc_strlen(scripted_scene[0].subs + subtitle->text[language]) < 0x96) {
                func_L00_005B23D8((s16)text_window[5] - hh, (s16)text_window[5] + hh, 0x100 - hw, 0x100 + hw,
                              (fade >> 1) + (fade >> 2), 0x40404);
                func_L00_005C0D38(text_window, color, scripted_scene[0].subs + subtitle->text[language], -1);
            }
            return;
        }
    }
}
