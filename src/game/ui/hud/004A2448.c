/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { char pad[0x18]; short f18; char pad2[0x196]; int f1b0; char pad3[0x10]; int f1c4; int f1c8; int f1cc; int f1d0; int f1d4; } Data;
extern char memcard_state[];
#define DATA (*(Data *)D_00171948)
extern int *D_0021DD70;
extern int level_change_pending, D_002212E0;
int D_0021F670 = 0, D_0021F674 = 0;
extern int func_004691F0(int *, int);
extern int func_00469280(int *);
extern int func_004694B8(int *, int, void *);
extern int func_0045E080(int);
extern void func_0049E790(int, int, void *, int, int, int, int, float);
extern void func_004A2688(void);
extern void func_0049EF30(int);
/* Steps the memory card dialog that runs while the title screen waits. */
void func_004A2448(void) {
 int *p; int x; int temp;
 if (D_0021F670 < 4 && !D_0021DD70) D_0021F670 = 4;
 D_0021F674++;
 p = D_0021DD70;
 switch (D_0021F670) {
 case 0: if (D_0021F674 >= 21) D_0021F670 = 1; break;
 case 1:
   if (DATA.f1c4 < 3 && DATA.f1cc < 0) {
    DATA.f1b0 = 0;
    if (DATA.f18 < -1 || !func_004691F0(p, 0x10000)) { *p = 0; D_0021F670 = 4; break; }
    func_0049E790(0, func_0045E080(0x3777), 0, 1, 0, 0, 0, -1.0f);
    D_0021F670 = 2;
   } break;
 case 2:
   x = func_00469280(p);
   if (x >= 0) {
    func_0049EF30(0);
    if (DATA.f1d4) { *p = 0; DATA.f1d4 = 0; func_0049E790(0, func_0045E080(0x38AC), func_004A2688, 2, 0, 0, 0, -1.0f); D_0021F670 = 3; }
    else if (x > 0) {
     if (!func_004694B8(p, 0x10000, &temp)) {
      func_0049E790(0, func_0045E080(0x3774), func_004A2688, 2, 0, 0, 0, -1.0f);
     } else {
      *p = 0; func_0049E790(0, func_0045E080(0x38AC), func_004A2688, 2, 0, 0, 0, -1.0f);
     }
     D_0021F670 = 3;
    } else { *p = 0; D_0021F670 = 4; }
   } break;
 case 3: D_0021F674 = 0; break;
 case 4: if (D_0021F674 >= 21) { D_002212E0 = 0; level_change_pending = 1; } break;
 case 5: break;
 }
}
