# count_fix
Repairs the totals in the user's anticheat.py: rows are counted per (file, address) instead of per address, because all
Toshi DLLs load at 0x10000000. Verification itself is unchanged. The user runs it: `py fix_count.py <path of anticheat.py>`.
On the run of 2026-12-22 19:31 the totals become 13,002 (12,696 readable + 306 partial) instead of 11,706.
