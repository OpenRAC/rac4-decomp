/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0x34];
    s32 f34;
};
struct Type2 {
    char _p0[0x4];
    s32 f4;
    s32 f8;
};

s32 func_01EDA098(void *);

/* When the message's sequence id matches the slot's pending one, finishes the pending operation
   (calling func_01EDA098 for state 2) and clears both words. */
void func_01EDA0B8(Type1 *message, Type2 *slot) {
    s32 temp_v1;

    temp_v1 = message->f34;
    if ((temp_v1 != 0) && (temp_v1 == slot->f8)) {
        if (slot->f4 == 2) {
            func_01EDA098(slot);
        }
        slot->f8 = 0;
        slot->f4 = 0;
    }
}
