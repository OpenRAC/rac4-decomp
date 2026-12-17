# Reviewing a PR

Every point must hold. If one does not, the PR waits.

1. CI is green, and the PR is not a draft and has no conflicts.
2. No report number drops, unless the PR explains each lost match.
3. The description gives the results of `tools/audit_matches.py` and `tools/audit_relocs.py`
   (`tools/audit_pal_relocs.py` for PAL), with 0 mismatches and 0 unresolved.
4. Each new line in `config/same_addresses.txt` has that audit behind it.
5. No count in `config/ratchets.json` goes up.
6. The functions are reserved by the author, and `main` does not match them yet.
7. It is about one thing. Tools, CI and docs changes are not mixed into match work.
8. Reports and maps change only together with the sources they count.
9. No retail bytes or disassembly, also as text and also in older commits of the branch. Deleting
   the file later is not enough: it needs a new branch.
10. No plans, agent logs, private paths or other notes that only the author needs.
