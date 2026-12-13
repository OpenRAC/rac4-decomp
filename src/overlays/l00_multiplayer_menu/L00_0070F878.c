#include "common.h"

#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
#include "pal/request_761c88.h"
extern void *D_002233A4;
extern struct Context *D_00220D14;
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);

extern s32 D_L00_003F41E0[];
extern s32 D_003B1738[];
extern char D_00220B30[];
s32 D_00220B0C = -1;
extern s32 func_L00_00709AC8(PalRequest761C88 *request);
extern void func_L00_0070D440(void);
extern s32 func_L00_00778CF8(u8 *service, s32 action);
extern const char *func_0045E038(s32 id);
extern s32 func_0011D920(char *destination, const char *format, ...);
extern void func_L00_00708FC0(void);

s32 func_L00_0070F878(s32 send_request)
{
    u8 *service = *(u8 **)((u8 *)D_002233A4 + 0x60);
    PalConfirmationContext *context = (PalConfirmationContext *)D_00220D14;
    s32 result = 1;
    PalConfirmationPanel *panel;
    PalRequest761C88 request;

    if (send_request) {
        request.word_04 = 1;
        request.word_00 = D_L00_003F41E0[0];
        request.word_08 = D_003B1738[0];
        func_0011D920(request.text_1b, D_00220B30, D_00220B0C);
        result = func_L00_00709AC8(&request);
    }
    func_L00_0070D440();

    panel = context->panel;
    if (panel->methods->status(panel) == 0x1C) {
        s32 next_state = 0x1B;
        s32 done;

        service[0x168] = 0;
        do {
            done = func_L00_00778CF8(service, 0);
            if (!done) {
                const char *title = func_0045E038(0x2ED6);
                if (func_L00_00719A28(context, (s32)title, (s32)func_0045E038(0x3633),
                                      0x28, func_L00_00719EE8, 0, 0.6f, 0) == 0x20) {
                    next_state = 0xE;
                    func_L00_00708FC0();
                    done = 1;
                }
            }
        } while (!done);
        context->pending_state = next_state;
    }
    return result;
}
