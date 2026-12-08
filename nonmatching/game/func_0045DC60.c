/* Not matching yet: SIZE ours 420 / disc 412. Guard and timestamp update scheduling differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0045DC60 nonmatching/game/func_0045DC60.c --diff
 */
#include "common.h"

typedef struct { u16 f0, f2; u32 f4, f8; } Ent;
typedef struct { u8 pad[12]; u16 fC; u16 padE; } Type1;

extern Ent D_001F1400[];
extern u8 D_002214D0[];
extern s32 D_0021F358;
extern s32 D_00221388, D_00221534, D_00221380, D_0021DE10;
extern u32 D_0021DA70;
extern Type1 *D_00221384;
extern s32 func_0045E360(s32);
typedef struct Type7 Type7;
extern u32 func_0048A120(s32, s32, s32, Type7 *, u32);
extern s32 func_0048A230(s32, s32, s32 *);

/* Request a timed entry, updating its count, timestamp and level bits on success. */
s32 func_0045DC60(s16 id, s16 slot)
{
    s32 status[4];
    Ent *entry;
    u16 index;
    u32 time;

    if (D_0021F358 <= 0 || func_0048A230((s32)D_002214D0, D_00221388, status)) {
        return 0;
    }
    if (D_00221534 - D_00221380 < 61) {
        return 0;
    }
    entry = &D_001F1400[slot];
    if (entry->f0) {
        return 0;
    }
    index = D_00221384[func_0045E360(id)].fC & 0x7FFF;
    D_00221388 = func_0048A120((s32)D_002214D0, index, 2, 0, D_00221384[func_0045E360(id)].fC >> 15);
    if (!func_0048A230((s32)D_002214D0, D_00221388, status)) {
        return 0;
    }
    D_00221380 = D_00221534;
    if (slot >= 0) {
        if (entry->f0 < 0xFFFF) {
            ++entry->f0;
        }
        time = D_0021DA70;
        if (entry->f4 < time) {
            entry->f4 = time;
        }
        entry->f8 |= (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
    }
    return 1;
}
