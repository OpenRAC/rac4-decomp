/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"

#include "pal/multiplayer_menu.h"
extern u8 D_L00_00220A98;
extern const char *func_0045E850(s32);
extern s32 func_L00_0070C228(void *, s32);
extern s32 func_L00_0077EF00(void *, void *, s32);

/* Submit the menu request and retry when the dialog returns eight. */
s32 func_L00_0070C470(s32 index, s32 option) {
    u8 request[16];
    void *service = *(void **)((u8 *)D_002234A4 + 0x64);
    struct Context *ctx = D_00220DD4;
    s32 result;
    s32 finished;
    const char *title;
    const char *detail;

    result = func_L00_0070C228(request, index);
    if (result) {
        do {
            result = func_L00_0077EF00(service, request, option);
            finished = 1;
            if (!result && D_L00_00220A98) {
                title = func_0045E850(0x2ED6);
                detail = func_0045E850(0x130E);
                if (func_L00_0071D890(0.6f, ctx, (s32)title, (s32)detail, 24, NULL, 0, 0) == 8) {
                    finished = 0;
                }
            }
        } while (finished == 0);
    } else {
        title = func_0045E850(0x2ED6);
        detail = func_0045E850(0x118F);
        func_L00_0071D890(0.6f, ctx, (s32)title, (s32)detail, 4, NULL, 0, 0);
    }
    return result;
}
