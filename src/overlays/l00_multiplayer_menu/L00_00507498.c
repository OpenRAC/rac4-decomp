/* cflags: @ee29 */
#include "common.h"

typedef struct {u8 pad[0x98]; s32 f98; u8 pad9C[4]; u64 fA0; s32 fA8; u8 padAC[0x10]; s32 fBC; u8 padC0[4]; s32 fC4; s32 fC8;} Type1;
extern Type1 *func_L00_004FACD8(s32);
extern void func_L00_004F84C8(s32,s32,s32,s32,s32);
extern void *func_0011A518(void *,s32,u32);
extern s32 func_L00_00520F08(void);
extern void func_L00_0051AD48(void *,void *,s32 *);
extern void *D_00499D04;
/* Allocates and initializes a new record. */
Type1 *func_L00_00507498(void)
{
    Type1 *p=func_L00_004FACD8(0xD0);
    if (!p) {func_L00_004F84C8(0x14,0xBD,0x21,0,0);return 0;}
    func_0011A518(p,0,0xD0);
    p->f98=1;
    p->fA0=0x130;
    p->fA8=func_L00_00520F08();
    p->fC4=0;
    p->fC8=0;
    func_L00_0051AD48(D_00499D04,p,&p->fBC);
    return p;
}
