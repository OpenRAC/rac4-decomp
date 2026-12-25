#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void func_0015B670(char *arg0);
extern s32 func_005C17B0(void *, void *, s32);
extern s32 func_0070C410(s32);
extern void func_0070C990(void *, void *);
extern int *func_L00_0070C368(int *arg0);
extern void func_L00_0070C3E0(int *arg0, int arg1);
extern s32 func_L00_0070C538(s32 *a0, s32 a1);
extern void func_L00_0070C8C0(s32 object, s32 source);
extern s32 func_L00_00764330(s32);
extern s32 func_L00_00764B80(s32);
extern u8 *func_L00_0076F548(u8 *arg0, s32 arg1);
extern u8 D_00221620[];
extern s32 mp_session;
extern u8 D_172160[];
extern char D_1722FC[];
extern s32 match_setup;

typedef struct { u8 b[0x1A0]; } Blk1A0;

/* Refreshes the lobby's game info from the host's game settings: map, mode, the team and option
   flags and the game name. Blanks the three texts when the settings are not available. */
void func_L00_0075BD20(u8 *page) {
    u8 settings[0x470];
    char game_name[0x10];
    char display_name[0x20];
    s32 have_settings;
    s32 len;
    s32 v;
    u8 *obj;
    u8 *p;
    u8 *o;
    u8 *s0v;

    if (page[0x261] != 0 || match_setup != 0) {
        have_settings = 0;
        func_L00_0070C368((int *)settings);
        if (D_172160[0x250] == 0) {
            page[0x261] = 1;
            obj = func_L00_0076F548(*(u8 **)(mp_session + 0x48), *(s32 *)(D_172160 + 0x124));
            if (obj != NULL && *(s32 *)(obj + 0x18) == 0) {
                *(Blk1A0 *)(D_172160 + 0x2E0) = *(Blk1A0 *)obj;
                if (D_172160[0x250] == 0) {
                    func_0015B670((char *)(D_172160 + 0x2E0));
                }
                have_settings = 1;
                libc_strncpy(game_name, (char *)(obj + 0x134), 0x10);
                game_name[0xF] = 0;
                func_L00_0070C8C0((s32)settings, (s32)obj);
            }
            page[0x261] = 0;
        } else {
            func_0070C990(settings, D_172160 + 0x490);
            have_settings = 1;
            libc_strncpy(game_name, (char *)(D_172160 + 0x498), 0x10);
            game_name[0xF] = 0;
        }
        if (have_settings != 0) {
            v = func_L00_0070C538((s32 *)settings, func_0070C410(3));
            s0v = *(u8 **)(*(u8 **)(page + 0xBC) + 0x58);
            (*(void (**)(u8 *, s32))(s0v + 0xE8))(*(u8 **)(page + 0xBC), func_L00_00764330(v));
            v = func_L00_0070C538((s32 *)settings, func_0070C410(5));
            *(s32 *)(page + 0x264) = v;
            s0v = *(u8 **)(*(u8 **)(page + 0xC0) + 0x58);
            (*(void (**)(u8 *, s32))(s0v + 0xE8))(*(u8 **)(page + 0xC0), func_L00_00764B80(v));
            page[0x298] = (func_L00_0070C538((s32 *)settings, func_0070C410(0x3A)) == 1);
            if (page[0x298] != 0 && *(u8 *)(*(u8 **)(mp_session + 0x3C) + 0x30) != 0) {
                page[0x299] = 1;
            }
            if (func_L00_0070C538((s32 *)settings, func_0070C410(0x36)) != 0) {
                page[0x263] = 1;
            }
            len = libc_strlen((u8 *)game_name);
            p = (u8 *)game_name + (len - 1);
            while ((u32)game_name < (u32)p && *p == 0x20) {
                p--;
            }
            p[1] = 0;
            len = libc_strlen((u8 *)game_name);
            func_005C17B0(display_name, game_name, len);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(*(u8 **)(page + 0xB8) + 0x58) + 0xE8))(*(u8 **)(page + 0xB8), (u8 *)display_name);
            libc_strcpy(D_1722FC, game_name);
            page[0x262] = 1;
        } else {
            o = *(u8 **)(page + 0xB8);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, D_00221620);
            o = *(u8 **)(page + 0xBC);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, D_00221620);
            o = *(u8 **)(page + 0xC0);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, D_00221620);
        }
        func_L00_0070C3E0((int *)settings, 2);
    }
}
