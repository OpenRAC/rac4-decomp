/* cflags: @ee296 -Os -G0 -mno-split-addresses -falign-loops=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebPage WebPage;
typedef struct Vtbl Vtbl;

struct Vtbl {
    char _p0[0x3C];
    s32 (*f3C)(WebPage *);
};

struct WebPage {
    char _p0[0xA4];
    WebPage *fA4;
    WebPage *fA8;
    char _pAC[4];
    Vtbl *fB0;
    char _pB4[0x3A30 - 0xB4];
    s32 f3A30;
    char _p3A34[0x6358 - 0x3A34];
    char *f6358;
};

extern WebPage *web_manager;
extern s32 D_0019C400[];
extern s32 D_0019C4F0[];

s32 libc_strncmp(char *, char *, s32);
s32 func_01EF3E04(void *);
void assert_fail(void *, s32);

/* Returns the value of the first element of the input page whose name starts with the
   9-character prefix at D_0019C4F0, or 0. */
s32 func_01EEFC44(void) {
    WebPage *first_page;
    WebPage *second_page;
    char **p;
    char **s0;
    char **s2;
    s32 i;
    s32 name;

    first_page = web_manager->fA4;
    if (first_page != NULL) {
        second_page = web_manager->fA8;
        if (second_page != NULL) {
            p = (char **)((second_page->f3A30 != 0 ? second_page->f6358 : first_page->f6358) + 8);
            if (*p != NULL) {
                i = 0;
                s0 = p;
                s2 = s0;
                do {
                    name = func_01EF3E04(*s0);
                    s0++;
                    if (name == 0) {
                        assert_fail(D_0019C400, 0x71C);
                    }
                    if (libc_strncmp((char *)name, (char *)D_0019C4F0, 9) == 0) {
                        return ((WebPage *)*s2)->fB0->f3C((WebPage *)*s2);
                    }
                    i++;
                    s2++;
                    if (i >= 0x100) {
                        break;
                    }
                } while (*s0 != NULL);
            }
        }
    }
    return 0;
}
