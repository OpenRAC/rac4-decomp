/* cflags: @ee29 */
#include "common.h"

extern s32 D_00499CF8;
extern s32 D_00499708[], D_00499728[];
extern char D_004ACD10[], D_004ACD18[], D_004ACC88[], D_004ACD28[], D_004ACD30[], D_004ACC60[], D_004ACC58[];
extern s32 func_L00_0051A950(char *);
extern s32 func_L00_0051A970(char *);
/* Initializes two tables from named entries. */
void func_L00_00506128(void)
{
    D_00499CF8=0;
    D_00499708[0]=func_L00_0051A950(D_004ACD10);
    D_00499708[1]=func_L00_0051A950(D_004ACD18);
    D_00499708[2]=func_L00_0051A950(D_004ACC88);
    D_00499708[3]=func_L00_0051A950(D_004ACD28);
    D_00499708[4]=func_L00_0051A950(D_004ACD30);
    D_00499728[0]=func_L00_0051A970(D_004ACC60);
    D_00499728[1]=func_L00_0051A970(D_004ACC58);
}
