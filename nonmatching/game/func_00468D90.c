/* Not matching yet: SIZE ours 152 / disc 196. Packet field copies reuse the source and destination bases; retail advances the source and duplicates the destination.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00468D90 nonmatching/game/func_00468D90.c --diff
 */
#include "common.h"

typedef struct { u8 bytes[8]; } __attribute__((packed)) Type1;
extern u8 D_00171948[];
extern s32 func_00468C38(const s32 *);

/* Populate a state slot with selected packet fields and its checksum status. */
void func_00468D90(const s32 *packet, s32 group, s32 slot)
{
    s32 invalid = !func_00468C38(packet);
    u8 *record = D_00171948 + group * 0xD4 + slot * 0x20;
    const u8 *data = (const u8 *)packet;

    *(s32 *)(record + 0x50) = invalid;
    *(s32 *)(record + 0x34) = *(const s32 *)(data + 0x10);
    *(s32 *)(record + 0x38) = *(const s32 *)(data + 0x1C);
    *(s32 *)(record + 0x3C) = data[0x42];
    *(s32 *)(record + 0x40) = *(const s32 *)(data + 0x60);
    *(Type1 *)(record + 0x44) = *(const Type1 *)(data + 0x6C);
    *(s32 *)(record + 0x4C) = *(const s32 *)(data + 0x88);
}
