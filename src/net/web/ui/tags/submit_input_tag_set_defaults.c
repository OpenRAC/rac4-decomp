/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    char _p0[0x10];
    s32 f10;
    char _p14[0x18];
    s32 f2C;
    s32 f30;
    char _p34[0x4];
    char f38[0x7C];
    s32 fB4;
    s32 fB8;
    s32 fBC[0x20];
    s32 f13C;
    char _p140[0x4];
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
} Type1;
extern void web_copy_string(char *, char *, s32);
extern void libc_memset(void *, s32, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern char D_0019DA80[];
extern s32 D_0019DA90[];
/* Sets a submit button's defaults: tag name, the label "Submit" and its colors. */
void submit_input_tag_set_defaults(Type1 *tag) {
    web_copy_string(tag->f38, D_0019DA80, 0x40);
    libc_memset(tag->fBC, 0, 0x80);
    memcpy(tag->fBC, D_0019DA90, 7);
    tag->fB4 = 0xE;
    tag->fB8 = 1;
    tag->f13C = 0;
    tag->f30 = 0xFF000000;
    tag->f2C = -1;
    tag->f14C = 0xFF000000;
    tag->f144 = -1;
    tag->f148 = -0x100;
    tag->f150 = 0xFF000000;
    tag->f10 = 1;
}
