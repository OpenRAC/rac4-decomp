/* PAL SCES_532.85 near miss.
 * SIZE 232/240. Two early exits use ordinary branches and the string clear and copy reuse one address.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00712EB8 nonmatching/pal/l00_multiplayer_menu/func_L00_00712EB8.c --diff
 */
#include "pal/request_761c88.h"

extern s32 func_0011D9A8(void *dst, const char *format, ...);
extern char *func_0011A9EC(char *dst, char *src);
extern void func_L00_007144E0(void);
extern s32 D_003B1738[];
extern char D_L00_00220BF8[];
extern char D_L00_00220C10[];
extern char D_L00_002234B8[];

u8 D_L00_00220BD4 = 0;
u8 D_L00_00220BD5 = 0;
s32 D_L00_00220BD8 = 0;
s32 D_L00_00220BDC = 0;
s32 D_L00_00220BE0 = 0;
s32 D_L00_00220BE4 = 0;
u8 D_L00_00220BE8 = 0;

/* Parse an R or G reply into the saved fields and consume the pending flag. */
s32 func_L00_00712EB8(s32 status, PalRequest761C88 *request)
{
    char *text;
    s32 count;

    func_L00_007144E0();
    if (status == 0 && D_L00_00220BD4 != 0 && request->word_08 == D_003B1738[0]) {
        text = request->text_1b;
        count = func_0011D9A8(text, D_L00_00220BF8, &D_L00_00220BDC);
        if (count == 1) {
            D_L00_00220BD5 = 1;
            D_L00_00220BD8 = 1;
        } else {
            count = func_0011D9A8(text, D_L00_00220C10, &D_L00_00220BE0, &D_L00_00220BE4);
            if (count == 2) {
                D_L00_00220BE8 = 0;
                D_L00_002234B8[0] = 0;
                if (((u8 *)request)[0x2D] == 0x3A) {
                    func_0011A9EC(D_L00_002234B8, (char *)request + 0x2E);
                    D_L00_00220BE8 = 1;
                }
                D_L00_00220BD8 = count;
                D_L00_00220BD5 = 1;
            } else {
                return 2;
            }
        }
        D_L00_00220BD4 = 0;
    }
    return 2;
}

/* December 8 PAL follow-up.
 * SIZE ours 232 / disc 240.
 * Separating the status guard and rewriting the copy tie the retained result. The gap remains
 * in two likely exits and separate clear/copy address materialization. A one-byte scratch
 * declaration is invalid for this copy. Establish capacity, termination and shared parser and
 * global contracts.
 */
