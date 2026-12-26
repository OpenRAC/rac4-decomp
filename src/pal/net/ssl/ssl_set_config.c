/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef s32 (*Allocate)(u32);
typedef s32 (*Release)(s32);
typedef u32 (*NextWord)(void);

extern s32 ssl_default_alloc(u32);
extern s32 ssl_default_free(s32);
extern u32 dme_random_word(void);

extern Allocate ssl_allocate_callback;
extern Release ssl_free_callback;
extern NextWord ssl_random_word_callback;
extern s32 ssl_input_buffer_size;
extern s32 ssl_output_buffer_size;

/* Register local callbacks and replace only positive buffer sizes. */
s32 ssl_set_config(Allocate allocate, Release release, NextWord nextWord, s32 firstSize, s32 secondSize)
{
    ssl_allocate_callback = allocate;
    ssl_free_callback = release;
    ssl_random_word_callback = nextWord;
    if (allocate == NULL) {
        ssl_allocate_callback = ssl_default_alloc;
    }
    if (release == NULL) {
        ssl_free_callback = ssl_default_free;
    }
    if (nextWord == NULL) {
        ssl_random_word_callback = dme_random_word;
    }
    if (firstSize > 0) {
        ssl_input_buffer_size = firstSize;
    }
    if (secondSize > 0) {
        ssl_output_buffer_size = secondSize;
    }
    return 0;
}
