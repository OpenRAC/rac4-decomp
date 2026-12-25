#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_menu_heap_next = 0;
s32 mp_menu_heap_free = 0;

extern s32 func_15DB80(s32, s32);
extern char *func_L00_0071A3E8(s32);
extern char *func_L00_0071C1C8(s32);
extern char *func_L00_0071C830(s32);
extern char *func_L00_0071D278(s32);
extern char *func_L00_0071EF40(s32);
extern char *func_L00_00720720(s32);
extern char *func_L00_00721C10(s32);
extern char *func_L00_007225B8(s32);
extern char *func_L00_00723520(s32);
extern char *func_L00_00725AF8(s32);
extern char *func_L00_00727530(s32);
extern char *func_L00_00729830(s32);
extern char *create_game_menu_construct(s32);
extern char *func_L00_0072F888(s32);
extern char *func_L00_00730CF0(s32);
extern char *net_setup_menu_construct(s32);
extern char *game_list_menu_construct(s32);
extern char *func_L00_00736220(s32);
extern char *func_L00_007392F0(s32);
extern char *func_L00_0073AAB8(s32);
extern char *func_L00_0073DED8(s32);
extern char *func_L00_0073FD98(s32);
extern char *func_L00_00741AB0(s32);
extern char *func_L00_00744CE0(s32);
extern char *func_L00_00746898(s32);
extern char *func_L00_007484D8(s32);
extern char *func_L00_00748E40(s32);
extern char *func_L00_00749FB8(s32);
extern char *func_L00_0074A5B8(s32);
extern char *func_L00_0074C1A0(s32);
extern char *func_L00_0074F4A8(s32);
extern char *func_L00_00751C28(s32);
extern char *func_L00_00753C68(s32);
extern char *func_L00_00755F88(s32);
extern char *func_L00_007576A8(s32);
extern char *func_L00_0075D118(s32);
extern char *func_L00_0075F148(s32);
extern char *func_L00_007621C0(s32);
extern char *func_L00_00762A48(s32);
extern char *mp_two_list_screen_construct(s32);

/* Allocates and constructs the menu screen object for the given screen id. */
char *mp_menu_screen_create(s32 manager, s32 screen_id) {
    char *p = 0;

    if (screen_id == 1) {
        p = func_L00_0071C1C8(func_15DB80(0x27C, mp_menu_heap_next));
    } else if (screen_id == 2) {
        p = func_L00_0071C830(func_15DB80(0x728, mp_menu_heap_next));
    } else if (screen_id == 3) {
        p = func_L00_0071D278(func_15DB80(0x2778, mp_menu_heap_next));
    } else if (screen_id == 4) {
        p = func_L00_0071EF40(func_15DB80(0x1344, mp_menu_heap_next));
    } else if (screen_id == 5) {
        p = func_L00_00720720(func_15DB80(0x394, mp_menu_heap_next));
    } else if (screen_id == 6) {
        p = func_L00_00721C10(func_15DB80(0x278, mp_menu_heap_next));
    } else if (screen_id == 7) {
        p = func_L00_007225B8(func_15DB80(0x380, mp_menu_heap_next));
    } else if (screen_id == 8) {
        p = func_L00_00723520(func_15DB80(0x47C, mp_menu_heap_next));
    } else if (screen_id == 9) {
        p = func_L00_00725AF8(func_15DB80(0x474, mp_menu_heap_next));
    } else if (screen_id == 10) {
        p = func_L00_00727530(func_15DB80(0x2884, mp_menu_heap_next));
    } else if (screen_id == 11) {
        p = func_L00_00729830(func_15DB80(0x26C, mp_menu_heap_next));
    } else if (screen_id == 12) {
        p = create_game_menu_construct(func_15DB80(0x750, mp_menu_heap_next));
    } else if (screen_id == 0) {
        p = func_L00_0072F888(func_15DB80(0x1130, mp_menu_heap_next));
    } else if (screen_id == 13) {
        p = func_L00_00730CF0(func_15DB80(0x260, mp_menu_heap_next));
    } else if (screen_id == 14) {
        p = net_setup_menu_construct(func_15DB80(0x13B0, mp_menu_heap_next));
    } else if (screen_id == 15) {
        p = game_list_menu_construct(func_15DB80(0x1960, mp_menu_heap_next));
    } else if (screen_id == 16) {
        p = func_L00_00736220(func_15DB80(0x320, mp_menu_heap_next));
    } else if (screen_id == 17) {
        p = func_L00_007392F0(func_15DB80(0xE6C, mp_menu_heap_next));
    } else if (screen_id == 18) {
        p = func_L00_0073AAB8(func_15DB80(0x3C4, mp_menu_heap_next));
    } else if (screen_id == 19) {
        p = func_L00_0073DED8(func_15DB80(0x370, mp_menu_heap_next));
    } else if (screen_id == 20) {
        p = func_L00_0073FD98(func_15DB80(0x360, mp_menu_heap_next));
    } else if (screen_id == 21) {
        p = func_L00_007484D8(func_15DB80(0x264, mp_menu_heap_next));
    } else if (screen_id == 22) {
        p = func_L00_00748E40(func_15DB80(0x678, mp_menu_heap_next));
    } else if (screen_id == 23) {
        p = func_L00_00741AB0(func_15DB80(0x2BC, mp_menu_heap_next));
    } else if (screen_id == 24) {
        p = func_L00_00744CE0(func_15DB80(0x504, mp_menu_heap_next));
    } else if (screen_id == 25) {
        p = func_L00_00746898(func_15DB80(0x29C, mp_menu_heap_next));
    } else if (screen_id == 26) {
        p = func_L00_00749FB8(func_15DB80(0x264, mp_menu_heap_next));
    } else if (screen_id == 27) {
        p = func_L00_0074A5B8(func_15DB80(0x2AEC, mp_menu_heap_next));
    } else if (screen_id == 28) {
        p = func_L00_0074C1A0(func_15DB80(0x754, mp_menu_heap_next));
    } else if (screen_id == 29) {
        p = func_L00_0074F4A8(func_15DB80(0x298, mp_menu_heap_next));
    } else if (screen_id == 30) {
        p = func_L00_00751C28(func_15DB80(0x288, mp_menu_heap_next));
    } else if (screen_id == 31) {
        p = func_L00_00753C68(func_15DB80(0x2EC, mp_menu_heap_next));
    } else if (screen_id == 32) {
        p = func_L00_00755F88(func_15DB80(0x26C, mp_menu_heap_next));
    } else if (screen_id == 33) {
        p = func_L00_007576A8(func_15DB80(0x4BC, mp_menu_heap_next));
    } else if (screen_id == 34) {
        p = func_L00_0075D118(func_15DB80(0x288, mp_menu_heap_next));
    } else if (screen_id == 35) {
        p = mp_two_list_screen_construct(func_15DB80(0x280, mp_menu_heap_next));
    } else if (screen_id == 36) {
        p = func_L00_0075F148(func_15DB80(0xBCC8, mp_menu_heap_next));
    } else if (screen_id == 37) {
        p = func_L00_007621C0(func_15DB80(0x278, mp_menu_heap_next));
    } else if (screen_id == 38) {
        p = func_L00_00762A48(func_15DB80(0x27C, mp_menu_heap_next));
    } else if (screen_id == 39) {
        p = func_L00_0071A3E8(func_15DB80(0x364, mp_menu_heap_next));
    }

    if (p != 0) {
        *(s32 *)(p + 0x9C) = screen_id;
        mp_menu_heap_next = *(s32 *)(p + 0x244);
        mp_menu_heap_free -= *(s32 *)(p + 0x248);
    }
    return p;
}
