#include "common.h"
#include "names/level_00.h"
typedef struct Type1 { char pad0[0x3014]; s32 f3014; u8 *f3018; char pad301C[0x20]; s32 f303C; u8 *f3040; s32 f3044; u8 *f3048; } Type1;
extern Type1 *nav_graph;
/* Clears two fields and one flag across three arrays. */
void func_L00_006017A8(void) {
 s32 i;
 for (i=0; i<nav_graph->f3044; i++) *(u16 *)(nav_graph->f3048 + i*8)=0xFFFF;
 for (i=0; i<nav_graph->f303C; i++) *(u16 *)(nav_graph->f3040 + i*12+4)=0xFFFF;
 for (i=0; i<nav_graph->f3014; i++) *(u16 *)(nav_graph->f3018 + i*32+2)&=0xEFFF;
}
