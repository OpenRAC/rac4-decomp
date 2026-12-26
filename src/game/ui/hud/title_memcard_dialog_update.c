/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { char pad[0x18]; short f18; char pad2[0x196]; int f1b0; char pad3[0x10]; int f1c4; int f1c8; int f1cc; int f1d0; int f1d4; } Data;
extern char memcard_state[];
#define DATA (*(Data *)D_00171948)
extern int *level_patch_table;
extern int level_change_pending, next_level;
int title_card_dialog_step = 0, title_card_dialog_frames = 0;
extern int memcard_queue_record_read(int *, int);
extern int func_00469280(int *);
extern int dnas_record_unwrap(int *, int, void *);
extern int message_text_get(int);
extern void ui_message_box_open(int, int, void *, int, int, int, int, float);
extern void title_memcard_dialog_finish(void);
extern void ui_message_box_close(int);
/* Steps the memory card dialog that runs while the title screen waits. */
void title_memcard_dialog_update(void) {
 int *p; int x; int temp;
 if (title_card_dialog_step < 4 && !level_patch_table) title_card_dialog_step = 4;
 title_card_dialog_frames++;
 p = level_patch_table;
 switch (title_card_dialog_step) {
 case 0: if (title_card_dialog_frames >= 21) title_card_dialog_step = 1; break;
 case 1:
   if (DATA.f1c4 < 3 && DATA.f1cc < 0) {
    DATA.f1b0 = 0;
    if (DATA.f18 < -1 || !memcard_queue_record_read(p, 0x10000)) { *p = 0; title_card_dialog_step = 4; break; }
    ui_message_box_open(0, message_text_get(0x3777), 0, 1, 0, 0, 0, -1.0f);
    title_card_dialog_step = 2;
   } break;
 case 2:
   x = func_00469280(p);
   if (x >= 0) {
    ui_message_box_close(0);
    if (DATA.f1d4) { *p = 0; DATA.f1d4 = 0; ui_message_box_open(0, message_text_get(0x38AC), title_memcard_dialog_finish, 2, 0, 0, 0, -1.0f); title_card_dialog_step = 3; }
    else if (x > 0) {
     if (!dnas_record_unwrap(p, 0x10000, &temp)) {
      ui_message_box_open(0, message_text_get(0x3774), title_memcard_dialog_finish, 2, 0, 0, 0, -1.0f);
     } else {
      *p = 0; ui_message_box_open(0, message_text_get(0x38AC), title_memcard_dialog_finish, 2, 0, 0, 0, -1.0f);
     }
     title_card_dialog_step = 3;
    } else { *p = 0; title_card_dialog_step = 4; }
   } break;
 case 3: title_card_dialog_frames = 0; break;
 case 4: if (title_card_dialog_frames >= 21) { next_level = 0; level_change_pending = 1; } break;
 case 5: break;
 }
}
