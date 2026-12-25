/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10;
    s16 f14, f16;
    s32 f18;
    u8 f1C;
    s16 f1E;
    f32 f20, f24;
    s32 f28, f2C;
    u32 f30;
    s32 f34, f38;
    f32 f3C;
    u8 pad40[2];
    u8 f42;
    u8 pad43[0x4E - 0x43];
    s16 f4E;
    u8 f50;
    u8 f51, f52;
} Settings;

typedef struct {
    u8 pad0[8];
    void *f8;
    u8 padC[0x30 - 0xC];
    u32 f30;
    u8 pad34[0xC];
    Settings *f40;
    u8 f44;
} Widget;

typedef struct Allocator Allocator;
typedef struct {
    u32 unknown0[2];
    void *(*allocate)(Allocator *, s32);
} AllocatorVtable;
struct Allocator {
    AllocatorVtable *vtable;
};
typedef struct {
    u32 unknown0;
    u8 *table;
} Manager;

extern Manager gui_manager[];
extern u8 ui_text_widget_vtable[];
extern s32 gui_element_init(Widget *);
extern Manager *func_005010E0(void);
extern Allocator *func_005011A8(Manager *, s32);
/* Placement new (func_0015DB80): the compiler knows by this name that its result aliases nothing. */
extern void *__nw(u32, void *);
extern s32 ui_text_widget_set_scroll(Widget *, s32, f32, f32);
extern void ui_text_widget_set_alignment(Widget *, s32, s32);
extern void func_0050EE68(Widget *, f32);
extern void func_0050F018(Widget *, s32);
extern void ui_text_widget_set_scroll_speed(Widget *, f32);
extern void func_0050EF08(Widget *, s32);
extern void ui_text_widget_set_scroll_delay(Widget *, s32);
extern void ui_text_widget_set_flags(Widget *, s32, s32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return func_005010E0();
}

/* Sets the first defaults of new text settings. */
static inline void construct(Settings *p)
{
    p->f30 = 0x80808080;
    p->f0 = 0;
    p->f4 = 0;
    p->f34 = 0;
    p->f38 = 0;
    p->f3C = 0;
}

/* Constructs a text widget: initializes the base widget, allocates its text settings and applies
   the defaults. Returns the widget. */
Widget *ui_text_widget_init(Widget *widget)
{
    Allocator *allocator;
    Settings *settings;

    gui_element_init(widget);
    settings = 0;
    widget->f40 = settings;
    widget->f8 = ui_text_widget_vtable;
    allocator = func_005011A8(get_manager(), 1);
    widget->f44 = 1;
    if (allocator != 0) {
        settings = (Settings *)__nw(0x54, allocator->vtable->allocate(allocator, 0x54));
        construct(settings);
        widget->f40 = settings;
        settings->f20 = 1.0f;
        settings->f30 = 0x80808080;
        settings->f8 = 0;
        settings->fC = 0;
        settings->f10 = 0;
        settings->f14 = 0;
        settings->f18 = 0;
        settings->f1C = 0;
        settings->f1E = 0;
        settings->f28 = 0;
        settings->f2C = 0;
        settings->f24 = 1.0f;
        settings->f16 = -1;
        settings->f42 = 0x10;
        widget->f30 = 0x80808080;
        ui_text_widget_set_scroll(widget, 1, settings->f3C, settings->f3C);
        ui_text_widget_set_alignment(widget, 0, 0);
        func_0050EE68(widget, 0.03846f);
        func_0050F018(widget, 2);
        ui_text_widget_set_scroll_speed(widget, 0.0005f);
        func_0050EF08(widget, 0);
        ui_text_widget_set_scroll_delay(widget, 0);
        widget->f40->f4E = 0;
        widget->f40->f51 = 0;
        ui_text_widget_set_flags(widget, 4, 0);
        ui_text_widget_set_flags(widget, 8, 0);
        ui_text_widget_set_flags(widget, 0x10, 0);
        ui_text_widget_set_flags(widget, 0x40, 1);
        ui_text_widget_set_flags(widget, 0x800, 1);
        ui_text_widget_set_flags(widget, 0x400, 0);
        widget->f40->f52 = 0;
    }
    return widget;
}
