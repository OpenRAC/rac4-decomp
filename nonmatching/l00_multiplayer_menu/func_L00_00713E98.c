/* Not matching yet: BYTES 16/696 (tools/try_func.py func_L00_00713E98 --diff). Not part of the build. */
/* cflags: -fmove-all-movables */
#include "common.h"

typedef struct {
    char pad0[4];
    s32 state;
    char pad8[0x14 - 0x8];
    void *title;
    char pad18[0x5C - 0x18];
    void *items[(0x85C - 0x5C) / 4];
    s32 count;
    char lines[0x101][0x100];
    char header[0x100];
    s32 sel;
    s32 pad10A64;
    f32 x;
    f32 y;
    char pad10A70[0x10E70 - 0x10A70];
    s32 rows;
    s32 top;
    u8 highlight;
    char pad10E79[0x10E90 - 0x10E79];
    s32 icon;
} Type1;

extern void func_0069CC48(void *, s32, s32);
extern void func_0069D318(void *, void *);
extern s32 func_0069D408(s32, s32);
extern s32 func_0069D6C0(s32 handle, u32 value);
extern s32 func_0069DA50(s32, f32, f32);
extern void func_L00_00713E00(Type1 *p);
extern char D_00220C58[];

// Refresh the scrolling list widget: recolour the title rows and the visible lines.
void func_L00_00713E98(Type1 *p) {
    s32 color;
    s32 i;
    s32 n;
    s32 j;

    if (p->state != 0) {
        func_L00_00713E00(p);
        if (p->state == 3) {
            color = 0x80808080;
        } else if (p->state == 4) {
            color = 0x80D6CBBE;
        } else if (p->state == 5) {
            color = 0x66A6BEFA;
        } else {
            color = (p->state == 6) ? 0x66A6BEFA : 0x80D6CBBE;
        }
        if (p->title != 0) {
            func_0069CC48(p->title, 1, 0);
        }
        if (p->count == 0) {
            func_0069DA50((s32)p->items[0], p->x, p->y);
            func_0069CC48(p->items[0], 1, 1);
            func_0069D318(p->items[0], p->header);
            func_0069D408((s32)p->items[0], color);
            if (p->icon != -1) {
                func_0069D6C0((s32)p->items[0], p->icon);
            }
            for (j = 1; j < p->rows; j++) {
                func_0069CC48(p->items[j], 1, 0);
            }
        } else {
            for (i = 0; i < p->rows; i++) {
                n = p->top + i;
                if (n < p->count) {
                    if (p->state == 2) {
                        color = 0x80D6CBBE;
                    } else if (p->state == 3) {
                        color = 0x80808080;
                    } else if (p->highlight == 1) {
                        color = 0x80D6CBBE;
                        if (p->state >= 5) {
                            if (n == p->sel) {
                                color = 0x66A6BEFA;
                            }
                        }
                    } else {
                        color = 0x80D6CBBE;
                    }
                    func_0069DA50((s32)p->items[i], p->x, p->y);
                    func_0069CC48(p->items[i], 1, 1);
                    func_0069D318(p->items[i], p->lines[p->top + i]);
                    func_0069D408((s32)p->items[i], color);
                } else {
                    func_0069DA50((s32)p->items[i], p->x, p->y);
                    func_0069CC48(p->items[i], 1, 0);
                    func_0069D318(p->items[i], D_00220C58);
                    func_0069D408((s32)p->items[i], color);
                }
            }
        }
    }
}
