/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    char pad[0x18];
    short f18;
    char pad2[0x196];
    int f1b0;
    char pad3[0x10];
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0;
    int f1d4;
} MemcardState;
extern char memcard_state_pal[];
extern int *level_patch_table;
extern int level_change_pending, next_level;
int D_0021F710 = 0, D_0021F714 = 0;
extern int memcard_queue_record_read(int *, int);
extern int memcard_value_when_idle_pal(int *);
extern int dnas_record_unwrap(int *, int, void *);
extern const char *message_text_get(s32);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void title_memcard_dialog_finish(s32);
/* Advances the object-state sequence and opens its completion message. */
void title_memcard_dialog_update(void)
{
    int *p;
    int x;
    int temp;

    if (D_0021F710 < 4 && !level_patch_table)
        D_0021F710 = 4;
    D_0021F714++;
    p = level_patch_table;
    switch (D_0021F710) {
    case 0:
        if (D_0021F714 >= 21)
            D_0021F710 = 1;
        break;
    case 1:
        if (((MemcardState *)memcard_state_pal)->f1c4 < 3 && ((MemcardState *)memcard_state_pal)->f1cc < 0) {
            ((MemcardState *)memcard_state_pal)->f1b0 = 0;
            if (((MemcardState *)memcard_state_pal)->f18 < -1 || !memcard_queue_record_read(p, 0x10000))
                goto reset;
            D_0021F710 = 2;
        }
        break;
    case 2:
        x = memcard_value_when_idle_pal(p);
        if (x >= 0) {
            if (((MemcardState *)memcard_state_pal)->f1d4) {
                *p = 0;
                ((MemcardState *)memcard_state_pal)->f1d4 = 0;
                D_0021F710 = 4;
            } else if (x > 0) {
                if (!dnas_record_unwrap(p, 0x10000, &temp)) {
                    ui_message_box_open(0, message_text_get(14196), title_memcard_dialog_finish,
                                  2, 0, 0, 0, -1.0f);
                } else {
                    *p = 0;
                    ui_message_box_open(0, message_text_get(14217), title_memcard_dialog_finish,
                                  2, 0, 0, 0, -1.0f);
                }
                D_0021F710 = 3;
            } else {
            reset:
                *p = 0;
                D_0021F710 = 4;
            }
        }
        break;
    case 3:
        D_0021F714 = 0;
        break;
    case 4:
        if (D_0021F714 >= 21) {
            next_level = 0;
            level_change_pending = 1;
        }
        break;
    case 5:
        break;
    }
}
