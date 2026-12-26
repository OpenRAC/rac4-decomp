/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0, f4, f8, text, partial_text;
    s16 partial_length, f16;
    s32 f18;
    u8 f1C;
    s16 f1E;
    f32 f20, scale;
    s32 end_x, end_y;
    u32 f30;
    s32 scroll_x, scroll_y;
    f32 f3C;
    u8 pad40[2];
    u8 f42;
    u8 pad43[0x4E - 0x43];
    s16 scroll_timer;
    u8 f50;
    u8 scroll_mode, f52;
} TextSettings;

typedef struct {
    u8 pad0[8];
    void *vtable;
    u8 padC[0x30 - 0xC];
    u32 color;
    u8 pad34[0xC];
    TextSettings *settings;
    u8 dirty;
} TextWidget;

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
extern s32 gui_element_init(TextWidget *);
extern Manager *gui_manager_init(void);
extern Allocator *gui_manager_get_heap(Manager *, s32);
/* Placement new (func_0015DB80): the compiler knows by this name that its result aliases nothing. */
extern void *__nw(u32, void *);
extern s32 ui_text_widget_set_scroll(TextWidget *, s32, f32, f32);
extern void ui_text_widget_set_alignment(TextWidget *, s32, s32);
extern void ui_text_widget_set_line_height(TextWidget *, f32);
extern void ui_text_widget_set_font(TextWidget *, s32);
extern void ui_text_widget_set_scroll_speed(TextWidget *, f32);
extern void ui_text_widget_set_scroll_start_wait(TextWidget *, s32);
extern void ui_text_widget_set_scroll_delay(TextWidget *, s32);
extern void ui_text_widget_set_flags(TextWidget *, s32, s32);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return gui_manager_init();
}

/* Sets the first defaults of new text settings. */
static inline void construct(TextSettings *p)
{
    p->f30 = 0x80808080;
    p->f0 = 0;
    p->f4 = 0;
    p->scroll_x = 0;
    p->scroll_y = 0;
    p->f3C = 0;
}

/* Constructs a text widget: initializes the base widget, allocates its text settings and applies
   the defaults. Returns the widget. */
TextWidget *ui_text_widget_init(TextWidget *widget)
{
    Allocator *allocator;
    TextSettings *settings;

    gui_element_init(widget);
    settings = 0;
    widget->settings = settings;
    widget->vtable = ui_text_widget_vtable;
    allocator = gui_manager_get_heap(get_manager(), 1);
    widget->dirty = 1;
    if (allocator != 0) {
        settings = (TextSettings *)__nw(0x54, allocator->vtable->allocate(allocator, 0x54));
        construct(settings);
        widget->settings = settings;
        settings->f20 = 1.0f;
        settings->f30 = 0x80808080;
        settings->f8 = 0;
        settings->text = 0;
        settings->partial_text = 0;
        settings->partial_length = 0;
        settings->f18 = 0;
        settings->f1C = 0;
        settings->f1E = 0;
        settings->end_x = 0;
        settings->end_y = 0;
        settings->scale = 1.0f;
        settings->f16 = -1;
        settings->f42 = 0x10;
        widget->color = 0x80808080;
        ui_text_widget_set_scroll(widget, 1, settings->f3C, settings->f3C);
        ui_text_widget_set_alignment(widget, 0, 0);
        ui_text_widget_set_line_height(widget, 0.03846f);
        ui_text_widget_set_font(widget, 2);
        ui_text_widget_set_scroll_speed(widget, 0.0005f);
        ui_text_widget_set_scroll_start_wait(widget, 0);
        ui_text_widget_set_scroll_delay(widget, 0);
        widget->settings->scroll_timer = 0;
        widget->settings->scroll_mode = 0;
        ui_text_widget_set_flags(widget, 4, 0);
        ui_text_widget_set_flags(widget, 8, 0);
        ui_text_widget_set_flags(widget, 0x10, 0);
        ui_text_widget_set_flags(widget, 0x40, 1);
        ui_text_widget_set_flags(widget, 0x800, 1);
        ui_text_widget_set_flags(widget, 0x400, 0);
        widget->settings->f52 = 0;
    }
    return widget;
}
