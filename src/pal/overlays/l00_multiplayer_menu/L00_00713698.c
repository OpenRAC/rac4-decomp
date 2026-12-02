#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
#include "pal/request_761c88.h"

extern s32 D_L00_003F41E0[];
extern s32 D_003B1738[];
extern char D_L00_00220BF0[];
s32 D_L00_00220BCC = -1;
extern s32 func_L00_0070D8B0(PalRequest761C88 *request);
extern void func_L00_00711260(void);
extern s32 func_L00_0077E0D0(u8 *service, s32 action);
extern const char *func_0045E850(s32 id);
extern s32 func_0011D920(char *destination, const char *format, ...);
extern void func_L00_0070CDA8(void);

s32 func_L00_00713698(s32 send_request)
{
    u8 *service = *(u8 **)((u8 *)D_002234A4 + 0x60);
    PalConfirmationContext *context = (PalConfirmationContext *)D_00220DD4;
    s32 result = 1;
    PalConfirmationPanel *panel;
    PalRequest761C88 request;

    if (send_request) {
        request.word_04 = 1;
        request.word_00 = D_L00_003F41E0[0];
        request.word_08 = D_003B1738[0];
        func_0011D920(request.text_1b, D_L00_00220BF0, D_L00_00220BCC);
        result = func_L00_0070D8B0(&request);
    }
    func_L00_00711260();

    panel = context->panel;
    if (panel->methods->status(panel) == 0x1C) {
        s32 next_state = 0x1B;
        s32 done;

        service[0x168] = 0;
        do {
            done = func_L00_0077E0D0(service, 0);
            if (!done) {
                const char *title = func_0045E850(0x2ED6);
                if (func_L00_0071D890(context, (s32)title, (s32)func_0045E850(0x3633),
                                      0x28, func_L00_0071DD50, 0, 0.6f, 0) == 0x20) {
                    next_state = 0xE;
                    func_L00_0070CDA8();
                    done = 1;
                }
            }
        } while (!done);
        context->pending_state = next_state;
    }
    return result;
}
