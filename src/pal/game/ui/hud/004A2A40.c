/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct { char pad[0x18]; short f18; char pad2[0x196]; int f1b0; char pad3[0x10]; int f1c4; int f1c8; int f1cc; int f1d0; int f1d4; } Data;
extern char memcard_state_pal[];
#define DATA (*(Data *)D_001719C8)
extern int *level_patch_table;
extern int D_0021EE2C, D_00221360;
int title_card_dialog_step = 0, title_card_dialog_frames = 0;
extern int func_FB_00469328(int *, int);
extern int func_FB_004693B8(int *);
extern int func_FB_00469618(int *, int, void *);
extern int func_FB_0045E140(int);
extern void func_FB_0049ED88(int, int, void *, int, int, int, int, float);
extern void func_FB_004A2C38(void);
void func_FB_004A2A40(void) {
 int *p; int x; int temp;
 if (title_card_dialog_step < 4 && !level_patch_table) title_card_dialog_step = 4;
 title_card_dialog_frames++;
 p = level_patch_table;
 switch (title_card_dialog_step) {
 case 0: if (title_card_dialog_frames >= 21) title_card_dialog_step = 1; break;
 case 1:
   if (DATA.f1c4 < 3 && DATA.f1cc < 0) {
    DATA.f1b0 = 0;
    if (DATA.f18 < -1 || !func_FB_00469328(p, 0x10000)) goto reset;
    title_card_dialog_step = 2;
   } break;
 case 2:
   x = func_FB_004693B8(p);
   if (x >= 0) {
    if (DATA.f1d4) { *p = 0; DATA.f1d4 = 0; title_card_dialog_step = 3; }
    else if (x > 0) {
     if (!func_FB_00469618(p, 0x10000, &temp)) {
      func_FB_0049ED88(0, func_FB_0045E140(14196), func_FB_004A2C38, 2, 0, 0, 0, -1.0f);
     } else {
      *p = 0; func_FB_0049ED88(0, func_FB_0045E140(14217), func_FB_004A2C38, 2, 0, 0, 0, -1.0f);
     }
     title_card_dialog_step = 3;
    } else { reset: *p = 0; title_card_dialog_step = 4; }
   } break;
 case 3: title_card_dialog_frames = 0; break;
 case 4: if (title_card_dialog_frames >= 21) { D_00221360 = 0; D_0021EE2C = 1; } break;
 case 5: break;
 }
}
