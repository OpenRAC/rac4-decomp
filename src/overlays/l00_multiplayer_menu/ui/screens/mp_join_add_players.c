#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x19C];
    s32 f19C;
    u8 pad1A0[8];
    u32 flags;
    u8 pad1AC[0x5C0 - 0x1AC];
} PadRecord;

typedef struct {
    u8 pad000[0x264];
    s32 pad[4];
    s32 skin[4];
    s32 choice[4];
} MpJoinSlots;

extern PadRecord main_pad[];

typedef struct {
    vu0_q *points;
} PointList;

extern vu0_q mp_join_player_position_vectors[];
PointList mp_join_player_positions = { mp_join_player_position_vectors };
extern s32 mp_join_pad_in_use(const u8 *, u32);
extern void mp_preview_model_set(s32, s32, s32, f32, f32, f32);

/* Fills the join slots: slot 0 takes pad 0, and each other empty slot takes a free pad that
   presses the join button, then shows that slot's preview at its fixed position. */
void mp_join_add_players(MpJoinSlots *menu)
{
    u32 i;
    s32 j;

    if (~menu->pad[0] == 0) {
        if (main_pad[0].f19C == 6) {
            menu->pad[0] = 0;
        }
    }
    for (i = 1; i < 4; i++) {
        if (~menu->pad[i] == 0) {
            for (j = 1; j < 8; j++) {
                if (mp_join_pad_in_use((const u8 *)menu, j) == 0 && (main_pad[j].flags & 0x80)) {
                    s32 a, b;
                    vu0_q position;

                    menu->pad[i] = j;
                    a = menu->skin[i];
                    b = menu->choice[i];
                    position = mp_join_player_positions.points[i];
                    mp_preview_model_set(i, a, b, vec_x(position), vec_y(position), vec_z(position));
                }
            }
        }
    }
}
