#include "common.h"
typedef s32 (*DialogPredicate)(void);
s32 func_L00_00719A28(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern void *D_002233A4;
extern struct Context *D_00220D14;

u8 D_002209E8 = 1;

extern s32 func_L00_00765498(void *data, char *name, char *detail, void *argument, s32 option);
extern const char *func_0045E038(s32 id);

/* Report a failed menu request when dialogs are enabled. */
s32 func_L00_00708EB8(char *name, char *detail, void *argument, s32 option)
{
    struct Context *context = D_00220D14;
    s32 result = func_L00_00765498(*(void **)((u8 *)D_002233A4 + 0x34), name, detail, argument, option);
    if (!result && D_002209E8) {
        const char *label = func_0045E038(0x12D3);
        func_L00_00719A28(context, (s32)label, (s32)func_0045E038(0x12D0), 4, 0, 0, 0.6f, 0);
    }
    return result;
}
