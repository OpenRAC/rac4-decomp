/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "names/pal/net.h"

extern char D_0019C8F0[];

typedef struct {
    u8 pad00[0x2c];
    s32 f2c;
    u32 f30;
    u8 pad34[0x80];
    s32 fb4, fb8;
    f32 fbc;
    void *fc0;
    s32 fc4, fc8, fcc, fd0;
    u32 fd4, fd8;
} ButtonDefaults;

/* Set the default button label, colors and layout. */
void func_01EF5938__pal(ButtonDefaults *p)
{
    web_copy_string((char *)p + 0x38, D_0019C8F0, 0x40);
    {
        s32 height = 14;
        s32 offset = -256;
        u32 color = 0xff000000;
        s32 enabled = 1;
        s32 empty = -1;

        p->fb8 = enabled;
        p->fbc = 0.0f;
        p->fc0 = NULL;
        p->f30 = color;
        p->f2c = empty;
        p->fd4 = color;
        p->fb4 = height;
        p->fc4 = enabled;
        p->fcc = empty;
        p->fd0 = offset;
        p->fd8 = color;
    }
}
