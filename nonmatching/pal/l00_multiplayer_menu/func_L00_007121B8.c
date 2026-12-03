/* PAL SCES_532.85 near miss.
 * SIZE ours 256 / disc 248. The two request-state globals use external declarations. Retail uses GP-relative loads; the isolated C draft emits full addresses.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007121B8 nonmatching/pal/l00_multiplayer_menu/func_L00_007121B8.c --diff
 */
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
extern s32 D_L00_003F41E8[];
extern char D_L00_00220BF0[];
extern s32 func_0011D920(s8 *dst, s8 *format, ...);
extern s32 func_L00_0070D8B0(PalRequest761C88 *);
extern void func_L00_00711010(void);

extern s32 D_L00_00220BCC;
extern s32 D_L00_00220BC4;

/* Submit the slot id and clear that slot once it is found. */
s32 func_L00_007121B8(s32 id)
{
    PalRequest761C88 request;
    s32 index;
    s32 result;
    Slot *slot;

    index = 0;
    result = 0;
    if (id != D_003B1738[0].id) {
        do {
            index++;
            if (index >= 5) {
                break;
            }
        } while (id != D_003B1738[index].id);
    }
    if (index == 5) {
        index = -1;
    }
    if (index != -1) {
        request.word_00 = D_L00_003F41E8[0];
        request.word_04 = 1;
        request.word_08 = id;
        func_0011D920((s8 *)request.text_1b, (s8 *)D_L00_00220BF0, D_L00_00220BCC);
        result = func_L00_0070D8B0(&request);
        slot = &D_003B1738[index];
        slot->f24 = -1;
        slot->id = -1;
        slot->f4 = 0;
        slot->f8 = 0;
        slot->fC = -1;
        slot->name[0] = 0;
        slot->f20 = 0;
        slot->f28 = D_L00_00220BC4;
        func_L00_00711010();
    }
    return result;
}
