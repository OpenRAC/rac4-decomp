/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss.
 * BYTES 16/228 (16 words differ). The register save area is allocated in the opposite order.
 * The clamp now follows the retail branch and uses defined 32-bit subtraction.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0071D9E8 nonmatching/pal/l00_multiplayer_menu/func_L00_0071D9E8.c --diff
 */
#include "pal/dialog_71d890.h"

extern void func_L00_0071AB38(void *);
extern void func_L00_0071AB68(u8 *, char *);
extern void func_L00_0071EA40(void *, s32);
extern void func_L00_0071ACC0(void *, s32);
extern void func_L00_0071D6E8(struct Context *, s32, PalDialogPredicate);
extern s32 func_L00_0071AB60(void *);

/* Run the menu object's update, temporarily replacing the byte at +0x278. */
s32 func_L00_0071D9E8(struct Context *context, const char *unused1, char *text, s32 unused3,
                       s32 t0, s32 t1, s32 t2, PalDialogPredicate predicate, u8 byte) {
    void *child;
    s32 value;
    s32 clamped;
    u8 old;

    child = *(void **)((u8 *)context + 0x100);
    if (child != 0) {
        func_L00_0071AB38(child);
        func_L00_0071AB68(child, text);
        func_L00_0071EA40(child, t1);
        value = (s32)((u32)t0 - 1);
        clamped = value < 0xC8 ? value : 0xC7;
        *(s32 *)((u8 *)child + 0x358) = clamped;
        func_L00_0071ACC0(child, t2);
        old = *(u8 *)((u8 *)child + 0x278);
        *(u8 *)((u8 *)child + 0x278) = byte;
        func_L00_0071D6E8(context, 0x27, predicate);
        *(u8 *)((u8 *)child + 0x278) = old;
        return func_L00_0071AB60(child);
    }
    return 0;
}
