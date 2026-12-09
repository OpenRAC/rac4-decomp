/* Not matching yet: BYTES 14/124 (5 words differ). Packed descriptor store uses a materialized base instead of the mixed absolute and GP-relative stores.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0045C6E8 nonmatching/game/func_0045C6E8.c --diff
 */
#include "common.h"

typedef struct {
    u8 *ptr;
    const void *other;
} __attribute__((packed)) Type1;
typedef struct {
    u32 f0;
    u16 f4;
} Type2;

extern const u8 D_0021EEB8[];
extern const Type2 D_0021EEC0[];
extern char D_00171830[];
extern void func_001579F0(u8 *);
extern void func_0045F498(char *, s32, Type1 *);
s32 D_002212A8 = 0;
Type1 D_002212A0 = {0, 0};

/* Initialize the descriptor, copy the identifier and apply the configuration. */
void func_0045C6E8(void)
{
    union {
        Type2 value;
        u8 bytes[32];
    } local;

    if (!D_002212A8) {
        Type1 descriptor;
        descriptor.ptr = local.bytes;
        descriptor.other = D_0021EEB8;
        D_002212A8 = 1;
        D_002212A0 = descriptor;
    }
    local.value.f0 = D_0021EEC0[0].f0;
    local.value.f4 = D_0021EEC0[0].f4;
    func_001579F0(local.bytes + 5);
    func_0045F498(D_00171830, 2, &D_002212A0);
}
