/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"

typedef struct Ui_EED0B8 Ui_EED0B8;

typedef struct {
    u8 pad0[0xC];
    void (*frame)(Ui_EED0B8 *, s32, s32, char *, f32, f32, f32, f32, f32, f32);
    void (*text)(Ui_EED0B8 *, s32, s32, char *, s32, s32, s32, char *, f32, f32);
    u8 pad14[0x30];
    void (*rect)(Ui_EED0B8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
} UiVt_EED0B8;

struct Ui_EED0B8 {
    UiVt_EED0B8 *vt;
};

extern char D_0019BFD0[];
extern char D_0019BFF0[];
extern char D_0019BFF8[];

extern void *func_0011A518(void *, s32, s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0011AB04(const char *);

void func_01EED0B8(Ui_EED0B8 *ui, s32 id, s32 a, s32 b, s32 x, s32 y, s32 w, s32 h) {
    char buf[0x40];
    s32 len;
    UiVt_EED0B8 *vt;
    f32 fw = w;
    f32 fx = x;
    f32 fy = y;
    f32 fh = h;

    vt = ui->vt;
    vt->rect(ui, id, -0x100, 0xFF000000, 1, 0, 0, 0, fx, fy, fw, fh, 100000.0f);
    vt = ui->vt;
    vt->frame(ui, id, -0x100, D_0019BFD0, fx, fy, fx + fw, fy + fh, 100000.0f, 2.0f);
    func_0011A518(buf, 0, 0x40);
    func_0011D920(buf, D_0019BFF8, b, a);
    len = func_0011AB04(buf);
    ui->vt->text(ui, id, -1, buf, len, 0xC, 1, D_0019BFF0, fx + (f32)(w / 2), fy + (f32)(h / 2));
}
