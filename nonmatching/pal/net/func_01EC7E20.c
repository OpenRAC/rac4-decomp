/* cflags: @ee32-040921 -Os -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 928 / disc 904.
 *
 * Guarded draft with complete remaining-length and output-capacity checks.
 *
 * Best checked archival draft is p4.c, stock PAL SIZE ours 928 / disc 904. It uses EE-GCC 3.2 at -Os, a typed nine-argument notice callback, explicit remaining-length checks, and proof-sized local arrays. p1 at -O2 emitted 956 bytes. Splitting the bitmap load into its two original paths and peeling both bit walks gave 1052 bytes in p2. Using an end pointer in place of the remaining-length counter gave 956 bytes in p3 with different instructions. Four stock checks ran.
 *
 * The PAL dispatcher 01EC5A10 calls the selected handler with session, opcode, payload, and payload length. The receive path 01EC5888 checks the outer record against available bytes. This does not independently establish that the internal bitmap-selected fields or the final counted halfwords fit the payload. PAL 01EC7E20 does not condition those advances or the final copy on the available length. The final stack region from +0x130 to +0x920 holds 0x7F0 bytes and the input declares a 16-bit halfword count. Matching that path requires producer/dispatcher proof of both the count limit and remaining input. This archive keeps bounded copies and returns status 2 when an internal field is truncated or the halfword output array would overflow.
 *
 * PAL 01EC4318 copies options +0x50 to session +0xB8 and options +0x38 to session +0xA0. The sibling 01EC85B8 calls the same slot with the same nine ABI positions, including the final opcode on the caller's stack. The candidate uses a local typed view pending an extension to NetSession and NetSessionOptions. The identity of actual option providers and their buffer-lifetime expectations remain adoption blockers. There are no direct data relocations in this body. Both loops and the direct calls were reconstructed from the complete native extent. The 49 physical PAL copies were already found identical during selection.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EC7E20 nonmatching/pal/net/func_01EC7E20.c --diff
 */
#include "common.h"

typedef void (*SessionBitmapNotice)(u8 *context, s32 peer, s32 state,
                                    u8 *bitmap, u32 bitmapLength, u16 base,
                                    u16 *values, u16 count, s32 event);

typedef struct {
    u32 index;
    u8 pad04[0x9C];
    u8 *noticeContext;
    u8 padA4[0x14];
    SessionBitmapNotice notice;
} SessionBitmapReceiver;

extern s32 func_01EA9800(u8 *src, u8 *value);
extern s32 func_01EA9850(u8 *src, u16 *value);
extern s32 func_01EA98C0(u8 *src, u32 *value);
extern void func_01EABCD0(s32 value);
extern s32 func_01EC51F8(u32 index);
extern void *func_0011A370(void *to, const void *from, u32 size);

/* Consume optional state changes and deliver the decoded bitmap notice. */
s32 func_01EC7E20(SessionBitmapReceiver *receiver, s32 opcode, u8 *packet, u32 length)
{
    u16 base = 0;
    u16 status[3];
    u8 bitmap[0x80];
    u16 values[0x7F0 / sizeof(u16)];
    u32 bitsLength = 0;
    u32 flags;
    u32 mode;
    u32 i;
    u32 bit;
    u8 ignoredByte;
    u32 value;
    u32 skipped;
    u8 *cursor;

    if (length == 0)
        return 2;
    flags = *packet;
    cursor = packet + 1;
    length--;
    if (flags & 2) {
        if (length < 7)
            return 2;
        func_01EA9800(cursor++, &ignoredByte);
        func_01EA9800(cursor++, &ignoredByte);
        func_01EA9800(cursor++, &ignoredByte);
        func_01EA9800(cursor++, &ignoredByte);
        func_01EA9800(cursor++, &ignoredByte);
        func_01EA9800(cursor++, &ignoredByte);
        func_01EA9800(cursor++, &ignoredByte);
        length -= 7;
    }
    if (flags & 4) {
        if (length < 4)
            return 2;
        func_01EA98C0(cursor, &value);
        cursor += 4;
        length -= 4;
        func_01EABCD0((s32)value);
    }
    if (flags & 0x18) {
        if (length == 0)
            return 2;
        mode = *cursor++;
        length--;
        bitsLength = mode & 0x7F;
        if (bitsLength == 0)
            return 2;
        if (mode & 0x80) {
            if (length < 2)
                return 2;
            func_01EA9850(cursor, &base);
            cursor += 2;
            length -= 2;
        }
        if (length < bitsLength)
            return 2;
        func_0011A370(bitmap, cursor, bitsLength);
        cursor += bitsLength;
        length -= bitsLength;
    }
    if (flags & 8) {
        for (i = 0; i < bitsLength; i++) {
            for (bit = 0; bit < 8; bit++) {
                if (bitmap[i] & (1U << bit)) {
                    if (length < 4)
                        return 2;
                    func_01EA98C0(cursor, &skipped);
                    cursor += 4;
                    length -= 4;
                }
            }
        }
    }
    if (flags & 0x10) {
        for (i = 0; i < bitsLength; i++) {
            for (bit = 0; bit < 8; bit++) {
                if (bitmap[i] & (1U << bit)) {
                    if (length < 6)
                        return 2;
                    func_01EA9850(cursor, &status[0]);
                    func_01EA9850(cursor + 2, &status[1]);
                    func_01EA9850(cursor + 4, &status[2]);
                    cursor += 6;
                    length -= 6;
                }
            }
        }
    }
    if (flags & 0x20) {
        u8 noticeBits[0x80];
        u16 count;
        u32 index;

        if (length == 0)
            return 2;
        mode = *cursor++;
        length--;
        bitsLength = mode & 0x7F;
        if (bitsLength == 0)
            return 2;
        base = 0;
        if (mode & 0x80) {
            if (length < 2)
                return 2;
            func_01EA9850(cursor, &base);
            cursor += 2;
            length -= 2;
        }
        if (length < bitsLength + 2)
            return 2;
        func_0011A370(noticeBits, cursor, bitsLength);
        cursor += bitsLength;
        length -= bitsLength;
        func_01EA9850(cursor, &count);
        cursor += 2;
        length -= 2;
        if (count > sizeof(values) / sizeof(values[0]) || length < (u32)count * sizeof(u16))
            return 2;
        func_0011A370(values, cursor, (u32)count * sizeof(u16));
        if (receiver->notice != NULL) {
            index = receiver->index;
            receiver->notice(receiver->noticeContext, 0, 0, noticeBits, bitsLength,
                             base, values, count, 0xB);
            if (func_01EC51F8(index) == 0)
                return 0xCB23;
        }
    }
    return 0;
}
