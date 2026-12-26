#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Clear two menu flags, run the widget vcall at 0x2A8, copy four fields into it, then update it. */
typedef struct {
    u8 pad[0x140];
    void (*f140)(void *);
} WidgetVtbl;

typedef struct {
    u8 pad[0x58];
    WidgetVtbl *vtable;
    u8 pad2[0x4C];
    u8 fA8;
    u8 fA9;
    u8 pad3[0x1A6];
    s32 f250;
    s32 f254;
} Widget;

typedef struct {
    u8 pad[0x2A8];
    Widget *keyboard;
    u8 f2AC;
    u8 f2AD;
    u8 pad2[2];
    s32 f2B0;
    s32 f2B4;
} LobbyScreen;

extern void func_0071BE80(s32);
extern void mp_screen_close_widgets(LobbyScreen *arg0);
extern s8 mp_message_deferred_dispatch_enabled;
extern s8 mp_message_prompt_dispatch_enabled;

/* Leaves the lobby page: restores the fields of the shared widget saved on entry and runs the
   base page cleanup. */
void mp_lobby_menu_exit(LobbyScreen *page) {
    u8 a;
    u8 b;

    mp_message_prompt_dispatch_enabled = 0;
    mp_message_deferred_dispatch_enabled = 0;
    page->keyboard->vtable->f140(page->keyboard);
    a = page->f2AC;
    page->keyboard->fA8 = a;
    b = page->f2AD;
    page->keyboard->fA9 = b;
    page->keyboard->f250 = page->f2B0;
    page->keyboard->f254 = page->f2B4;
    mp_screen_close_widgets(page);
    func_0071BE80(page);
}
