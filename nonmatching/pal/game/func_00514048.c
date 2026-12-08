/* cflags: -fno-strength-reduce */
/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 164 / disc 168.
 *
 * The cursor visits exactly nine slots. The lookup uses the signed low
 * halfword of the ID. The release uses a fresh full-word read before that slot
 * is cleared. The loop counter and branch delay slots still differ from retail.
 *
 * Both call sites stay at their native offsets. The positional audit verifies
 * 31 of 32 references, with no unresolved targets. The remaining lookup at
 * frontbin 00453F70 is paired with main 004546C8 in the frontend catalogue and
 * has the same normalized body. The audit has no mapped C owner for that
 * frontbin binding. The release uses the mapped C owner func_004E1AE8.
 * There are no data relocations.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_00514048 \
 *   nonmatching/pal/game/func_00514048.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    void *owner;
} SlotObject;

typedef struct {
    s32 id[9];
    void *owner[9];
} SlotList;

typedef struct {
    u8 pad0000[0x2D30];
    SlotList slots;
    u8 pad2D78[0x178];
    void *owner;
} Container;

extern SlotObject *func_004546C8(s16 id);
extern void func_004E1AE8(s32 id);

void func_00514048(Container *container)
{
    u8 *slot = (u8 *)&container->slots;
    s32 i = 0;

    do {
        void *owner = *(void **)(slot + 0x24);
        SlotObject *object;
        s32 *id = (s32 *)slot;

        if (owner == NULL)
            owner = container->owner;
        object = func_004546C8((s16)*id);
        if (object != NULL && object->owner == owner && object->f10 != 0) {
            func_004E1AE8(*id);
            *id = -1;
        }
        ++i;
        slot += sizeof(*id);
    } while (i < 9);
}
