# func_01EBEE20 PAL near miss

The compiled drafts can leave a borrowed stack pointer in the caller-owned span list.

Best compiled investigation draft: BYTES 212/616 (73 words differ).

Retain p1.c for investigation only. BYTES 212/616, 73 words. p2 separates the packet-empty exit and the output descriptor element, leading to 604/616. In p1 the early null/length guards and the span append and rollback schedules differ, with two of four positional call relocations correct. The packet header is read by byte through a live packet. The empty-queue branch appends a stack header address to a caller-owned PalNetSpans. PAL 01EBFB30 consumes synchronously but can return an error before this caller removes that header entry. The three immediate retail callers discard or propagate the error, and the wider ownership contract has not been verified. Reconcile this lifetime and the transport helper declarations before attempting adoption. A valid span count and reserved space for the temporary header and the 01EBFB30 trailer are also required.

Verify the target from the clone root.

```sh
python3 tools/check_func.py --version pal func_01EBEE20 --where
```
