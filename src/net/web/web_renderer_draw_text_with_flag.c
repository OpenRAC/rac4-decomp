/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebRendererMethods WebRendererMethods;
typedef struct { WebRendererMethods *vt; } WebRenderer;
struct WebRendererMethods {
    char _p0[0x10];
    s32 (*draw_text)();
};
/* Forwards a chosen subset of its arguments to the drawing interface's text method (slot 0x10). */
s32 web_renderer_draw_text_with_flag(WebRenderer *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    return arg0->vt->draw_text(arg0, arg1, arg4, arg6, arg7, arg8, arg9, arg10);
}
