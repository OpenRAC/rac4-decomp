/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Device Device;
typedef struct UiTable UiTable;

typedef struct {
    u8 pad00[0x10];
    void (*text)(Device *, s32, f32, f32, s32, const char *, s32, s32, s32, s32);
    f32 (*measure)(Device *, s32, const char *, s32);
    u8 pad18[0x30 - 0x18];
    void (*frame)(Device *, s32, f32, f32, f32, f32, f32, s32, s32, s32);
    void (*header)(Device *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
    void (*row)(Device *, s32, f32, f32, f32, f32, f32, s32, s32, s32);
    void (*cell)(Device *, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, const char *, s32, s32, s32, s32);
    void (*scroll)(Device *, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32);
} DeviceOps;

struct Device {
    DeviceOps *ops;
};

typedef struct {
    Device *device;
} Owner;

typedef struct {
    u8 pad00[0x20];
    s32 (*focused)(UiTable *);
} TableOps;

typedef struct {
    const char *text;
    s32 href;
    s32 tooltip;
    s32 color;
    s32 link_option;
    s32 id;
} UiTableCell;

typedef struct {
    const char *text;
    s32 href;
    s32 tooltip;
    s32 is_link;
    f32 width;
    f32 x;
    s32 link_option;
    s32 align;
} UiTableColumn;

typedef struct {
    f32 height;
    f32 y;
    s32 class_name;
    s32 id;
} UiTableRowSlot;

typedef struct {
    f32 height;
    s32 f4;
    s32 color;
    s32 fC;
    UiTableCell *cells;
    s32 text_color;
} UiTableOwnRow;

struct UiTable {
    s32 f0;
    s32 f4;
    u8 pad08[0x10];
    f32 x;
    f32 y;
    f32 z;
    f32 width;
    f32 height;
    u8 pad2C[0x54];
    Owner *owner;
    u8 pad84[0x1C];
    s32 fA0;
    u8 padA4[0xC];
    TableOps *ops;
    s32 visible_column_count;
    s32 column_count;
    s32 filled_row_count;
    s32 visible_row_count;
    s32 row_count;
    s32 first_visible_row;
    UiTableCell **rows;
    UiTableColumn *columns;
    UiTableRowSlot *places;
    UiTableOwnRow *own;
    u8 padDC[8];
    s32 selected_row;
    s32 selected_column;
    s32 fixed_column_count;
    s32 *order;
    s32 header_font_size;
    f32 header_height;
    s32 fFC;
    s32 f100;
    s32 f104;
    s32 header_text_color;
    s32 selected_header_text_color;
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 cell_font_size;
    s32 f124;
    s32 f128;
    s32 f12C;
    s32 f130;
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 margin_x;
    s32 margin_y;
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    f32 own_row_spacing;
    f32 vertical_scrollbar_width;
    f32 horizontal_scrollbar_height;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 requires_activation;
    s32 is_activated;
};

extern s32 web_text_truncate_to_width(Device *, const char *, s32, f32);
extern s32 ui_table_get_selected_cell(UiTable *, UiTableCell **);
extern void assert_fail(const char *, s32);
extern char str_grid_tag_cpp[];
extern char ui_table_blank_cell_text[];

/* Draws a table window: frame, header, column titles, rows, cells, the player's own row and both scroll bars. */
void ui_table_draw(UiTable *table) {
    Device *device = table->owner->device;
    s32 col;
    s32 row;
    s32 i;
    f32 from, left, y;
    s32 size;
    s32 active;
    const char *text;

    if (device == 0) {
        assert_fail(str_grid_tag_cpp, 0x258);
    }
    if (table->selected_column < 0 || table->selected_column >= table->column_count) {
        assert_fail(str_grid_tag_cpp, 0x259);
    }
    if (table->margin_y > 0 && table->margin_x > 0) {
        f32 extra = 0.0f;
        s32 a, b;

        if (table->own != 0) {
            extra = table->own->height + table->own_row_spacing;
        }
        a = table->f148;
        b = table->f14C;
        if (table->ops->focused(table) != 0) {
            a = table->f158;
            b = table->f15C;
        }
        device->ops->frame(device, table->f104, table->x, table->y, table->z,
                           table->width + (f32)(table->margin_x * 2), table->height + (f32)(table->margin_y * 2) + extra, a, b, table->f150);
    }
    from = table->x + table->margin_x;
    y = table->y + table->margin_y;
    active = table->fFC != 0 && table->is_activated != 0;
    device->ops->header(device, table->f104, from, y, table->z, table->width, table->header_height,
                        table->columns[table->selected_column].x + table->margin_x, table->columns[table->selected_column].width, table->f118,
                        table->f110, table->f100, active, table->selected_column);
    for (i = 0; i < table->visible_column_count; i++) {
        col = table->order[i];
        if (table->columns[col].text != 0) {
            f32 x, ty, w;
            s32 color;
            f32 margin;

            size = web_text_truncate_to_width(device, table->columns[col].text, table->header_font_size, table->columns[col].width);
            ty = y + (table->header_height - table->header_font_size) * 0.5f;
            w = device->ops->measure(device, table->header_font_size, table->columns[col].text, size);
            margin = 5.0f;
            switch (table->columns[col].align) {
            case 0:
                x = table->columns[col].x + table->margin_x + margin;
                break;
            case 1:
                x = table->columns[col].x + w * 0.5f + table->margin_x;
                break;
            case 2:
                x = table->columns[col].x + table->columns[col].width + table->margin_x - (w + margin);
                break;
            default:
                assert_fail(str_grid_tag_cpp, 0x2A7);
                x = table->columns[col].x + w * 0.5f + table->margin_x;
                break;
            }
            color = table->selected_row == -1 && col == table->selected_column && table->is_activated != 0 ? table->selected_header_text_color : table->header_text_color;
            device->ops->text(device, table->f104, x, ty, color,
                              table->columns[col].text, size, table->header_font_size, 0, table->fA0);
        }
    }
    left = table->x + table->margin_x;
    for (row = 0; row < table->visible_row_count; row++) {
        s32 index = row + table->first_visible_row;
        s32 chosen = index == table->selected_row;

        device->ops->row(device, table->places[row].id, left, table->places[row].y + table->margin_y, table->z, table->width,
                         table->places[row].height, index, chosen, table->places[row].class_name);
    }
    if (table->row_count > 0) {
        UiTableCell *selected = 0;
        s32 color;
        s32 hit = 0;
        s32 a, b, c;
        f32 full_width, full_height;
        f32 over, across, top, down;

        if (table->ops->focused(table) != 0) {
            if (ui_table_get_selected_cell(table, &selected) == 0) {
                assert_fail(str_grid_tag_cpp, 0x2DD);
            }
        }
        a = table->f130;
        b = table->f12C;
        c = table->f128;
        for (row = 0; row < table->filled_row_count; row++) {
            for (i = 0; i < table->visible_column_count; i++) {
                UiTableCell *cell;

                col = table->order[i];
                cell = &table->rows[row + table->first_visible_row][col];
                text = cell->text ? cell->text : ui_table_blank_cell_text;
                hit = selected == cell;
                size = web_text_truncate_to_width(device, text, table->cell_font_size, table->columns[col].width);
                if (table->rows[row + table->first_visible_row][col].color != 0) {
                    color = table->rows[row + table->first_visible_row][col].color;
                } else {
                    color = table->fA0;
                }
                if (hit && table->is_activated) {
                    a = table->f13C;
                    b = table->f138;
                    c = table->f134;
                }
                device->ops->cell(device, table->rows[row][col].id, table->columns[col].x + table->margin_x, table->places[row].y + table->margin_y, table->z,
                                  table->columns[col].width, table->places[row].height, b, a, c, hit, text, size,
                                  table->cell_font_size, table->columns[i].align, color);
                if (hit && table->is_activated) {
                    a = table->f130;
                    b = table->f12C;
                    c = table->f128;
                }
            }
        }
        if (table->own != 0) {
            for (i = 0; i < table->visible_column_count; i++) {
                col = table->order[i];
                text = table->own->cells[col].text ? table->own->cells[col].text : ui_table_blank_cell_text;
                size = web_text_truncate_to_width(device, text, table->cell_font_size, table->columns[col].width);
                if (table->own->cells[col].color != 0) {
                    color = table->own->cells[col].color;
                } else if (table->own->color != 0) {
                    color = table->own->color;
                } else {
                    color = table->fA0;
                }
                a = table->f130;
                b = table->f12C;
                c = table->own->text_color;
                device->ops->cell(device, table->own->cells[col].id, table->columns[col].x + table->margin_x, table->y + table->height + table->margin_y + table->own_row_spacing, table->z,
                                  table->columns[col].width, table->own->height, b, a, c, hit, text, size,
                                  table->cell_font_size, table->columns[i].align, color);
            }
        }
        full_height = table->height + (f32)(table->margin_y * 2);
        full_width = table->width + (f32)(table->margin_x * 2);
        if (table->column_count > table->visible_column_count) {
            f32 count = table->column_count;
            f32 first = (f32)table->order[table->fixed_column_count] - (f32)table->fixed_column_count;

            if (count == 0.0f) {
                assert_fail(str_grid_tag_cpp, 0x365);
            }
            over = first / count;
            across = (f32)table->visible_column_count / (f32)table->column_count;
            if (!(over + across <= 1.01f)) {
                assert_fail(str_grid_tag_cpp, 0x36A);
            }
        } else {
            over = 0.0f;
            across = 1.0f;
        }
        if (table->row_count > table->filled_row_count) {
            f32 count = table->row_count;
            f32 first = table->first_visible_row;

            if (count == 0.0f) {
                assert_fail(str_grid_tag_cpp, 0x37C);
            }
            top = first / count;
            down = (f32)table->filled_row_count / (f32)table->row_count;
            if (!(top + down <= 1.01f)) {
                assert_fail(str_grid_tag_cpp, 0x382);
            }
        } else {
            top = 0.0f;
            down = 1.0f;
        }
        if (table->f16C == 0) {
            table->f16C = table->fA0;
        }
        if (table->own != 0) {
            full_height += table->own_row_spacing + table->own->height;
        }
        device->ops->scroll(device, table->f4, table->x, table->y, table->z, full_width, full_height,
                            table->vertical_scrollbar_width, full_height, top, down, full_width, table->horizontal_scrollbar_height, over,
                             across, table->f16C);
    }
}
