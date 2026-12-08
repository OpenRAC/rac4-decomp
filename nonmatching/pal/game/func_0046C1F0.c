/* Not matched: PAL SCES_532.85.
 * BYTES 3/304 (2 words differ).
 * Retail leaves the delay slot of `bne $s1` empty (nop); ours fills it with the
 * gp flag load from the branch target and branches one word further.
 * Reproduce: python3 tools/check_func.py --version pal func_0046C1F0 nonmatching/pal/game/func_0046C1F0.c --diff
 */
#include "common.h"

typedef struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xA0 - 0x21];
    u32 xA0;
    u8 padA4[0xAC - 0xA4];
    void *xAC;
    u8 padB0[0x100 - 0xB0];
} Moby;

extern Moby *D_002227AC;
extern Moby *D_002227B0;
extern u32 D_0021DE40;
extern s32 D_00222790;
u8 D_0021F268__pal = 0;

extern void *func_004709D0(u32 size);
void func_0046C320(Moby *m, s32 id, s32 flag);
void func_00453E20(void *p, s32 v, s32 n);
int func_0046D5C0(void);
void func_0046D600(void);

/* Allocates a free moby slot, with optional zeroed extra memory of `size` bytes. */
Moby *func_0046C1F0(s32 id, u32 size)
{
    Moby *m;
    void *mem;

    m = D_002227AC;
    if (m < D_002227B0) {
        do {
            if (m->x20 >= 0xFE && D_0021DE40 >= m->xA0) {
                mem = 0;
                if (size != 0) {
                    mem = func_004709D0(size);
                }
                if (mem == 0 && size != 0) {
                    break;
                }
                if (m->x20 == 0xFF) {
                    m[1].x20 = 0xFF;
                }
                func_0046C320(m, id, 1);
                m->xAC = mem;
                if (size != 0) {
                    func_00453E20(mem, 0, size);
                }
                if (D_00222790 != 0) {
                    D_00222790--;
                }
                return m;
            }
            m++;
        } while (m < D_002227B0);
    }
    if (D_0021F268__pal) {
        func_0046D5C0();
        func_0046D600();
    }
    return 0;
}
