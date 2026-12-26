#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Menu Menu;
typedef struct Screen Screen;

typedef struct {
    u8 pad0[0x138];
    void (*f138)(void *);
    u8 pad13C[4];
    void (*f140)(void *);
    u8 pad144[0x1C];
    void (*f160)(void *);
} Vtable;

struct Menu {
    u8 pad0[0xC];
    Menu *parent;
    u8 pad10[0x48];
    Vtable *vtable;
    u8 pad5C[0x4C];
    u8 type;
    u8 quiet;
};

struct Screen {
    u8 pad0[0x58];
    Vtable *vtable;
    u8 pad5C[0xAC];
    Menu *menu;
    s32 idle_time;
    u8 pad110[8];
    s32 pending_page;
    u8 pad11C[4];
    s32 f120;
};

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
} State;

extern State memcard_state;
extern void func_L00_0071BCF8(Menu *);
extern void mp_menu_change_page(Screen *);
extern void net_run_wait_update_callback(void);
extern void gui_context_select(s32);
extern void memcard_screen_set_state(s32);
extern void func_L00_0071BD00(Menu *);

/* The screen's menu when it is a modal one. */
static __inline__ Menu *modal(Screen *screen)
{
    if (screen->menu != 0 && screen->menu->type == 1) {
        return screen->menu;
    }
    return 0;
}

/* Runs the screen until the poll answers or the modal menu changes, then closes that menu. */
void mp_menu_run_modal_page(Screen *screen, s32 value, s32 (*poll)(void))
{
    Menu *first;
    Menu *top;
    s32 answer;

    func_L00_0071BCF8(screen->menu);
    screen->f120 = value;
    first = 0;
    if (screen->menu != 0 && screen->menu->type == 1) {
        first = screen->menu;
    }
    mp_menu_change_page(screen);
    answer = 0;
    do {
        net_run_wait_update_callback();
        if (poll != 0) {
            answer = poll();
        }
        if (answer != 0) {
            goto answered;
        }
        screen->vtable->f138(screen);
        mp_menu_change_page(screen);
    } while (modal(screen) != first);
    goto done;
answered:
    top = 0;
    if (screen->menu != 0 && screen->menu->type == 1) {
        top = screen->menu;
    }
    if (top != 0) {
        if (screen->menu->quiet == 1) {
            gui_context_select(4);
        }
        top->vtable->f140(top);
        if (screen->menu->quiet == 1) {
            gui_context_select(0);
        }
        top->vtable->f160(top);
        screen->menu = screen->menu->parent;
        screen->pending_page = -1;
        screen->idle_time = 0;
    }
done:
    if (memcard_state.f8 == 2 && memcard_state.f10 != 0) {
        memcard_screen_set_state(5);
    }
    func_L00_0071BD00(screen->menu);
}
