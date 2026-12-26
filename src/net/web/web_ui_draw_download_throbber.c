/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Renderer Renderer;

typedef struct {
    u8 pad0[0x10];
    void (*text)(Renderer *, s32, s32, char *, s32, s32, s32, char *, f32, f32);
    u8 pad14[0x30];
    void (*rect)(Renderer *, s32, s32, s32, s32, s32, s32, f32, f32, char *, f32, f32, f32);
} RendererMethods;

struct Renderer {
    RendererMethods *vt;
};

extern u32 web_download_throbber_frames;

extern char *libc_strcat(char *, const char *);
extern char *strcpy(char *, const char *);

/* Draws a box labeled "Downloading" whose trailing dots cycle every 15 frames. */
void web_ui_draw_download_throbber(Renderer *renderer, s32 id, f32 x, f32 y, f32 w, f32 h) {
    u32 ticks;
    RendererMethods *vt;
    char buf[0x20];
    u32 t15, t30, t45, t60;

    web_download_throbber_frames++;
    strcpy(buf, "Downloading");
    t15 = 15;
    if (web_download_throbber_frames > t15) {
        if (web_download_throbber_frames < 30) {
            libc_strcat(buf, ".");
            goto draw;
        }
    }
    ticks = web_download_throbber_frames;
    t30 = 30;
    if (ticks > t30) {
        if (ticks < 45) {
            libc_strcat(buf, "..");
            goto draw;
        }
    }
    t45 = 45;
    if (ticks > t45) {
        if (ticks < 60) {
            libc_strcat(buf, "...");
            goto draw;
        }
    }
    t60 = 60;
    web_download_throbber_frames = ticks > t60 ? 0 : ticks;
draw:
    vt = renderer->vt;
    vt->rect(renderer, id, 0xFF000000, 0xFF0000FF, 2, 0, 0, x, y, "downloadThrobber", w, h, 1000000.0f);
    vt = renderer->vt;
    vt->text(renderer, id, 0xFFBBBBBB, buf, 0xE, 0xC, 0, "downloadThrobber", x + 5.0f, y + 5.0f);
}
