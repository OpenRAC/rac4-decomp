#include "common.h"
#include "names/game_data.h"

extern void func_005014B0(void *);
extern void func_004B11B8(void);
extern void func_004B1238(void);
typedef struct Type1 {
    char pad[8];
    s32 f8;
    char padC[0x2C];
    u8 f38;
} Type1;
extern Type1 ranked_scoreboard_state[];

/* Process descriptor state and any deferred refresh. */
void func_004B1138(void *descriptor)
{
    switch (ranked_scoreboard_state[0].f8) {
    case 0:
        break;
    case 1:
        ranked_scoreboard_state[0].f8 = 0;
        break;
    case 2:
        func_005014B0(descriptor);
        break;
    }
    func_004B11B8();
    if (ranked_scoreboard_state[0].f38)
        func_004B1238();
}
