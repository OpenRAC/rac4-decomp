#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 func_00157F98(void);
extern void func_00158898(s32 arg0);
extern void func_00489478(void);
extern void message_request(s32, s32, s32, s32, f32, f32, f32, f32);

typedef struct Type1 {
    u8 pad0[0x4E00];
    u16 f4E00;
    u8 pad4E02[0xA];
    u16 f4E0C;
} Type1;

typedef struct Type2 {
    u8 pad0[0x8];
    s16 f8;
    s16 fA;
} Type2;

extern s32 is_online_game;
extern Type1 message_records[];
extern Type2 D_00327A60[];

/* Leaves the preview screen: restarts the stream, shows one of two one-time messages outside
   mode 1 and marks no item as previewed. */
void func_004EAE88(void) {
    func_00158898(0xCD);
    func_00489478();
    func_00157F98();
    if (is_online_game != 1) {
        if (message_records[0].f4E00 == 0) {
            message_request(0x2FAB, 0x680, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (message_records[0].f4E0C == 0) {
            message_request(0x2FAC, 0x681, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        }
    }
    D_00327A60[0].f8 = -1;
    D_00327A60[0].fA = -1;
}
