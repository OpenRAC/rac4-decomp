/* PAL SCES_532.85. BYTES 96/352 (38 words). Saved-register allocation, status branches and reply setup differ. The GP globals require ownership reconciliation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00713850 nonmatching/pal/l00_multiplayer_menu/func_L00_00713850.c --diff
 */
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/request_761c88.h"

extern s32 func_0011D9A8(void *, const char *, ...);
extern s32 func_0011D920(char *, const char *, ...);
extern const char *func_0045E850(s32);
extern void func_L00_00712AC8(s32, s32);
extern s32 func_L00_0070D8B0(PalRequest761C88 *);
extern const char D_L00_00220BF0[];
extern const char D_L00_00220C98[];
extern s32 D_003B1738[];
extern s32 D_003F41D0[];
u8 D_L00_00220BCA = 0;
s32 D_L00_00220BCC = 0;

/* Process an incoming request or prepare a reply for the active entry. */
s32 func_L00_00713850(s32 status, PalRequest761C88 *request)
{
    char message[256];
    PalRequest761C88 reply;
    s32 parsed;
    s32 result = 1;
    void *state = *(void **)((u8 *)D_002234A4 + 0x34);
    struct Context *context = D_00220DD4;
    if (status == result) {
        if (func_0011D9A8(request->text_1b, D_L00_00220BF0, &parsed, state) == result) {
            s32 id = request->word_08;
            func_0011D920(message, func_0045E850(0x340a), request->text_0c);
            if (func_L00_0071D890(0.6f, context, (s32)func_0045E850(0x33fe), (s32)message, 3, func_L00_0071DD50, 0, 0) == result)
                func_L00_00712AC8(id, parsed);
        }
        D_L00_00220BCA = 0;
        return 2;
    }
    if (status != 0) {
        s32 active = D_003B1738[0];
        s32 valid = 0;
        if (active != -1)
            valid = result;
        if (valid) {
            s32 id = request->word_08;
            if (id != active) {
                reply.word_08 = id;
                reply.word_00 = D_003F41D0[1];
                reply.word_04 = result;
                func_0011D920(reply.text_1b, D_L00_00220C98, D_L00_00220BCC, (u8 *)state + 4);
                func_L00_0070D8B0(&reply);
            }
            return 2;
        }
        if (D_L00_00220BCA == 0) {
            D_L00_00220BCA = result;
            result = 0;
        }
    }
    return result;
}
