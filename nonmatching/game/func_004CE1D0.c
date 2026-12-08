/* BYTES 38/248 (14 words differ).
 * The explicit mask produces retail's shift-and-test sequence. Menu base,
 * addressing and entry-index branches still differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_004CE1D0 nonmatching/game/func_004CE1D0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
} Type2;

typedef struct {
    u8 pad0[8];
    Type2 *f8;
    u8 padC[0xC];
} Type3;

typedef struct {
    u8 pad0[0x244];
    Type3 *f244;
    u8 pad248[0x18];
    s32 f260, f264;
    u8 pad268[0x14];
    u32 f27C;
} Type1;

extern Type1 D_0030ECC0[];
extern u32 D_00171C08[];
typedef struct {
    s32 value;
    s32 flag;
} Entry;

typedef struct {
    s32 pad[2];
    Entry entries[10];
    s32 index;
    s32 pad5C;
    s32 count;
    s32 pad64[2];
    u8 disabled;
} Queue;

extern Queue D_0023A800[];
extern s32 func_00505B20(void);
extern s32 func_004CE088(u8 *);
extern s32 func_004CE428(s32);
extern s32 func_0045C850(Queue *, s32);
extern s32 func_0045C990(char *);

/* Select the active entry and refresh the details for its item. */
void func_004CE1D0(void)
{
    s32 player = func_00505B20();
    Type1 *menu = &D_0030ECC0[player];
    if (menu->f260 > 0) {
        s32 index = menu->f264;
        Type2 *item = (index < 0 ? (Type3 *)0 : &menu->f244[index])->f8;

        if (func_004CE088((u8 *)item)) {
            u32 id = func_004CE428(item->f8);
            {
                u32 mask = 1u << (id & 31);
                u32 word = D_00171C08[id >> 5];
                if (!(word & mask))
                    D_0030ECC0[player].f27C = id;
            }
            func_0045C850(D_0023A800, id);
            func_0045C990((char *)D_0023A800);
        }
    }
}
