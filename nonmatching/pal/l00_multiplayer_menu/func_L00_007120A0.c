/* PAL SCES_532.85 near miss.
 * SIZE 264/276. The comparison and the slot table use different registers, and the scan omits a copy.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007120A0 nonmatching/pal/l00_multiplayer_menu/func_L00_007120A0.c --diff
 */
#include "pal/global_002234A4.h"
#include "pal/request_761c88.h"

typedef struct Slot {
    s32 id;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s32 fC;
    u8 name[16];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

extern Slot D_003B1738[];
extern void func_L00_007144E0(void);
extern s32 func_L00_00712798(s32 id);
extern s32 func_L00_00712568(s32 id, u32 first, u32 second, s32 with_text, const char *text);
extern char D_L00_002234B8[];

s32 D_L00_00220BD8 = 0;
s32 D_L00_00220BE0 = 0;
s32 D_L00_00220BE4 = 0;
u8 D_L00_00220BE8 = 0;

/* On status 2, submit the saved reply when its id is one of the five slots. */
s32 func_L00_007120A0(s32 status, PalRequest761C88 *request)
{
    s32 result;
    s32 ok;
    s32 id;
    s32 cur;
    s32 same;
    Slot *slot;
    s32 want;
    s32 found;

    result = 1;
    func_L00_007144E0();
    if (status == 2) {
        ok = 0;
        id = D_003B1738[0].id;
        if (id != -1) {
            ok = result;
        }
        if (ok != 0) {
            cur = *(s32 *)*(void **)((u8 *)D_002234A4 + 0x34);
            same = 0;
            if (cur != -1) {
                same = cur == id;
            }
            if (same != 0) {
                want = request->word_08;
                slot = D_003B1738;
                found = 0;
                do {
                    s32 slot_id = slot->id;
                    slot++;
                    found = slot_id == want;
                } while (slot < D_003B1738 + 5 && found == 0);
                if (found != 0) {
                    if (D_L00_00220BD8 == 1) {
                        func_L00_00712798(want);
                    } else if (D_L00_00220BD8 == 2) {
                        func_L00_00712568(want, D_L00_00220BE0, D_L00_00220BE4, D_L00_00220BE8, D_L00_002234B8);
                    }
                }
            }
        }
        result = 2;
    }
    return result;
}
