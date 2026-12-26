/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SslLink SslLink;
struct SslLink {
    char _p0[0x1C];
    s32 app_data_length;
    char _p20[0x3F8];
    s32 app_data_capacity;
    char _p41C[0x4];
    s32 app_data_buffer;
};

s32 libc_memcpy(s32, s32, u32);
s32 libc_assert_fail(void *, s32, void *);
extern s32 str_ssllib_c[];
extern s32 str_n_msg_size_p_ssl_ui[];

/* Appends received application data to the link's output buffer and returns its length. */
u32 ssl_read_app_data(SslLink *link, s32 data, u32 length) {
    if ((u32) (link->app_data_capacity - link->app_data_length) < length) {
        libc_assert_fail(str_ssllib_c, 0x470, str_n_msg_size_p_ssl_ui);
    }
    libc_memcpy(link->app_data_buffer + link->app_data_length, data, length);
    link->app_data_length = (s32) (link->app_data_length + length);
    return length;
}
