# Draft trial (local model writes the first draft)

Written by Tools\localai\drafttrial.py on 2026-12-12 14:33. Functions that already match: the
model saw Ghidra's C, the signature, the class header and one matched neighbour, never our source of the target.

| Result | Functions | Share |
|---|---|---|
| Matches as drafted | 5 | 19% |
| Near miss (8 bytes or fewer differ) | 1 | 4% |
| Further off | 8 | 31% |
| Does not compile | 12 | 46% |
| Function missing from the object | 0 | 0% |
| **Tested** | **26** | |

Skipped (host build does not reproduce the file, no Ghidra entry, overloads): 24  
Average time per draft: 3 s

Verdict guide: 20% or more matching as drafted (plus near misses) = worth wiring into sessions for small
functions; under 10% = not worth it; in between = only for the smallest functions (see sizes below).

| Size (bytes) | Tested | Matched |
|---|---|---|
| 0-64 | 21 | 5 |
| 65-128 | 4 | 0 |
| 129-256 | 1 | 0 |
| 257-more | 0 | 0 |
