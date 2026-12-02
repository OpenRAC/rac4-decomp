/* cflags: -fno-gcse -fno-schedule-insns -fno-schedule-insns2 */
/* Not matching yet: SIZE ours 260 / disc 280. Initializes the two list heads, methods and links. Retail reloads the group indices, stride and capacity.
 * Reproduce with python tools/check_func.py --version pal func_L00_006ADE18 nonmatching/pal/shared/func_L00_006ADE18.c --diff
 */
#include "common.h"

typedef struct OverlayPoolNode OverlayPoolNode;

typedef struct {
    u8 pad00[8];
    void (*init)(OverlayPoolNode *);
} OverlayPoolMethods;

struct OverlayPoolNode {
    u32 handle;
    s32 owner, state;
    OverlayPoolNode *next, *previous;
    OverlayPoolMethods *methods;
};

typedef struct {
    OverlayPoolNode *live[7];
    OverlayPoolNode *free[7];
} OverlayPoolHeads;

extern OverlayPoolHeads D_00343EA0, D_003468F8;
extern u8 *D_00343ED8[7], *D_00346930[7];
extern s32 D_L00_004B49D8[7], D_L00_004B4A20[7], D_L00_004B4AA0[7];
extern u8 D_0035D0A0[], D_003678F0[];
extern OverlayPoolMethods D_L00_004B49F8, D_L00_004B4A70;

static inline void init_links(s32 group, OverlayPoolHeads *heads, u8 **bases, u8 *buffer,
                              OverlayPoolMethods *methods, s32 *strides) {
    s32 i;
    s32 count;
    OverlayPoolNode *node;

    heads->live[group] = NULL;
    heads->free[group] = (OverlayPoolNode *)buffer;
    bases[group] = buffer;
    i = 0;
    if (D_L00_004B49D8[group] > 0) {
        do {
            node = (OverlayPoolNode *)(bases[group] + i * strides[group]);
            node->methods = methods;
            if (i == 0) {
                node->previous = NULL;
            } else {
                node->previous = (OverlayPoolNode *)(bases[group] + (i - 1) * strides[group]);
            }
            count = D_L00_004B49D8[group];
            if (i == count - 1) {
                node->next = NULL;
                i = count;
            } else {
                i++;
                node->next = (OverlayPoolNode *)(bases[group] + i * strides[group]);
            }
        } while (i < D_L00_004B49D8[group]);
    }
}

void func_L00_006ADE18(s32 group) {
    init_links(group, &D_00343EA0, D_00343ED8, D_0035D0A0,
               &D_L00_004B49F8, D_L00_004B4A20);
}
