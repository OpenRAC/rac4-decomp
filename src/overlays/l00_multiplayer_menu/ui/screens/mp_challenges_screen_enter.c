#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 id;
    s32 text;
} Pair;

typedef struct {
    Pair p[5];
} Tab;

extern u8 *mp_session;
extern void *libc_memset(void *, s32, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text_level(s32, s32);
extern void mp_screen_start_widgets(void *);
extern void mp_screen_setup_frame(void *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 mp_clan_refresh(u8 *, s32);


/* Enters the challenges screen: sets its frame and five element captions, the three list
   headings, resets the list counts and revisions, and asks for the data. */
void mp_challenges_screen_enter(u8 *screen) {
    s32 s0;
    s32 s1;
    s32 s2;
    u32 i;
    u8 *profile;

    mp_screen_setup_frame(screen, 0x2E, 0xFFFFFFFF);
    mp_screen_set_image(screen, 6, 1, 0x2B, 0x2A);
    mp_screen_set_image(screen, 7, 2, 3, 0xFFFFFFFF);
    {
        Tab tbl;
        Tab tmp;

        libc_memset(&tmp.p[0], 0, 8);
        tmp.p[0].id = 0x33;
        tmp.p[0].text = text_get(0xFCF);
        libc_memset(&tmp.p[1], 0, 8);
        tmp.p[1].id = 0x32;
        libc_memset(&tmp.p[2], 0, 8);
        tmp.p[2].id = 0x31;
        libc_memset(&tmp.p[3], 0, 8);
        tmp.p[3].id = 0x30;
        tmp.p[3].text = text_get(0x124);
        libc_memset(&tmp.p[4], 0, 8);
        tmp.p[4].id = 0x2F;
        tmp.p[4].text = text_get(0xCD5);
        tbl = tmp;
        for (i = 0; i < 5; i++) {
            gui_element_set_text_level(*(s32 *)(screen + 0x240) | tbl.p[i].id, tbl.p[i].text);
        }
    }
    mp_screen_start_widgets(screen);
    s0 = text_get(0x1011);
    ((void (*)(u8 *, s32, s32 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xB4)) + 0x58) + 0x80)))((*(u8 **)(screen + 0xB4)), 1, &s0);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xB4)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xB4)), 3, 0);
    s1 = text_get(0x1012);
    ((void (*)(u8 *, s32, s32 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xBC)) + 0x58) + 0x80)))((*(u8 **)(screen + 0xBC)), 1, &s1);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xBC)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xBC)), 3, 0);
    s2 = text_get(0x1013);
    ((void (*)(u8 *, s32, s32 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC4)) + 0x58) + 0x80)))((*(u8 **)(screen + 0xC4)), 1, &s2);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC4)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xC4)), 3, 0);
    ((void (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC8)) + 0x58) + 0xE4)))((*(u8 **)(screen + 0xC8)));
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC8)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xC8)), 1, 0);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xCC)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xCC)), 1, 0);
    screen[0x264] = 0;
    screen[0x265] = 0;
    *(s32 *)(screen + 0x268) = 0;
    *(s32 *)(screen + 0x260) = 0;
    screen[0x3B0] = 0;
    screen[0x3B1] = 0;
    *(s32 *)(screen + 0x3B4) = 0;
    *(s32 *)(screen + 0x3AC) = 0;
    screen[0x4FC] = 0;
    screen[0x4FD] = 0;
    *(s32 *)(screen + 0x500) = 0;
    *(s32 *)(screen + 0x4F8) = 0;
    profile = *(u8 **)(mp_session + 0x3C);
    mp_clan_refresh(profile, 0);
    if (profile[0x30] != 0) {
        ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC8)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xC8)), 3, 0);
        ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xCC)) + 0x58) + 0x20)))((*(u8 **)(screen + 0xCC)), 3, 0);
    }
    screen[0x264] = 1;
    screen[0x3B0] = 1;
    screen[0x4FC] = 1;
}
