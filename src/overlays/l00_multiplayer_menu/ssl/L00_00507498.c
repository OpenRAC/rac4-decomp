/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {u8 pad[0x98]; s32 f98; u8 pad9C[4]; u64 fA0; s32 fA8; u8 padAC[0x10]; s32 fBC; u8 padC0[4]; s32 fC4; s32 fC8;} Type1;
extern Type1 *crypto_malloc(s32);
extern void ERR_put_error(s32,s32,s32,s32,s32);
extern void *libc_memset(void *,s32,u32);
extern s32 ssl_time_new(void);
extern void crypto_new_ex_data(void *,void *,s32 *);
extern void *D_00499D04;
/* Allocates and initializes a new record. */
Type1 *func_L00_00507498(void)
{
    Type1 *p=crypto_malloc(0xD0);
    if (!p) {ERR_put_error(0x14,0xBD,0x21,0,0);return 0;}
    libc_memset(p,0,0xD0);
    p->f98=1;
    p->fA0=0x130;
    p->fA8=ssl_time_new();
    p->fC4=0;
    p->fC8=0;
    crypto_new_ex_data(D_00499D04,p,&p->fBC);
    return p;
}
