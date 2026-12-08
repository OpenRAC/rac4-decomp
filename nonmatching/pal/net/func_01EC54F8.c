/* cflags: @ee32-040921 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 4/284 (2 words differ).
 * The packed pair loads occur in reverse order at +0x88 and +0x8C. The natural two-word
 * aggregate argument is preserved. Confirm the canonical identity and extent of the PAL buffer
 * at 0x001B6A20 before integration.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EC54F8 nonmatching/pal/net/func_01EC54F8.c --diff
 */
#include "common.h"
#include "net_word_pair.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    s32 f0;
    u8 pad04[0xC];
    Type1 f10 __attribute__((packed));
    u16 f18;
    u8 pad1A[2];
    u32 f1C;
    u8 pad20[0x44];
    u16 f64;
    u8 pad66[2];
    u16 f68;
    u8 pad6A[0x22];
    u32 f8C[2];
} Type2;

typedef struct {
    u8 pad00[8];
    s32 f8;
} Type3;

extern u8 D_001B69A0[];
extern void *func_0011A518(void *out, s32 value, u32 size);
extern s32 func_01EC54F0(void);
extern s32 func_01EA0208(void);
extern s32 func_01EA9888(u8 *out, u32 value);
extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EA8C38(u8 *out, Type1 value);
extern s32 func_01EC5618(s32 peer, s32 kind, s32 target, u8 *data, s32 size, s32 flags);

/* Serializes a session record and queues it to the peer. */
s32 func_01EC54F8(Type2 *arg0, Type3 *arg1)
{
    u8 *cursor = D_001B69A0;
    u8 *record;
    s32 result = 2;

    if (arg0->f0 != arg1->f8)
        return result;
    result = 0xCB20;
    if (func_01EC54F0() != 0x20)
        return result;

    record = cursor;
    func_0011A518(cursor, 0, 0x20);
    func_01EA9888(cursor, arg0->f1C);
    cursor += 4;
    func_01EA9888(cursor, func_01EA0208());
    cursor += 4;
    func_01EA8C38(cursor, arg0->f10);
    cursor += 0x10;
    func_01EA9828(cursor, arg0->f18);
    cursor += 2;
    func_01EA9828(cursor, arg0->f64);
    cursor += 2;
    func_01EA9888(cursor, arg0->f68);
    result = func_01EC5618((s32)arg1, 0x16, 0xFFFF, record, 0x20, 0xC0);
    if (result != 0)
        return result;
    func_01EAB270(arg0->f8C);
    return 0;
}
