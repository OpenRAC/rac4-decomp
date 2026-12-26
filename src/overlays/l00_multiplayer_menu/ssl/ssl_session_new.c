/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {u8 pad[0x98]; s32 references; u8 pad9C[4]; u64 timeout; s32 time; u8 padAC[0x10]; s32 ex_data; u8 padC0[4]; s32 prev; s32 next;} SslSession;
extern SslSession *crypto_malloc(s32);
extern void ERR_put_error(s32,s32,s32,s32,s32);
extern void *libc_memset(void *,s32,u32);
extern s32 ssl_time_new(void);
extern void crypto_new_ex_data(void *,void *,s32 *);
extern void *ssl_session_ex_data_class;
/* Allocates and initializes a new record. */
SslSession *ssl_session_new(void)
{
    SslSession *p=crypto_malloc(0xD0);
    if (!p) {ERR_put_error(0x14,0xBD,0x21,0,0);return 0;}
    libc_memset(p,0,0xD0);
    p->references=1;
    p->timeout=0x130;
    p->time=ssl_time_new();
    p->prev=0;
    p->next=0;
    crypto_new_ex_data(ssl_session_ex_data_class,p,&p->ex_data);
    return p;
}
