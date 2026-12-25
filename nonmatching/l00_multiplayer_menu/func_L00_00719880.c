/* Not matching yet: SIZE ours 400 / disc 412 (tools/try_func.py func_L00_00719880 --diff). Not part of the build. */
#include "common.h"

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
    s32 f10C;
    u8 pad110[8];
    s32 f118;
    u8 pad11C[4];
    s32 f120;
};

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
} State;

extern State D_00171948;
extern void func_L00_0071BCF8(Menu *);
extern void func_L00_00719430(Screen *);
extern void func_0015A050(void);
extern void func_00505AD8(s32);
extern void func_00464AF8(s32);
extern void func_L00_0071BD00(Menu *);

/* The screen's menu when it is a modal one. */
static __inline__ Menu *modal(Screen *screen)
{
    Menu *menu = screen->menu;

    if (menu == 0) {
        return 0;
    }
    if (menu->type != 1) {
        menu = 0;
    }
    return menu;
}

/* Runs the screen until the poll answers or the modal menu changes, then closes that menu. */
void func_L00_00719880(Screen *screen, s32 value, s32 (*poll)(void))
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
    func_L00_00719430(screen);
    answer = 0;
    do {
        func_0015A050();
        if (poll != 0) {
            answer = poll();
        }
        if (answer != 0) {
            goto answered;
        }
        screen->vtable->f138(screen);
        func_L00_00719430(screen);
    } while (modal(screen) != first);
    goto done;
answered:
        top = 0;
        if (screen->menu != 0 && screen->menu->type == 1) {
            top = screen->menu;
        }
        if (top != 0) {
            if (screen->menu->quiet == 1) {
                func_00505AD8(4);
            }
            top->vtable->f140(top);
            if (screen->menu->quiet == 1) {
                func_00505AD8(0);
            }
            top->vtable->f160(top);
            screen->menu = screen->menu->parent;
            screen->f118 = -1;
            screen->f10C = 0;
        }
done:
    if (D_00171948.f8 == 2 && D_00171948.f10 != 0) {
        func_00464AF8(5);
    }
    func_L00_0071BD00(screen->menu);
}
