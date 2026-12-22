/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"

typedef struct Ui_EECD38 Ui_EECD38;

typedef struct {
    u8 pad0[0x10];
    void (*text)(Ui_EECD38 *, s32, s32, char *, s32, s32, s32, char *, f32, f32);
    u8 pad14[0x30];
    void (*rect)(Ui_EECD38 *, s32, s32, s32, s32, s32, s32, f32, f32, char *, f32, f32, f32);
} UiVt_EECD38;

struct Ui_EECD38 {
    UiVt_EECD38 *vt;
};

extern u32 D_0016E3AC;

extern char *func_0011A5D0(char *, const char *);
extern char *strcpy(char *, const char *);

void func_01EECD38(Ui_EECD38 *ui, s32 id, f32 x, f32 y, f32 w, f32 h) {
    u32 ticks;
    UiVt_EECD38 *vt;
    char buf[0x20];
    u32 t15, t30, t45, t60;

    D_0016E3AC++;
    strcpy(buf, "Downloading");
    t15 = 15;
    if (D_0016E3AC > t15) {
        if (D_0016E3AC < 30) {
            func_0011A5D0(buf, ".");
            goto draw;
        }
    }
    ticks = D_0016E3AC;
    t30 = 30;
    if (ticks > t30) {
        if (ticks < 45) {
            func_0011A5D0(buf, "..");
            goto draw;
        }
    }
    t45 = 45;
    if (ticks > t45) {
        if (ticks < 60) {
            func_0011A5D0(buf, "...");
            goto draw;
        }
    }
    t60 = 60;
    D_0016E3AC = ticks > t60 ? 0 : ticks;
draw:
    vt = ui->vt;
    vt->rect(ui, id, 0xFF000000, 0xFF0000FF, 2, 0, 0, x, y, "downloadThrobber", w, h, 1000000.0f);
    vt = ui->vt;
    vt->text(ui, id, 0xFFBBBBBB, buf, 0xE, 0xC, 0, "downloadThrobber", x + 5.0f, y + 5.0f);
}
