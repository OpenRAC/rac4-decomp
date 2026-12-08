/* cflags: @ee296 -O2 -G0 -fno-gcse */
/*
 * PAL SCES_532.85 near miss. SIZE ours 228 / disc 176.
 * Historical compiled precursor: BYTES 2/176 (2 words differ).
 *
 * The archive uses the byte-copy helper to read the group pointer. The precursor reversed operands in two address additions. The callback receives the
 * owner, group, and assigned index. Caller evidence is still needed for a complete packed
 * record and for the selected group and peer indices to fit the live arrays.
 *
 * The archive copies the group pointer from the modeled padding into a typed local. The
 * reported verdict belongs to the compiled precursor.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EBA5D0__pal nonmatching/pal/net/func_01EBA5D0.c --diff
 */
#include "pal/net_peers.h"

extern void *func_0011A370(void *out, const void *in, u32 size);

typedef struct PalNetPeerGroup {
    PalNetPeer **by_index;
    PalNetPeer *selected[3];
    u32 mode;
    s32 f14;
} PalNetPeerGroup;

typedef struct {
    u32 word;
} __attribute__((packed)) Packet;

extern s32 func_01EBC2E8(PalNetPeerState *, PalNetPeerGroup *, u16);

/* Insert an unassigned peer in the indicated group and update its selections. */
s32 func_01EBA5D0__pal(PalNetPeerState *owner, s32 raw_index, const Packet *input)
{
    u32 index = (u32)raw_index & 0xFFFF;
    s32 result = 2;

    if (owner != NULL) {
        PalNetPeerGroup *groups;
        Packet packet = *input;
        u16 assigned = owner->f1A4;

        func_0011A370(&groups, owner->pad188, sizeof(groups));
        if (groups != NULL) {
            PalNetPeerGroup *group = &groups[((u8 *)&packet)[2]];
            PalNetPeer **by_index = group->by_index;

            if (by_index[assigned] != NULL) {
                PalNetPeer **slot = &by_index[index];

                if (*slot == NULL) {


                    *slot = &owner->peers[index];
                    group->mode++;
                    result = func_01EBC2E8(owner, group, assigned);
                    if (result != 0) {
                        return result;
                    }
                }
            }
        }
        result = 0;
    }
    return result;
}
