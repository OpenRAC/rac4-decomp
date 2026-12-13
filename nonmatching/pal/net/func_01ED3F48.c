/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 4/240 (4 words differ).
 * First differing words at +0x48, +0x50, +0x94, +0x98.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01ED3F48 nonmatching/pal/net/func_01ED3F48.c --diff
 */
#include "common.h"

extern void *func_0011A370(void *, const void *, u32);

typedef struct {
    u32 sequence;
    u32 length;
    u8 payload[0x1F8];
} PacketSlot;

typedef struct {
    u32 field0;
    u32 sequence;
    u32 count;
    PacketSlot slots[64];
} PacketWindow;

void func_01ED3F48(PacketWindow *window, u32 sequence, u8 *payload, u32 length)
{
    PacketSlot *slot;
    u32 delta;
    u32 index = sequence & 0x3F;
    u32 number = sequence & 0x1FFFFFFF;

    if (window == 0) {
        return;
    }
    slot = &window->slots[index];
    if (slot->length != 0) {
        delta = ((slot->sequence & 0x3F) - number) & 0x1FFFFFFF;
        if (delta - 1 <= 0x0FFFFFFD) {
            return;
        }
        slot->length = 0;
        window->count--;
    }
    if (sequence & 0x40000000) {
        index = window->sequence & 0x1FFFFFFF;
        delta = number - index;
        if (delta & 0x40) {
            window->sequence = sequence;
        }
    }
    slot->sequence = sequence;
    if (length == 0) {
        return;
    }
    if (length < sizeof(slot->payload) + 1) {
        func_0011A370(slot->payload, payload, length);
        slot->length = length;
        window->count++;
    }
}
