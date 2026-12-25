/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef s32 (*Allocate)(u32);
typedef s32 (*Release)(s32);
typedef u32 (*NextWord)(void);

extern s32 func_01EDF418(u32);
extern s32 func_01EDF448(s32);
extern u32 dme_random_word(void);

extern Allocate D_0016A9B4__pal;
extern Release D_0016A9B8__pal;
extern NextWord D_0016A9BC__pal;
extern s32 D_0016A9C0__pal;
extern s32 D_0016A9C4__pal;

/* Register local callbacks and replace only positive buffer sizes. */
s32 ssl_set_config(Allocate allocate, Release release, NextWord nextWord, s32 firstSize, s32 secondSize)
{
    D_0016A9B4__pal = allocate;
    D_0016A9B8__pal = release;
    D_0016A9BC__pal = nextWord;
    if (allocate == NULL) {
        D_0016A9B4__pal = func_01EDF418;
    }
    if (release == NULL) {
        D_0016A9B8__pal = func_01EDF448;
    }
    if (nextWord == NULL) {
        D_0016A9BC__pal = dme_random_word;
    }
    if (firstSize > 0) {
        D_0016A9C0__pal = firstSize;
    }
    if (secondSize > 0) {
        D_0016A9C4__pal = secondSize;
    }
    return 0;
}
