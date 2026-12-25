/* cflags: -fmove-all-movables */
#include "common.h"
#include "names/pal/core.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(VObj *, char *);
    u8 pad2C[0x3C - 0x2C];
    void (*x3C)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[100];
    u8 pad240[0x240 - 0xB0 - 400];
    s32 x240;
    u8 pad244[0x264 - 0x244];
    s32 option_count;
    u8 auto_close;
} Obj;

extern s32 func_0045E850(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern char D_00220FD0[];
extern char D_00220FD8[];
extern char D_00220FE0[];
extern char D_00220FE8[];
extern char D_00220FF0[];

#define items (self->xB0)
#define SHOW(j) \
    func_0011D920(buf, D_00220FF0, fmts[j], func_0045E850(ids[j])); \
    items[idx[j]]->x58->x28(items[idx[j]], buf); \
    items[idx[j]]->x58->x20(items[idx[j]], 2, 0)

/* Sets the eight button labels and enables those whose bits are in the mask (at most three, in
   fixed columns), with help-style text for certain pairs. Mask bit 8 sets the auto-close flag. */
void func_L00_0072E3F8(Obj *self, s32 mask) {
    s32 idx[8] = { 2, 4, 6, 8, 3, 5, 7, 9 };
    s32 bits[8] = { 1, 4, 8, 0x40, 2, 0x10, 0x20, 0x80 };
    s32 ids[8] = { 0x102B, 0x102D, 0x102F, 0xFE3, 0x102C, 0x102E, 0xF5F, 0x1030 };
    char *fmts[8] = { D_00220FD0, D_00220FD8, D_00220FD0, D_00220FD0,
                      D_00220FE0, D_00220FE8, D_00220FE0, D_00220FE0 };


    s32 column_ids[3][3] = { { self->x240 | 7, 0, 0 }, { self->x240 | 8, self->x240 | 6, 0 }, { self->x240 | 8, self->x240 | 7, self->x240 | 6 } };
    s32 i;
    s32 j;
    s32 k;

    self->option_count = 0;
    for (i = 0; i < 8; i++) {
        items[idx[i]]->x58->x28(items[idx[i]], (char *)func_0045E850(ids[i]));
        if (mask & bits[i]) {
            self->option_count++;
        }
    }
    if (self->option_count >= 4) {
        self->option_count = 3;
    }
    if (self->option_count != 0) {
        char buf[32];

        k = 0;
        for (j = 0; j < 8; j++) {
            if (k < 3 && (mask & bits[j])) {
                items[idx[j]]->x58->x3C(items[idx[j]], column_ids[self->option_count - 1][k++]);
                items[idx[j]]->x58->x20(items[idx[j]], 4, 0);
            } else {
                items[idx[j]]->x58->x3C(items[idx[j]], 0);
                items[idx[j]]->x58->x20(items[idx[j]], 0, 0);
            }
        }
        if (self->option_count == 1) {
            if (mask & 4) {
                SHOW(1);
            } else if (mask & 0x20) {
                SHOW(6);
            }
        } else if (self->option_count == 2) {
            if ((mask & 3) == 3) {
                SHOW(0);
                SHOW(4);
            } else if ((mask & 0x14) == 0x14) {
                SHOW(1);
                SHOW(5);
            } else if ((mask & 0x28) == 0x28) {
                SHOW(2);
                SHOW(6);
            } else if ((mask & 0x18) == 0x18) {
                SHOW(2);
                SHOW(5);
            } else if ((mask & 0xC0) == 0xC0) {
                SHOW(3);
                SHOW(7);
            }
        }
        self->auto_close = (mask >> 8) & 1;
    }
}
