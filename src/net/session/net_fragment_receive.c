/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Slot {
    s32 f0;
    s32 total_pieces;
    u8 f8[8];
    s32 bytes_received;
    s32 piece_count;
} Slot;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_heap_free(s32 *);
extern void dme_lookup_handler(u8, u8, void *);
extern void *dme_find_assembly(s32, s32, s32, void *);
extern s32 net_clock_get();

typedef struct __attribute__((packed)) Rec {
    u8 f0[2];
    u16 f2;
    u8 f4[12];
    s32 f10;
} Rec;

/* Takes one piece of a split message: copies the payload that follows the 20-byte header in arg3
   into the matching reassembly slot and, once all pieces are in, calls the registered handler
   and frees the slot. Returns the number of bytes consumed (payload length + 0x14), or 2 when
   arg3 is NULL. */
s32 net_fragment_receive(s32 arg0, s32 arg1, s32 arg2, Rec *arg3) {
    Rec rec;
    void *sp20;
    u8 *slot;
    s32 consumed;

    consumed = 2;
    sp20 = NULL;
    if (arg3 != NULL) {
        rec = *arg3;
        slot = dme_find_assembly(arg0, arg1, arg2, &rec);
        if (slot != NULL) {
            s32 length;
            s32 total;

            libc_memcpy((u8 *) (*(s32 *)(slot + 0x30) + rec.f10), (u8 *)arg3 + 0x14, rec.f2);
            total = ((Slot *)slot)->bytes_received;
            ((Slot *)slot)->piece_count = ((Slot *)slot)->piece_count + 1;
            length = *(u16 *)((u8 *)&rec + 2);
            ((Slot *)slot)->bytes_received = total + length;
            net_clock_get(slot + 0x24, length);
            if (*(s32 *)(slot + 0x14) == *(s32 *)(slot + 0x4)) {
                dme_lookup_handler(slot[0x2C], slot[0x2D], &sp20);
                if (sp20 != NULL) {
                    ((void (*)(s32, s32, s32, s32))sp20)(*(s32 *)(slot + 0x18), *(s32 *)(slot + 0x1C), *(s32 *)(slot + 0x20), *(s32 *)(slot + 0x30));
                }
                dme_heap_free((s32 *)(slot + 0x30));
                *(s32 *)slot = 0;
            }
        }
        consumed = rec.f2 + 0x14;
    }
    return consumed;
}
