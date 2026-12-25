#include "common.h"
#include "names/game_data.h"
typedef struct Type1 {
    char p[0x1C];
    unsigned int f1C;
} Type1;
extern Type1 message_state[];
extern int D_002214D0;
extern s32 func_0048A2F8(void *, int, float);
/* Stop the active resource and reset its handle. */
void func_0045E1F8(void)
{
    if (message_state[0].f1C != 0xFFFFFFFFu) {
        func_0048A2F8(&D_002214D0, message_state[0].f1C, 0.0f);
        message_state[0].f1C = 0xFFFFFFFFu;
    }
}
