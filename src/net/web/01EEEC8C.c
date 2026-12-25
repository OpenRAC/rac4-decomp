/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
typedef struct WebInterfaces WebInterfaces;
struct WebManager {
    char _p0[0x90];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
};
struct WebInterfaces {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 D_0019C400[];

/* Installs the second set of five interface pointers in the web manager, asserting that all are
   set. */
void func_01EEEC8C(s32 arg0, WebInterfaces *interfaces) {
    if (interfaces->f0 == NULL || interfaces->f4 == NULL || interfaces->f8 == NULL || interfaces->fC == NULL || interfaces->f10 == NULL) {
        assert_fail(D_0019C400, 0x1FF);
    }
    web_manager->f90 = (s32)interfaces->f0;
    web_manager->f9C = (s32)interfaces->fC;
    web_manager->f98 = (s32)interfaces->f8;
    web_manager->f94 = (s32)interfaces->f4;
    web_manager->fA0 = (s32)interfaces->f10;
}
