/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 23/240 (13 words differ).
 * Separating the zero-length check from the upper bound recovers the retail extent and guard
 * shape. Saved-register placement and the mask/test sequence still differ. Requires a live
 * packet window and readable input for nonzero accepted lengths.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED3F48 nonmatching/pal/net/func_01ED3F48.c --diff
 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);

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

/* Inserts a packet in the receive window and replaces an older entry. */
void func_01ED3F48(PacketWindow *window, u32 sequence, u8 *payload, u32 length)
{
    PacketSlot *slot;
    u32 index = sequence & 0x3F;
    u32 number = sequence & 0x1FFFFFFF;

    if (window == 0) {
        return;
    }
    slot = &window->slots[index];
    if (slot->length != 0) {
        u32 delta = ((slot->sequence & 0x3F) - number) & 0x1FFFFFFF;
        if (delta - 1 <= 0x0FFFFFFD) {
            return;
        }
        slot->length = 0;
        window->count--;
    }
    if (sequence & 0x40000000) {
        u32 previous = window->sequence & 0x1FFFFFFF;
        u32 delta = number - previous;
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
