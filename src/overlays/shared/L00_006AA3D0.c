#include "common.h"

extern u8 *D_00343EA0[];
typedef void (*NodeMethod)(void *);

/* Walks the seven linked lists at D_00343EA0 and calls the virtual method at +0xC of each node;
   the next node is read before the call. */
void func_L00_006AA3D0(void) {
    s32 i = 0;
    do {
        u8 *node = D_00343EA0[i];
        if (node != 0) {
            do {
                u8 *current = node;
                node = *(u8 **)(node + 0xC);
                (*(NodeMethod *)(*(u8 **)(current + 0x14) + 0xC))(current);
            } while (node != 0);
        }
        i++;
    } while (i < 7);
}
