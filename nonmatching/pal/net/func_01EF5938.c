/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * December PAL wave update. The existing draft and verdict are retained.
 *
 * Best candidate p2.c, BYTES 16/116 (11 words), native PAL main net.text only. The hypothesis
 * was that using an explicit 64-byte label field, as suggested by the related template
 * initializer, and ordering its sibling fields by retail offsets would select the same
 * schedule. The dedicated label leaves the baseline byte result intact. Direct stores in
 * retail order and reordered chains enlarged the difference.
 *
 * At 0x28?0x34, EE-GCC allocates the constants 1, 14 and -256 to different registers. At
 * 0x3C?0x60 it schedules the clears and repeated color stores in different positions. A source
 * organization that changes these constant lifetimes and stores together would unblock
 * matching. Previous attempts have already explored extensive store permutations and profile
 * variants. The label copy uses func_01EEDCD0 with canonical D_0019C8F0, whose main PAL
 * address is 0x0019C970.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EF5938__pal nonmatching/pal/net/func_01EF5938.c --diff
 */
/* PAL SCES_532.85 near miss.
 * BYTES 16/116 (11 word differs). Copies the label and initializes the record. Constant registers and
 * independent store scheduling differ.
 * Both PAL relocations match. D_0019C8F0 maps to 0019C970 in PAL main. The float at +0xBC and record pointer
 * at +0xC0 retain their observed types.
 * Run python3 tools/check_func.py --version pal func_01EF5938__pal
 * nonmatching/pal/net/func_01EF5938.c --diff.
 */
#include "common.h"
extern void *func_01EEDCD0(void *,const void *,s32);
extern char D_0019C8F0[];
typedef struct {
    u8 pad00[0x2c]; s32 f2c; u32 f30; u8 pad34[0x80];
    s32 fb4, fb8; f32 fbc; void *fc0; s32 fc4, fc8, fcc, fd0;
    u32 fd4, fd8;
} NetworkDefaults59;
/* BC is a float parsed by EF3164; C0 is a record lookup pointer. Remaining differences are constant registers and independent store scheduling. */
/* Initializes a network record. */
void func_01EF5938__pal(NetworkDefaults59 *p)
{
    func_01EEDCD0((u8 *)p+0x38,D_0019C8F0,0x40);
    p->fd8=p->f30=p->fd4=0xff000000;
    p->fb4=14;
    p->fc4=p->fb8=1;
    p->fcc=p->f2c=-1;
    p->fd0=-256;
    p->fbc=0.0f;
    p->fc0=NULL;
}
