/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Device Device;
typedef struct Table Table;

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
    s32 (*focused)(Table *);
} TableOps;

typedef struct {
    const char *text;
    s32 f4;
    s32 f8;
    s32 color;
    s32 f10;
    s32 f14;
} Cell;

typedef struct {
    const char *text;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 width;
    f32 x;
    s32 f18;
    s32 align;
} Column;

typedef struct {
    f32 height;
    f32 y;
    s32 f8;
    s32 fC;
} Row;

typedef struct {
    f32 height;
    s32 f4;
    s32 color;
    s32 fC;
    Cell *cells;
    s32 f14;
} OwnRow;

struct Table {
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
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    Cell **rows;
    Column *columns;
    Row *places;
    OwnRow *own;
    u8 padDC[8];
    s32 fE4;
    s32 fE8;
    s32 fEC;
    s32 *order;
    s32 fF4;
    f32 fF8;
    s32 fFC;
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
    s32 f124;
    s32 f128;
    s32 f12C;
    s32 f130;
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    f32 f160;
    f32 f164;
    f32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
};

extern s32 func_01EEC4E8(Device *, const char *, s32, f32);
extern s32 func_01F02B38(Table *, Cell **);
extern void assert_fail(const char *, s32);
extern char D_0019DC20[];
extern char D_0019DE68[];

/* Draws a table window: frame, header, column titles, rows, cells, the player's own row and both scroll bars. */
void func_01F0139C(Table *table) {
    Device *device = table->owner->device;
    s32 col;
    s32 row;
    s32 i;
    f32 from, left, y;
    s32 size;
    s32 active;
    const char *text;

    if (device == 0) {
        assert_fail(D_0019DC20, 0x258);
    }
    if (table->fE8 < 0 || table->fE8 >= table->fB8) {
        assert_fail(D_0019DC20, 0x259);
    }
    if (table->f144 > 0 && table->f140 > 0) {
        f32 extra = 0.0f;
        s32 a, b;

        if (table->own != 0) {
            extra = table->own->height + table->f160;
        }
        a = table->f148;
        b = table->f14C;
        if (table->ops->focused(table) != 0) {
            a = table->f158;
            b = table->f15C;
        }
        device->ops->frame(device, table->f104, table->x, table->y, table->z,
                           table->width + (f32)(table->f140 * 2), table->height + (f32)(table->f144 * 2) + extra, a, b, table->f150);
    }
    from = table->x + table->f140;
    y = table->y + table->f144;
    active = table->fFC != 0 && table->f17C != 0;
    device->ops->header(device, table->f104, from, y, table->z, table->width, table->fF8,
                        table->columns[table->fE8].x + table->f140, table->columns[table->fE8].width, table->f118,
                        table->f110, table->f100, active, table->fE8);
    for (i = 0; i < table->fB4; i++) {
        col = table->order[i];
        if (table->columns[col].text != 0) {
            f32 x, ty, w;
            s32 color;
            f32 margin;

            size = func_01EEC4E8(device, table->columns[col].text, table->fF4, table->columns[col].width);
            ty = y + (table->fF8 - table->fF4) * 0.5f;
            w = device->ops->measure(device, table->fF4, table->columns[col].text, size);
            margin = 5.0f;
            switch (table->columns[col].align) {
            case 0:
                x = table->columns[col].x + table->f140 + margin;
                break;
            case 1:
                x = table->columns[col].x + w * 0.5f + table->f140;
                break;
            case 2:
                x = table->columns[col].x + table->columns[col].width + table->f140 - (w + margin);
                break;
            default:
                assert_fail(D_0019DC20, 0x2A7);
                x = table->columns[col].x + w * 0.5f + table->f140;
                break;
            }
            color = table->fE4 == -1 && col == table->fE8 && table->f17C != 0 ? table->f10C : table->f108;
            device->ops->text(device, table->f104, x, ty, color,
                              table->columns[col].text, size, table->fF4, 0, table->fA0);
        }
    }
    left = table->x + table->f140;
    for (row = 0; row < table->fC0; row++) {
        s32 index = row + table->fC8;
        s32 chosen = index == table->fE4;

        device->ops->row(device, table->places[row].fC, left, table->places[row].y + table->f144, table->z, table->width,
                         table->places[row].height, index, chosen, table->places[row].f8);
    }
    if (table->fC4 > 0) {
        Cell *selected = 0;
        s32 color;
        s32 hit = 0;
        s32 a, b, c;
        f32 full_width, full_height;
        f32 over, across, top, down;

        if (table->ops->focused(table) != 0) {
            if (func_01F02B38(table, &selected) == 0) {
                assert_fail(D_0019DC20, 0x2DD);
            }
        }
        a = table->f130;
        b = table->f12C;
        c = table->f128;
        for (row = 0; row < table->fBC; row++) {
            for (i = 0; i < table->fB4; i++) {
                Cell *cell;

                col = table->order[i];
                cell = &table->rows[row + table->fC8][col];
                text = cell->text ? cell->text : D_0019DE68;
                hit = selected == cell;
                size = func_01EEC4E8(device, text, table->f120, table->columns[col].width);
                if (table->rows[row + table->fC8][col].color != 0) {
                    color = table->rows[row + table->fC8][col].color;
                } else {
                    color = table->fA0;
                }
                if (hit && table->f17C) {
                    a = table->f13C;
                    b = table->f138;
                    c = table->f134;
                }
                device->ops->cell(device, table->rows[row][col].f14, table->columns[col].x + table->f140, table->places[row].y + table->f144, table->z,
                                  table->columns[col].width, table->places[row].height, b, a, c, hit, text, size,
                                  table->f120, table->columns[i].align, color);
                if (hit && table->f17C) {
                    a = table->f130;
                    b = table->f12C;
                    c = table->f128;
                }
            }
        }
        if (table->own != 0) {
            for (i = 0; i < table->fB4; i++) {
                col = table->order[i];
                text = table->own->cells[col].text ? table->own->cells[col].text : D_0019DE68;
                size = func_01EEC4E8(device, text, table->f120, table->columns[col].width);
                if (table->own->cells[col].color != 0) {
                    color = table->own->cells[col].color;
                } else if (table->own->color != 0) {
                    color = table->own->color;
                } else {
                    color = table->fA0;
                }
                a = table->f130;
                b = table->f12C;
                c = table->own->f14;
                device->ops->cell(device, table->own->cells[col].f14, table->columns[col].x + table->f140, table->y + table->height + table->f144 + table->f160, table->z,
                                  table->columns[col].width, table->own->height, b, a, c, hit, text, size,
                                  table->f120, table->columns[i].align, color);
            }
        }
        full_height = table->height + (f32)(table->f144 * 2);
        full_width = table->width + (f32)(table->f140 * 2);
        if (table->fB8 > table->fB4) {
            f32 count = table->fB8;
            f32 first = (f32)table->order[table->fEC] - (f32)table->fEC;

            if (count == 0.0f) {
                assert_fail(D_0019DC20, 0x365);
            }
            over = first / count;
            across = (f32)table->fB4 / (f32)table->fB8;
            if (!(over + across <= 1.01f)) {
                assert_fail(D_0019DC20, 0x36A);
            }
        } else {
            over = 0.0f;
            across = 1.0f;
        }
        if (table->fC4 > table->fBC) {
            f32 count = table->fC4;
            f32 first = table->fC8;

            if (count == 0.0f) {
                assert_fail(D_0019DC20, 0x37C);
            }
            top = first / count;
            down = (f32)table->fBC / (f32)table->fC4;
            if (!(top + down <= 1.01f)) {
                assert_fail(D_0019DC20, 0x382);
            }
        } else {
            top = 0.0f;
            down = 1.0f;
        }
        if (table->f16C == 0) {
            table->f16C = table->fA0;
        }
        if (table->own != 0) {
            full_height += table->f160 + table->own->height;
        }
        device->ops->scroll(device, table->f4, table->x, table->y, table->z, full_width, full_height,
                            table->f164, full_height, top, down, full_width, table->f168, over,
                             across, table->f16C);
    }
}
