# Trial of tool proposal 'shrinkwrap_label' - JPOGDecompiled

Run 2026-12-24 19:34 by AntiCheat/anticheat.py. Proposal hash `38cfacd7b3372239`.

**Result: NEUTRAL - no function changes verdict**

- functions verified: 17435 rows with the current tools (16151 MATCH), 17435 with the proposed tools (16151 MATCH)
- newly accepted (MISMATCH -> MATCH): **0**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): none

## Diff

```diff
--- Tools/triage_lib.py (current)
+++ Tools/triage_lib.py (proposed)
@@ -113,5 +113,5 @@
     # shrink-wrap / prologue differences: a callee-saved push on one side only
     def is_cs_push(t):
-        return mnem(t) == "push" and regs_of(t) & CALLEE_SAVED and len(regs_of(t)) == 1
+        return mnem(t) == "push" and len(regs_of(t)) == 1 and regs_of(t) <= CALLEE_SAVED
     if (is_cs_push(o) != is_cs_push(g)) and index_in_func <= 4:
         return "shrink-wrap", "callee-saved register saved in a different place"
```

