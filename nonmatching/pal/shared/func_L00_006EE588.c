/* Not matching yet: SIZE ours 176 / disc 188. Three scalar loads replace the packed load and unpacking. The argument and flag schedule also differs.
 * Reproduce with python tools/check_func.py --version pal func_L00_006EE588 nonmatching/pal/shared/func_L00_006EE588.c --diff
 */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/profile_001721E0.h"

typedef struct {
    u8 pad00[0x2F10];
    u8 slot;
    u8 pad2F11[0x31CD - 0x2F11];
    u8 tag;
    u8 flags;
} PositionSource;

typedef struct {
    f32 xyz[3];
    u8 tag;
    u8 slot;
    u8 flags;
    u8 pad;
} PositionMessage;

extern s32 D_002121B4;
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);

void func_L00_006EE588(PositionSource *source, const f32 *position, s32 a2, s8 a3, s32 a4) {
    PositionMessage message;
    u8 flags = source->flags;

    message.slot = source->slot;
    message.tag = source->tag;
    message.flags = flags;
    if (a2) {
        message.flags = flags | 0x40;
    }
    if (a4) {
        message.flags |= 0x20;
    }
    message.slot |= ((u32)(a3 + 1) << 4);
    message.xyz[0] = position[0];
    message.xyz[1] = position[1];
    message.xyz[2] = position[2];

    if (D_001721E0.f258 == 0) {
        const u8 *bytes = (const u8 *)&D_001721E0;
        func_01E9E270(bytes[0x7F8], *(const s32 *)(bytes + 8), -1, D_002121B4, sizeof(message), &message);
    }
}
