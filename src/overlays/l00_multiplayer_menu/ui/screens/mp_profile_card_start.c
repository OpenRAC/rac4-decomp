/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 mp_profile_card_next_step = 0;

extern s32 frontend_return_screen[];

extern void func_L00_005C82F0(void);
extern void menu_set_size_limits_mp(s32 arg0, s32 arg1);
extern void func_L00_005C5550(s32 arg0, s32 arg1, s32 arg2, s8 arg3);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_005F5068(s32, s32, s32, u32, u32);

typedef struct {
    u8 pad0[0x58];
    void *field58;
} L00_00755970_TypeA;

typedef struct {
    u8 pad0[0x140];
    void (*cb)(void *);
} L00_00755970_TypeB;

/* Sets up and shows a three-string message box, requests game state 4, refreshes the page and
   sets `mp_profile_card_next_step` to 5. */
/* L00 multiplayer menu init: registers objects, sets menu globals, runs a callback. */
void mp_profile_card_start(L00_00755970_TypeA *page) {
    s32 title;
    s32 message;

    func_L00_005C82F0();
    menu_set_size_limits_mp(0x20, 0x10);
    title = func_L00_005C9F50(0x8E3);
    message = func_L00_005C9F50(0x8DF);
    func_L00_005C5550(title, message, func_L00_005C9F50(0x11E9), 0);
    func_L00_005F5068(4, 1, 8, 0, 0);
    frontend_return_screen[0] = 6;
    ((L00_00755970_TypeB *)page->field58)->cb(page);
    mp_profile_card_next_step = 5;
}
