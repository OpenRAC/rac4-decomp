/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
s32 D_00221B60 = 0;
extern s32 class_205c_kind_15_interface[];
/* Returns the address of a data block for kind 3 or 15 and writes its size in bytes; returns 0
   for other kinds. */
void *class_205c_get_interface(s32 unused, s32 kind, s32 *size) {
    switch (kind) { case 3: *size = 8; return &D_00221B60; case 15: *size = 0x10; return class_205c_kind_15_interface; default: return 0; }
}
