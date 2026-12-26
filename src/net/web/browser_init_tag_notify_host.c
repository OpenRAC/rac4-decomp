/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct
{
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} WebHostVtable;

typedef struct
{
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    WebHostVtable *vtable;
} WebHost;

extern s32 browser_init_host_notified;

/* Runs the object's slot when initialisation succeeded */
void browser_init_tag_notify_host(void)
{
  WebHost *p;
  int new_var;
  new_var = browser_init_host_notified;
  if (new_var == 0)
  {
    if (web_manager_is_idle((u8 *) web_get_manager()) != 0)
    {
      p = (WebHost *) web_get_host();
      ((s32 (*)(WebHost *)) p->vtable->unk18)(p);
      new_var = 1;
      browser_init_host_notified = new_var;
    }
  }
}
