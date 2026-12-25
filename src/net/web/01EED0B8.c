/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Renderer Renderer;

typedef struct {
    u8 pad0[0xC];
    void (*frame)(Renderer *, s32, s32, char *, f32, f32, f32, f32, f32, f32);
    void (*text)(Renderer *, s32, s32, char *, s32, s32, s32, char *, f32, f32);
    u8 pad14[0x30];
    void (*rect)(Renderer *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
} RendererMethods;

struct Renderer {
    RendererMethods *vt;
};

extern char D_0019BFD0[];
extern char D_0019BFF0[];
extern char D_0019BFF8[];

extern void *libc_memset(void *, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);

/* Draws a framed box with a centered line of text formatted from the two numbers `b` and `a`,
   probably download progress. */
void func_01EED0B8(Renderer *renderer, s32 id, s32 a, s32 b, s32 x, s32 y, s32 w, s32 h) {
    char buf[0x40];
    s32 length;
    RendererMethods *vt;
    f32 fw = w;
    f32 fx = x;
    f32 fy = y;
    f32 fh = h;

    vt = renderer->vt;
    vt->rect(renderer, id, -0x100, 0xFF000000, 1, 0, 0, 0, fx, fy, fw, fh, 100000.0f);
    vt = renderer->vt;
    vt->frame(renderer, id, -0x100, D_0019BFD0, fx, fy, fx + fw, fy + fh, 100000.0f, 2.0f);
    libc_memset(buf, 0, 0x40);
    libc_sprintf(buf, D_0019BFF8, b, a);
    length = libc_strlen(buf);
    renderer->vt->text(renderer, id, -1, buf, length, 0xC, 1, D_0019BFF0, fx + (f32)(w / 2), fy + (f32)(h / 2));
}
