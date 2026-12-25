/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    char _p4[0x30];
    u16 f34;
    char _p36[0x1A];
} Slot_50;

typedef struct {
    char _p0[0x184];
    Slot_50 *slots;
    char _p188[0x14];
    u16 f19C;
    char _p19E[0x4];
    u16 f1A2;
} Conn;

/* Makes the connected peer with the lowest join number the new host and writes its index to
   *out_host (0xFFFE when none). Returns 2 for a null output. */
s32 net_session_pick_new_host(Conn *session, u16 *out_host)
{
  u16 lowest_number = 0xFFFE;
  Slot_50 *base;
  Slot_50 *peer;
  u16 index;
  u16 best_index = 0xFFFF;
  if (out_host == 0)
  {
    return 2;
  }
  peer = session->slots;
  *out_host = 0xFFFE;
  index = 0;
  base = peer;
  if (session->f19C != 0)
  {
    do
    {
      s32 t = peer->f0;
      if (((t == 3) || (t == 8)) && (peer->f34 < lowest_number))
      {
        best_index = index;
        lowest_number = peer->f34;
      }
      index = (index + 1) & 0xFFFF;
      peer++;
    }
    while (index < session->f19C);
  }
  peer = base + best_index;
  {
    s32 t = peer->f0;
    if (t == 3)
    {
      *out_host = best_index;
      peer->f0 = 4;
    }
    else
      if (t == 8)
    {
      *out_host = best_index;
      peer->f0 = 9;
    }
  }
  session->f1A2 = *out_host;
  return 0;
}
