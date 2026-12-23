/* Not matching yet: BYTES 73/1068 (tools/try_func.py func_L00_007619B0 --diff). Not part of the build. */
typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    void (*x20)(Widget *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*xE8)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Menu {
    u8 pad0[0xB0];
    Widget *xB0[100];
    s32 f240;
} Menu;

extern char D_002216A0[];
extern s32 func_L00_005C9F50(s32 arg0);
extern void func_L00_00764E68(s32 arg0, s32 arg1, s32 arg2, Widget *arg3, f32 arg4);

/* Set ten menu rows (slots 12-21 if alt, else 22-31) to the named entries first..first+9, blanking the rest. */
void func_L00_007619B0(Menu *self, s32 alt, s32 first, s32 *ids, char **values, s32 count) {
    s32 rowsA[10] = { 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
    s32 rowsB[10] = { 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };
    s32 stylesA[10] = { 37, 36, 35, 34, 33, 32, 31, 30, 29, 28 };
    s32 stylesB[10] = { 18, 17, 16, 15, 14, 13, 12, 11, 10, 9 };
    s32 *rows;
    s32 *styles;
    s32 i;

    rows = rowsB;
    if (alt != 0) {
        rows = rowsA;
    }
    styles = alt ? stylesA : stylesB;
    for (i = 0; i < 10; i++) {
        if (i + first < count) {
            if (ids != 0) {
                s32 label = func_L00_005C9F50(ids[first + i]);
                s32 style = styles[i];
                s32 flags = self->f240 | style;
                f32 scale = alt != 0 ? 1.0f : 0.8f;

                func_L00_00764E68(label, 0, flags, self->xB0[rows[i]], scale);
                if (values != 0) {
                    self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], values[first + i]);
                } else {
                    self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], D_002216A0);
                }
                self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 4, 0);
            } else {
                self->xB0[rows[i]]->vt->x28(self->xB0[rows[i]], D_002216A0);
                self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], D_002216A0);
                self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 1, 0);
            }
        } else {
            self->xB0[rows[i]]->vt->x28(self->xB0[rows[i]], D_002216A0);
            self->xB0[rows[i]]->vt->xE8(self->xB0[rows[i]], D_002216A0);
            self->xB0[rows[i]]->vt->x20(self->xB0[rows[i]], 1, 0);
        }
    }
}
