/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 kind;
    u16 size;
    u16 f4;
    u16 fragment_index;
    u8 sequence;
    u32 total_size;
    u32 offset;
} DmeFragmentHeader;

typedef struct {
    void *f0;
    s32 f4;
} DmePiece;

typedef struct {
    DmePiece f0[8];
    s32 total_size;
    s32 piece_count;
} DmePieceList;

extern u32 dme_message_classes_full[];
extern u32 dme_channels_per_class_full[];
extern u32 dme_packet_capacity_full[];
extern u8 dme_fragment_sequence[];

/* Puts a part at the end of the list while there is room. */
#define ADD_PIECE(list, data, size)              \
    if ((list).piece_count < 8) {                        \
        (list).f0[(list).piece_count].f0 = (data);       \
        (list).f0[(list).piece_count].f4 = (size);       \
        (list).total_size += (size);                    \
        (list).piece_count++;                            \
    }

/* Sends a message of one class and kind through the caller's function: whole when it fits in a packet, otherwise in
 * numbered fragments. Returns 0, 2 for bad arguments, or what the function returned. */
s32 dme_send_fragmented(u32 group, u32 kind, u8 *data, u32 size, s32 (*send)(DmePieceList *, void *), void *context) {
    DmeFragmentHeader fragment;
    DmePieceList pieces;
    u8 tag[2];
    s32 error;

    if (group >= dme_message_classes_full[0]) {
        return 2;
    }
    if (kind >= dme_channels_per_class_full[0]) {
        return 2;
    }
    if (data == 0) {
        return 2;
    }
    if (size == 0) {
        return 2;
    }
    if (send == 0) {
        return 2;
    }
    if (size > dme_packet_capacity_full[0]) {
        tag[0] = 0;
        tag[1] = 2;
        fragment.f4 = (size + (dme_packet_capacity_full[0] - 22 - 1)) / (dme_packet_capacity_full[0] - 22);
        fragment.f0 = group;
        fragment.kind = kind;
        fragment.sequence = dme_fragment_sequence[0]++;
        fragment.total_size = size;
        fragment.offset = 0;
        for (fragment.fragment_index = 0; fragment.fragment_index < fragment.f4; fragment.fragment_index++) {
            fragment.size = size - fragment.offset;
            if (fragment.size > dme_packet_capacity_full[0] - 22) {
                fragment.size = dme_packet_capacity_full[0] - 22;
            }
            pieces.piece_count = 0;
            pieces.total_size = 0;
            ADD_PIECE(pieces, data + fragment.offset, fragment.size);
            ADD_PIECE(pieces, &fragment, sizeof(fragment));
            ADD_PIECE(pieces, tag, 2);
            error = send(&pieces, context);
            if (error != 0) {
                return error;
            }
            fragment.offset += fragment.size;
        }
    } else {
        pieces.piece_count = 0;
        pieces.total_size = 0;
        tag[0] = group;
        tag[1] = kind;
        ADD_PIECE(pieces, data, size);
        ADD_PIECE(pieces, tag, 2);
        error = send(&pieces, context);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}
