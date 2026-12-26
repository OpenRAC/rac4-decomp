/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiTableTimer {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} UiTableTimer;

typedef struct UiTable {
    u8 pad0[0x8];
    s32 f8;
    u8 padC[0x4];
    s32 f10;
    u8 pad14[0x10];
    s32 f24;
    s32 f28;
    u8 pad2C[0xC];
    char tag_name[0x40];
    u8 pad78[0x3C];
    s32 fB4;
    s32 fB8;
    s32 visible_row_count;
    u8 padC0[0x4];
    s32 row_count;
    s32 fC8;
    s32 rows;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    s32 fE0;
    s32 fE4;
    s32 fE8;
    s32 locked_column_count;
    s32 fF0;
    u8 padF4[0x8];
    s32 fFC;
    u8 pad100[0x8];
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 cell_font_size;
    s32 cell_alignment;
    s32 text_color;
    s32 line_color;
    s32 fill_color;
    s32 highlight_text_color;
    s32 highlight_line_color;
    s32 highlight_fill_color;
    s32 border_width;
    s32 border_height;
    s32 border_line_color;
    s32 border_fill_color;
    s32 border_class;
    s32 f154;
    s32 border_highlight_line_color;
    s32 border_highlight_fill_color;
    s32 f160;
    f32 f164;
    f32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    UiTableTimer *timer;
} UiTable;

extern char *web_copy_string(char *dst, char *src, u32 size);
extern s32 timer_alloc(s32 arg0);
extern UiTableTimer *timer_construct(UiTableTimer *arg0, s32 arg1);
extern void timer_start(UiTableTimer *arg0);
extern char str_grid_tag[];
extern s32 ui_table_parsed_column_count;
extern s32 ui_table_parsed_row_count;

/* Copies a 0x40-byte string into the object, clears its fields, allocates and initialises a 16-byte sub-object and sets fixed defaults. */
void ui_table_set_defaults(UiTable *arg0) {
    UiTableTimer *t;

    web_copy_string(arg0->tag_name, str_grid_tag, 0x40);
    arg0->border_line_color = 0xFF000000;
    arg0->border_fill_color = -1;
    arg0->border_highlight_line_color = -1;
    arg0->border_highlight_fill_color = -0x100;
    arg0->rows = 0;
    arg0->fE8 = 0xF;
    arg0->fD0 = 0;
    arg0->fD4 = 0;
    arg0->fD8 = 0;
    arg0->f24 = 0;
    arg0->f28 = 0;
    arg0->fC8 = 0;
    arg0->f8 = 0;
    arg0->fFC = 0;
    arg0->fB8 = 0;
    arg0->fB4 = 0;
    arg0->locked_column_count = 0;
    arg0->fF0 = 0;
    arg0->border_width = 0;
    arg0->border_height = 0;
    arg0->border_class = 0;
    arg0->fE4 = 0;
    arg0->visible_row_count = 0;
    arg0->row_count = 0;
    t = (UiTableTimer *)timer_alloc(0x10);
    timer_construct(t, 0);
    arg0->timer = t;
    timer_start(t);
    arg0->text_color = -1;
    arg0->highlight_fill_color = -0x100;
    arg0->fill_color = 0xFF000000;
    arg0->highlight_text_color = 0xFF000000;
    arg0->highlight_line_color = 0xFF000000;
    arg0->f108 = 0xFF000000;
    arg0->f118 = -1;
    arg0->f10C = -1;
    arg0->f114 = 0xFF000000;
    arg0->line_color = 0xFF0000FF;
    arg0->f110 = 0xFF7F7F7F;
    arg0->f11C = 0xFF7F7F7F;
    arg0->cell_font_size = 0xE;
    arg0->cell_alignment = 1;
    ui_table_parsed_column_count = 0;
    ui_table_parsed_row_count = 0;
    arg0->fDC = 0;
    arg0->fE0 = 0;
    arg0->f160 = 0;
    arg0->f164 = 15.0f;
    arg0->f168 = 15.0f;
    arg0->f16C = 0;
    arg0->f10 = 1;
    arg0->f174 = 0;
    arg0->f170 = 0;
    arg0->f178 = 0;
    arg0->f17C = 0;
}
