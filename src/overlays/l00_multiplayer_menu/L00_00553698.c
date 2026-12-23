/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct MenuNode MenuNode;
struct MenuNode {
    u64 f0;
    u8 *f8;
    char _pC[4];
    s32 f10;
    u8 f14;
    u8 f15;
    char _p16[2];
    MenuNode *f18;
    MenuNode *f1C;
    MenuNode *f20;
    char _p24[4];
};

typedef struct {
    u32 count;
    u32 cap;
    MenuNode *items;
} Type3;

extern s32 func_L00_00553F60(Type3 *p, s32 *out);
extern s32 func_L00_00554278(MenuNode *node, u8 *data, u32 len);

// Parse a serialized menu tree from data into the node pool.
s32 func_L00_00553698(Type3 *pool, u8 *data, s64 len, u64 *used) {
    u8 *p = data;
    u8 *end = p + (s32)len;
    u8 *limit = end;
    MenuNode *cur = 0;
    MenuNode *node;
    MenuNode *parent;
    s32 state = 1;
    s32 inherit = 0;
    s32 first = 1;
    s32 last = -1;
    s32 idx;
    s32 f20;
    s32 f2;

    for (;;) {
        switch (state) {
        case 1:
            state = func_L00_00553F60(pool, &idx);
            if (state != 0) {
                goto done;
            }
            node = &pool->items[idx];
            state = func_L00_00554278(node, p, end - p);
            if (state != 0) {
                goto done;
            }
            f2 = node->f14 & 2;
            f20 = node->f14 & 0x20;
            p += node->f15;
            if (last == -1) {
                cur = 0;
            } else {
                cur = &pool->items[last];
            }
            if (first) {
                node->f18 = cur;
                if (cur != 0) {
                    cur->f20 = node;
                    if (!inherit) {
                        end = cur->f8 + (u32)cur->f0;
                        if (end < cur->f8) {
                            state = 3;
                    goto done;
                        }
                    }
                    inherit = cur->f14 & 2;
                } else {
                    inherit = 0;
                }
                node->f1C = 0;
            } else {
                node->f18 = cur->f18;
                node->f1C = 0;
                cur->f1C = node;
            }
            cur = node;
            first = 0;
            last = idx;
            if (cur->f10 == 0 && cur->f0 == 0 && (cur->f14 & 0xC0) == 0) {
                state = 2;
                if (inherit) {
                    cur->f18->f0 = p - cur->f18->f8;
                    break;
                }
                state = 0xB;
                goto done;
            }
            if (f20 && (f2 || node->f0 != 0)) {
                inherit = f2;
                first = 1;
            } else {
                p += (u32)node->f0;
                if (p < data) {
                    state = 3;
                    goto done;
                }
            }
            if (end < p) {
                state = 2;
                    goto done;
            }
            state = p == end ? 2 : 1;
            if (f2 && !f20) {
                state = 0xC;
                    goto done;
            }
            break;
        case 2:
            parent = cur->f18;
            first = 0;
            last += parent - cur;
            cur = parent;
            if (parent == 0) {
                state = 0;
                if (used != 0) {
                    *used = p - data;
                }
                goto done;
            }
            parent = parent->f18;
            if (parent != 0) {
                inherit = parent->f14 & 2;
                if (inherit) {
                    end = limit;
                } else {
                    end = parent->f8 + (u32)parent->f0;
                    if (end < parent->f8) {
                        state = 3;
                        goto done;
                    }
                }
            } else {
                inherit = 0;
                end = limit;
            }
            if (end < p) {
                state = 2;
                goto done;
            }
            state = end == p ? 2 : 1;
            break;
        }
    }
done:
    return state;
}
