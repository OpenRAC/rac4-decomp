# PAL word-to-quadword packing probes

The four assigned scopes all use two `pextlw` instructions and one `pcpyld` to form one quadword from four 32-bit lanes. `L00_0059FAC8` and `L14_003E97A0` use constant lanes. `L00_005D4B40` uses words from memory. `L41_00448370` mixes word and FPR bit-pattern inputs. The tested probes use four independent runtime words and a naturally aligned 128-bit destination so neither constant folding nor alignment requirements explain the result.

## Results

| Stock profile | Direct unsigned TI shift/OR | Four u32 union lanes | Two u64 union halves |
| --- | --- | --- | --- |
| Default SN v1.36 | Unsupported wide integer operation | 9 instructions | 15 instructions |
| `@ee29 -O2 -G0` | Unsupported wide integer operation | 9 instructions | 15 instructions |
| `@ee296 -O2 -G0` | Unsupported wide integer operation | 9 instructions | 15 instructions |
| `@ee32-040921 -O2 -G0` | Unsupported wide integer operation | 9 instructions | 19 instructions |

Every successful object has one `sq` and zero `pextlw` or `pcpyld`. Four-word union construction stores four words in a 16-byte stack temporary, then uses `lq` and `sq`. The two-half form uses scalar 64-bit shifts, two ORs, and two doubleword stores before the same `lq` and `sq`. Direct shifts by 32, 64, and 96 on the unsigned `mode(TI)` value are rejected by every profile. Counts include the function return and its delay slot.

The probes give no basis for crossing the queue wall in plain C. This is coverage of three plausible formulations under four existing profiles, not an exhaustive compiler claim. The retail cases share a real packing idiom, but a future helper would need separate fidelity evidence and approval under the repository rules. No helper or compilation changes were proposed.


The twelve C sources and `results.json` preserve the probe inputs and recorded results. Run the stock `tools/cc.sh` pipeline on each source, passing its first-line profile explicitly, to reproduce the experiment.
