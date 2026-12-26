/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 pad, enabled, rest[4];
} Cell;
typedef struct {
    s32 pad, enabled, rest[6];
} Header;
typedef struct {
    u8 pad[0xB8];
    s32 cols, visible, unused, count, top;
    Cell **rows;
    Header *headers;
    u8 padD4[16];
    s32 row, col, padEC[4], header;
    u8 pad100[0x70];
    s32 wrapX, wrapY;
} Grid;
extern char str_grid_tag_cpp[];
extern void ui_table_scroll(Grid *, s32, s32);
extern void ui_table_set_selected_column(Grid *, s32);

/* Rows use 24-byte cells. The header uses 32-byte cells, with the same enabled field. */
void func_01F02C18__pal(void *obj, s32 dir) {
    Grid *p = obj;
    s32 i, j, col, step = 0;
    switch (dir) {
    case -1:
        p->header = 0;
        if (p->wrapY && p->row == -1) {
            ui_table_scroll(p, 1, p->count - p->visible);
            p->row = p->count;
        }
        for (i = p->row - 1; i >= 0; i--) {
            if (p->rows[i][p->col].enabled) {
                if (i < p->top)
                    ui_table_scroll(p, -1, p->top - i);
                p->row = i;
                return;
            }
        }
        if (p->headers[p->col].enabled) {
            p->header = 1;
            if (p->row + 1 > p->visible)
                ui_table_scroll(p, -1, p->top);
            p->row = -1;
        } else if (p->wrapY) {
            ui_table_scroll(p, 1, p->count - p->visible);
            p->row = p->count - 1;
        }
        break;
    case 1:
        for (i = p->row + 1; i < p->count; i++) {
            if (p->rows[i][p->col].enabled) {
                if (i >= p->top + p->visible)
                    ui_table_scroll(p, 1, i - p->top - p->visible + 1);
                p->row = i;
                p->header = 0;
                return;
            }
        }
        if (p->wrapY) {
            for (i = 0; i < p->row; i++) {
                if (p->rows[i][p->col].enabled) {
                    if (i < p->top)
                        ui_table_scroll(p, -1, p->top - i);
                    p->row = i;
                    p->header = 0;
                    return;
                }
            }
        }
        break;
    case -2:
        step = -1;
    case 2:
        if (!step)
            step = 1;
        for (j = 1; j < p->cols; j++) {
            col = (p->col + p->cols + j * step) % p->cols;
            if (!p->wrapX) {
                if (dir == -2 && col > p->col)
                    return;
                if (dir == 2 && col < p->col)
                    return;
            }
            if (p->row != -1) {
                if (p->rows[p->row][col].enabled) {
                    ui_table_set_selected_column(p, col);
                    return;
                }
            } else if (p->headers[col].enabled) {
                ui_table_set_selected_column(p, col);
                return;
            }
        }
        break;
    default:
        assert_fail(str_grid_tag_cpp, 0x62C);
    }
}
