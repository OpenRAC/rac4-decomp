/* BYTES 213/376 (78 words differ).
 * The three copy loops are present; table addressing and loop register allocation differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00159AB0 nonmatching/core/func_00159AB0.c --diff
 */
#include "common.h"

extern void func_00159A00(s32, s32, void *);
extern u8 D_001C2040[];
extern s32 D_001CEBF0[], D_001CF858[], D_001CFAF8[], D_001D21E8[];

void func_00159AB0(s32 index, s32 *buffer)
{
    s32 bank = index;
    s32 row;
    s32 *src;
    s32 *dst;

    if (bank >= 40)
        bank = 0;
    else if (bank >= 20)
        bank -= 20;
    row = index * 24;

    func_00159A00(*(s32 *)(D_001C2040 + row + 0xC438 + row), 2, buffer);
    src = buffer;
    for (dst = D_001CEBF0; dst != D_001CF858; ++dst)
        *dst = *src++;

    func_00159A00(*(s32 *)(D_001C2040 + row + 0xC430 + bank * 24), 1, buffer);
    src = buffer;
    for (dst = D_001CF858; dst != D_001CFAF8; ++dst)
        *dst = *src++;

    func_00159A00(*(s32 *)(D_001C2040 + row + 0xC440 + bank * 24), 5, buffer);
    src = buffer;
    for (dst = D_001CFAF8; dst != D_001D21E8; ++dst)
        *dst = *src++;
}
