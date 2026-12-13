# safedisc_iat: recognise SimJP.exe's own import slots

**What:** symcheck.py gets `PEInfo.shadow_imports()`, and its `__imp_` check falls back to it when a slot is
not in the import directory.

**Why:** SimJP.exe is wrapped by SafeDisc (the PSGSFD sections). The import directory the loader sees
(`.idata`, about 1,200 slots) belongs to the wrapper. The game's code still calls through its own import
address table at the start of `.rdata` (0x739000 onwards), whose slots hold RVAs of hint/name entries.
For example, `[0x739ca0]` is `?tmalloc@@YGPAXHPADH@Z` and `[0x739e10]` is `?Add@TVector3@Toshi@@QAEXABV12@@Z`.
So every SimJP function calling a Toshi DLL was reported as "original uses 0x739..., not an import slot".
In the 2026-12-12 anti-cheat run, that was 37 of the 42 "wrong target" mismatches.

**How it stays strict:** a slot is only recognised inside a run of 8 or more consecutive dwords that are RVAs of
hint/name entries. The import NAME must still equal the one our object imports exactly, so a wrong import
is still rejected. Tested on SimJP.exe: the four sampled slots resolve to the right names; `tmalloc` against
the `Magnitude` slot is rejected.

**Expected effect:** about 37 SimJP functions move from MISMATCH to MATCH. The trial should list exactly these as
newly matched, all with `__imp_` references into 0x739xxx. Nothing else should change, and the DLLs are not affected.
