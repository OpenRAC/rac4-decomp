#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_L00_005C8EB8(void *);
extern s32 moby_list_find(const u8 *list, const void *item, s32 *out_index);
extern int moby_list_for_each(int *arg0, void *arg1, int arg2);
extern s32 spawn_link_set_order(void *arg0, u8 *arg1, void *arg2, f32 arg3);
extern s32 spawn_link_release_order(void *arg0, void *arg1);
extern void squad_task_rate_member(void);
typedef struct { f32 best_score; void *best; void *task; void *squad; void *f10; } TaskSearch;
extern TaskSearch squad_task_search[];
extern s32 game_frame_count;

/* Drops stale assignments from a chain of squad tasks, then for each task that needs one rates
   the members and gives it the best, keeping the current one unless the new score is over 1.5
   times higher. */
void squad_assign_tasks(u8 *squad, void *context, u8 *first_task) {
    u8 *task;
    u8 *assigned;
    u8 *info;

    task = first_task;
    if (task != 0) {
        do {
            if (*(s32 *)(task + 8) != 0) {
                if (*(u8 **)(task + 0x14) != 0) {
                    info = func_L00_005C8EB8(*(u8 **)(task + 0x14));
                    assigned = *(u8 **)(task + 0x14);
                    if (assigned == 0 || assigned[0x20] == 0xFE || assigned[0x20] == 0xFD ||
                        moby_list_find(squad + 0xD0, assigned, 0) == 0 ||
                        info == 0 || info[0x21] == 2) {
                        spawn_link_release_order(task, *(u8 **)(task + 0x14));
                    }
                    if (*(u8 **)(task + 0x14) != 0 && ((game_frame_count - *(s32 *)(task + 0x24)) & 0xF) != 0) {
                        goto next;
                    }
                }
                squad_task_search->best_score = 0;
                squad_task_search->squad = squad;
                squad_task_search->task = task;
                squad_task_search->best = 0;
                squad_task_search->f10 = context;
                if (moby_list_for_each((int *)(squad + 0xD0), (void *)squad_task_rate_member, (int)squad_task_search) != 0
                    && squad_task_search->best != 0) {
                    assigned = *(u8 **)(task + 0x14);
                    if (assigned != 0) {
                        if (squad_task_search->best_score <= *(f32 *)(task + 0x18) * 1.5f) {
                            goto next;
                        }
                        spawn_link_release_order(task, assigned);
                    }
                    info = func_L00_005C8EB8(squad_task_search->best);
                    if (info != 0 && *(void **)(info + 0x1C) != 0) {
                        spawn_link_release_order(*(void **)(info + 4), squad_task_search->best);
                    }
                    spawn_link_set_order(squad, task, squad_task_search->best, squad_task_search->best_score);
                }
            }
next:
            task = *(u8 **)(task + 0x1C);
        } while (task != 0);
    }
}
