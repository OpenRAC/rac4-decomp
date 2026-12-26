/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void *(*AllocFn)(s32);
typedef struct { s32 f0; char _p4[0x2C]; s32 f30; char _p34[0xC]; AllocFn f40; s32 f44; s32 f48; char _p4C[0x3C8]; s32 f414; s32 f418; void *f41C; void *f420; char _p424[0x800]; } Obj;
extern s32 ssl_link_count;
extern AllocFn ssl_allocate_callback;
extern s32 ssl_free_callback;
extern s32 ssl_random_word_callback;
extern s32 ssl_input_buffer_size;
extern s32 ssl_output_buffer_size;
extern char str_ssllib_c[];
extern char str_null_g_malloc_func[];
extern void libc_assert_fail(void *, s32, void *);
extern void *libc_memset(void *, s32, u32);
/* Allocates and clears a secure link with its two buffers and stores it through out. Returns 0,
   or -4 if out of memory. */
s32 ssl_link_create(Obj **out) {
    Obj *link;
    if (ssl_allocate_callback == 0) {
        libc_assert_fail(str_ssllib_c, 0xFA, str_null_g_malloc_func);
    }
    link = ssl_allocate_callback(sizeof(Obj));
    *out = link;
    if (link == 0) {
        return -4;
    }
    libc_memset(link, 0, sizeof(Obj));
    link->f40 = ssl_allocate_callback;
    link->f44 = ssl_free_callback;
    link->f48 = ssl_random_word_callback;
    link->f0 = 1;
    link->f414 = ssl_input_buffer_size;
    link->f418 = ssl_output_buffer_size;
    ssl_link_count++;
    link->f41C = ssl_allocate_callback(ssl_input_buffer_size);
    link->f420 = ssl_allocate_callback(ssl_output_buffer_size);
    link->f30 = 0;
    return 0;
}
