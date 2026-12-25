/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 f8;
    u32 fC;
    u32 f10;
} Fragment;

typedef struct {
    void *f0;
    s32 f4;
} Piece;

typedef struct {
    Piece f0[8];
    s32 f40;
    s32 f44;
} Pieces;

extern u32 D_001B23C0[];
extern u32 D_001B23BC[];
extern u32 D_001B23C4[];
extern u8 D_00168B85[];

/* Puts a part at the end of the list while there is room. */
#define ADD_PIECE(list, data, size)              \
    if ((list).f44 < 8) {                        \
        (list).f0[(list).f44].f0 = (data);       \
        (list).f0[(list).f44].f4 = (size);       \
        (list).f40 += (size);                    \
        (list).f44++;                            \
    }

/* Sends a message of one class and kind through the caller's function: whole when it fits in a packet, otherwise in
 * numbered fragments. Returns 0, 2 for bad arguments, or what the function returned. */
s32 func_01EAAB18(u32 group, u32 kind, u8 *data, u32 size, s32 (*send)(Pieces *, void *), void *context) {
    Fragment fragment;
    Pieces pieces;
    u8 tag[2];
    s32 error;

    if (group >= D_001B23C0[0]) {
        return 2;
    }
    if (kind >= D_001B23BC[0]) {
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
    if (size > D_001B23C4[0]) {
        tag[0] = 0;
        tag[1] = 2;
        fragment.f4 = (size + (D_001B23C4[0] - 22 - 1)) / (D_001B23C4[0] - 22);
        fragment.f0 = group;
        fragment.f1 = kind;
        fragment.f8 = D_00168B85[0]++;
        fragment.fC = size;
        fragment.f10 = 0;
        for (fragment.f6 = 0; fragment.f6 < fragment.f4; fragment.f6++) {
            fragment.f2 = size - fragment.f10;
            if (fragment.f2 > D_001B23C4[0] - 22) {
                fragment.f2 = D_001B23C4[0] - 22;
            }
            pieces.f44 = 0;
            pieces.f40 = 0;
            ADD_PIECE(pieces, data + fragment.f10, fragment.f2);
            ADD_PIECE(pieces, &fragment, sizeof(fragment));
            ADD_PIECE(pieces, tag, 2);
            error = send(&pieces, context);
            if (error != 0) {
                return error;
            }
            fragment.f10 += fragment.f2;
        }
    } else {
        pieces.f44 = 0;
        pieces.f40 = 0;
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
