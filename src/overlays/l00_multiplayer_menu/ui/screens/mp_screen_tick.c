#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpWidget MpWidget;
typedef struct MpWidgetVtable {
    char _p0[0x1C];
    void (*update)(MpWidget *);
} MpWidgetVtable;

struct MpWidget {
    char _p0[0x58];
    MpWidgetVtable *vtable;
};

typedef struct MpScreen {
    char _p0[0xC];
    MpWidget *parent;
    char _p10[0xAC - 0x10];
    s32 widget_count;
    MpWidget *widgets[1];
} MpScreen;

s32 mp_screen_fade = 0;
u8 mp_screen_fading_out = 0;

void func_L00_005E9A70(s32 *, f32, f32);

/* Updates the screen: ticks the parent and every widget, and moves the screen fade toward 0 or 1
   in steps of 1/15. */
void mp_screen_tick(MpScreen *screen) {
    s32 i;

    if (screen->parent != NULL) {
        screen->parent->vtable->update(screen->parent);
    }
    if (mp_screen_fading_out != 0) {
        func_L00_005E9A70(&mp_screen_fade, 0.0f, 0.06666667f);
    } else {
        func_L00_005E9A70(&mp_screen_fade, 1.0f, 0.06666667f);
    }
    for (i = 0; i < screen->widget_count; i++) {
        screen->widgets[i]->vtable->update(screen->widgets[i]);
    }
}
