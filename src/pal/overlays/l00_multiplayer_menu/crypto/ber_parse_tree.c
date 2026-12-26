/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00517888. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct N {
    long len;
    u8 *data;
    s32 fC;
    s32 tag;
    u8 flags;
    u8 hdrlen;
    u8 f16;
    u8 f17;
    struct N *parent;
    struct N *next;
    struct N *child;
    s32 f24;
} N;

typedef struct S {
    u32 count;
    u32 cap;
    N *nodes;
    s32 flags;
} S;

extern s32 ber_node_alloc_ntsc(S *, s32 *);
extern s32 ber_read_header_menu(N *, u8 *, s32);

/* Parses BER encoded data into a tree of nodes in the node table, linking parents, siblings and
   children. Stores the bytes used and returns 0 or an error status. */
s32 ber_parse_tree(S *ctx, u8 *buf, long length, long *outlen) {
    s32 idx;
    u8 *p = buf;
    u8 *limit = p + (s32)length;
    u8 *end = limit;
    N *previous = 0;
    s32 state = 1;
    s32 indef = 0;
    s32 descend = 1;
    s32 prev = -1;
    N *node;
    N *parent;
    s32 constructed;
    s32 nindef;

    for (;;) {
        switch (state) {
        case 1:
            state = ber_node_alloc_ntsc(ctx, &idx);
            if (state != 0) {
                goto done;
            }
            node = &ctx->nodes[idx];
            state = ber_read_header_menu(node, p, end - p);
            if (state != 0) {
                goto done;
            }
            nindef = node->flags & 2;
            constructed = node->flags & 0x20;
            p += node->hdrlen;
            if (prev == -1) {
                previous = 0;
            } else {
                previous = &ctx->nodes[prev];
            }
            if (descend) {
                node->parent = previous;
                if (previous != 0) {
                    previous->child = node;
                    if (!indef) {
                        end = previous->data + previous->len;
                        if (end < previous->data) {
                            state = 3;
                            goto done;
                        }
                    }
                    indef = previous->flags & 2;
                } else {
                    indef = 0;
                }
                node->next = 0;
            } else {
                N *up = previous->parent;
                node->next = 0;
                node->parent = up;
                previous->next = node;
            }
            previous = node;
            descend = 0;
            prev = idx;
            if (previous->tag == 0 && previous->len == 0 && (previous->flags & 0xC0) == 0) {
                if (indef) {
                    state = 2;
                    previous->parent->len = p - previous->parent->data;
                    break;
                }
                state = 0xB;
                goto done;
            }
            if (constructed && (nindef || node->len != 0)) {
                indef = nindef;
                descend = 1;
            } else {
                p += node->len;
                if (p < buf) {
                    state = 3;
                    goto done;
                }
            }
            if (end < p) {
                state = 2;
                goto done;
            }
            state = (p == end) ? 2 : 1;
            if (nindef && !constructed) {
                state = 0xC;
                goto done;
            }
            break;
        case 2:
            parent = previous->parent;
            descend = 0;
            prev += parent - previous;
            previous = parent;
            if (previous == 0) {
                state = 0;
                if (outlen != 0) {
                    *outlen = p - buf;
                }
                goto done;
            }
            parent = previous->parent;
            if (parent != 0) {
                indef = parent->flags & 2;
                if (indef) {
                    end = limit;
                } else {
                    end = parent->data + parent->len;
                    if (end < parent->data) {
                        state = 3;
                        goto done;
                    }
                }
            } else {
                indef = 0;
                end = limit;
            }
            if (end < p) {
                state = 2;
                goto done;
            }
            state = (end == p) ? 2 : 1;
            break;
        }
    }
done:
    return state;
}
