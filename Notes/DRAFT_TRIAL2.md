# Draft trial 2 (local model drafts, then corrects itself from compiler errors and diffs)

Written by Tools\localai\drafttrial.py on 2026-12-12 23:01. Functions that already match: the
model saw Ghidra's C, the signature, the class header and one matched neighbour, never our source of the target.
A match must also have the original's exact length.

| Result | First draft | After corrections |
|---|---|---|
| Matches | 9 (19%) | 12 (26%) |
| Compiles, differs | 10 (21%) | 9 (19%), of which 8 bytes or fewer: 1 |
| Does not compile | 28 (60%) | 26 (55%) |
| Function missing from the object | 0 | 0 |
| **Tested** | **47** | |

Skipped (no unique definition, host build does not reproduce the file, no Ghidra entry): 13  
Average time per function (all rounds): 8 s; rounds needed by the matches: 9 in 1, 3 in 2

Verdict guide: 35% or more matching after corrections, including functions over 64 bytes = worth wiring into
sessions (drafts run locally before the session writes); under 20% = not worth it.

| Size (bytes) | Tested | First draft matched | Matched after corrections |
|---|---|---|---|
| 0-64 | 37 | 9 | 12 |
| 65-128 | 9 | 0 | 0 |
| 129-256 | 1 | 0 | 0 |
| 257-more | 0 | 0 | 0 |
