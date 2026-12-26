#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 D_0021E924 = 0;
extern u8 *game_frame_count;
s32 moby_list_count(void *);
void squad_add_area_to_map(void *, s32);
void squad_add_member_to_map(void *, s32);
s32 spawn_wave_is_finished(void *);
s32 encounter_is_player_in_area(void);
s32 spawn_wave_overlaps_are_finished(void *);
s32 moby_list_get(void *, s32);
void cell_list_clear(void *);
void cell_list_copy(void *, void *);
s32 tactical_query_process_slice(void *, void *, void *, void *);
s32 tactical_query_alloc(void *);
s32 tactical_query_release(void *);
s32 tactical_query_start(void *, u16, void *, u16);
extern s32 tactical_queries[];
void func_L01_0056AAF8(void);
void func_L01_0056AD80(void);

/* Runs the squad's background map update over several frames: starts a request and adds its
   members and wave areas, and when it completes stores the result in one of two buffers,
   alternating between them. */
void squad_update_path_maps(u8 *squad) {
    void *cb;
    void *s3;
    void *s2;
    s32 i;
    u8 *wave;
    u8 which;

    if (squad == 0) {
        return;
    }
    if (encounter_is_player_in_area() == 0) {
        return;
    }
    s3 = squad + 0x340;
    if (*(void **)(squad + 0x3F8) == 0) {
        cell_list_clear(s3);
        if (tactical_query_alloc(squad + 0x3F8) == 0 ||
            tactical_query_start(*(void **)(squad + 0x3F8), *(u16 *)(squad + 0x3E2),
                              game_frame_count + (D_0021E924 + 1), D_0021E924) == 0) {
            *(void **)(squad + 0x3F8) = tactical_queries;
            tactical_query_start(tactical_queries, *(u16 *)(squad + 0x3E2),
                              game_frame_count + (D_0021E924 + 1), 1);
        }
        if (moby_list_count(squad + 0xD0) != 0) {
            for (i = 0; i < moby_list_count(squad + 0xD0); i++) {
                squad_add_member_to_map(squad, moby_list_get(squad + 0xD0, i));
            }
        }
        if (*(s32 *)(squad + 0x3E4) != -1) {
            squad_add_area_to_map(squad, *(s32 *)(squad + 0x3E4));
        }
        for (wave = *(u8 **)(squad + 0x3F0); wave != 0; wave = *(u8 **)(wave + 0x1AC)) {
            if (*(s32 *)(wave + 0x1B4) != -1 && spawn_wave_is_finished(wave) == 0 &&
                spawn_wave_overlaps_are_finished(wave) != 0) {
                squad_add_area_to_map(squad, *(s32 *)(wave + 0x1B4));
            }
        }
        if (*(void **)(squad + 0x3F8) == 0) {
            return;
        }
    }
    which = squad[0x3E0];
    if (which == 0) {
        cb = func_L01_0056AAF8;
    } else if (which == 1) {
        cb = func_L01_0056AD80;
    }
    if (tactical_query_process_slice(*(void **)(squad + 0x3F8), cb, s3, squad) != 0) {
        which = squad[0x3E0];
        if (which == 0) {
            cell_list_copy(squad + 0x200, s3);
        } else if (which == 1) {
            cell_list_copy(squad + 0x2A0, s3);
        }
        tactical_query_release(*(void **)(squad + 0x3F8));
        *(void **)(squad + 0x3F8) = 0;
        squad[0x3E0] = (squad[0x3E0] + 1) & 1;
    }
}
