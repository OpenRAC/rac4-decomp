/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void cert_free_all();
extern s32 ssl_allocate_callback[];
extern s32 ssl_free_callback[];
extern s32 ssl_random_word_callback[];
extern s32 ssl_input_buffer_size[];

/* Frees all certificates and forgets the allocation routines. Returns 0. */
s32 ssl_shutdown(void) {
    cert_free_all();
    ssl_random_word_callback[0] = 0;
    ssl_free_callback[0] = 0;
    ssl_allocate_callback[0] = 0;
    ssl_input_buffer_size[0] = 0;
    return 0;
}
