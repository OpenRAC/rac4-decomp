/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x54];
    s32 f54;
    u8 pad58[0x8];
} Type1;
extern void func_01EAECF0(s32 *);
extern Type1 D_001693D0;

/* Copies the 0x60-byte default record, then updates its flag at 0x54. */
void func_01EAE980(Type1 *a0) {
    *a0 = D_001693D0;
    func_01EAECF0(&a0->f54);
}
