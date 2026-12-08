/* Not matched: PAL SCES_532.85.
 * Exact, but only with one-line ternary macros (UP1..UP8).
 * Matches only with the nested one-line ternary macros UP1..UP8, which expand the eight-step owner walk into eight
 * nested ternaries; the equivalent bounded loop (`for (k = 0; k < 8 && OWNER(o) != NULL; k++) o = OWNER(o);`)
 * gives SIZE ours 296 / disc 340 instead of retail's unrolled beql/movz chain.
 * Reproduce: python3 tools/check_func.py --version pal func_0042BCC0 nonmatching/pal/game/func_0042BCC0.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

s32 D_0021E8D0 = 0;
s32 D_0021E8D4 = 0;
extern s32 D_0021DE40;
extern u8 *func_0046C1F0(s32 classId, s32 flags);
#define OWNER(p) (*(u8 **)((p) + 0xB8))
#define UP1(p) (OWNER(p) ? OWNER(p) : (p))
#define UP2(p) (OWNER(p) ? UP1(OWNER(p)) : (p))
#define UP3(p) (OWNER(p) ? UP2(OWNER(p)) : (p))
#define UP4(p) (OWNER(p) ? UP3(OWNER(p)) : (p))
#define UP5(p) (OWNER(p) ? UP4(OWNER(p)) : (p))
#define UP6(p) (OWNER(p) ? UP5(OWNER(p)) : (p))
#define UP7(p) (OWNER(p) ? UP6(OWNER(p)) : (p))
#define UP8(p) (OWNER(p) ? UP7(OWNER(p)) : (p))

/* Clears D_0021E8D0 when D_0021E8D4 > D_0021DE40, spawns class 0x1897, links it to the top of source's 0xB8 owner
 * chain (eight levels at most), copies source quadword 0x10, fills the state block, then counts the spawn. */
u8 *func_0042BCC0(u8 *source, u128 value, s32 unused, s32 arg3, f32 scale, s32 arg4, s32 arg5)
{
    u8 *object;
    u8 *state;

    if (D_0021E8D4 > D_0021DE40)
        D_0021E8D0 = 0;
    object = func_0046C1F0(0x1897, 0x20);
    if (object != NULL) {
        *(f32 *)(object + 0x70) = *(f32 *)(*(u8 **)(object + 0x24) + 0x24) * 0.5f;
        *(s32 *)(object + 0x98) = 0;
        object[0x30] = *(u16 *)(object + 0x32) = 0xFF;
        state = *(u8 **)(object + 0xAC);
        *(u8 **)(object + 0xB8) = UP8(source);
        object[0x20] = 0;
        *(u128 *)(object + 0x10) = *(u128 *)(source + 0x10);
        *(s32 *)(state + 0x4) = arg4;
        *(u128 *)(state + 0x10) = value;
        *(f32 *)(state + 0x0) = scale;
        *(s16 *)(state + 0x8) = arg3;
        *(s16 *)(state + 0xA) = arg5;
        *(s32 *)(state + 0xC) = 0;
        D_0021E8D4 = D_0021DE40;
        D_0021E8D0++;
    }
    return object;
}
