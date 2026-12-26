#include "net_transfer_record.h"
#include "names/net.h"
extern s32 dme_heap_free(s32*);
/* Releases the handle at 0x10 if set, then clears words 0x0-0xC; 2 when there is no object. */
s32 dme_ring_destroy(NetTransferQueue *arg0)
{
  s32 result = 2;
  if (arg0 != 0)
  {
    if (arg0->f10 != 0)
    {
      dme_heap_free(&arg0->f10);
    }
    result = 0;
    arg0->f0 = 0;
    arg0->write_index = 0;
    arg0->f8 = 0;
    arg0->used = 0;
  }
  return result;
}
