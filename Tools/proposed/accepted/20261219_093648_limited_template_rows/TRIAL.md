# Trial of tool proposal 'limited_template_rows' - JPOGDecompiled

Run 2026-12-19 09:36 by AntiCheat/anticheat.py. Proposal hash `4c2a36a66fdbc987`.

**Result: NEUTRAL - no function changes verdict**

- functions verified: 12848 rows with the current tools (12516 MATCH), 12848 with the proposed tools (12516 MATCH)
- newly accepted (MISMATCH -> MATCH): **0**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): PROPOSAL_limited_template_rows.md

## Diff

```diff
+++ NEW FILE Tools/PROPOSAL_limited_template_rows.md (16 lines) - becomes a protected tool
+# verdict.py: let a COMPILER_LIMITED.md row name a template member by its mangled name
+
+What:     already_listed() checks a name that pretty() leaves mangled (it starts with '?', as template members such as
+          ?SetCapacity@?$TArray@...@Toshi@@QAEXH@Z do) with a leading \b, which can never match before '?'. The new version
+          looks for the whole mangled name between characters that cannot be part of a mangled name instead. Names that
+          pretty() turns into Class::method, and plain names, are checked exactly as before.
+Why:      the user filed TArray<RepeatInfo>::SetCapacity (TInputInterface 0x17a0) and TArray<Item>::SetCapacity
+          (TRenderInterface 0x131b0) on 2026-12-19 (review group A) and shelved TArray<TPCString>::operator=
+          (TGuiInterface 0x7b50, group B). COMPILER_LIMITED.md lists them, but the scorer cannot see the rows, so they still
+          count as open / need-a-human.
+Expected: neutral for matching (no function's bytes or match verdict changes). already_listed() newly finds the three
+          names above. A listed row only moves a function whose status is open or matched, so 2 functions change from open
+          to limited: the two SetCapacity copies. TArray<TPCString>::operator= is need-a-human and stays need-a-human.
+Tested:   old and new already_listed() over every function in Notes\attempts.csv with the current COMPILER_LIMITED.md
+          (cloud, after round 892): 3 names differ, the three above; no other function changes. Of those, only the two
+          SetCapacity copies are open, so only they change status.
--- Tools/verdict.py (current)
+++ Tools/verdict.py (proposed)
@@ -180,5 +180,9 @@
     p = T.pretty(name)
     if "::" not in p:
-        return re.search(r"\b" + re.escape(p) + r"\b", limited_text) is not None
+        if p[:1].isalnum() or p[:1] == "_":
+            return re.search(r"\b" + re.escape(p) + r"\b", limited_text) is not None
+        # A name pretty() leaves mangled (template members such as ?SetCapacity@?$TArray@...) starts with '?', so
+        # a leading \b can never match it; look for the whole mangled name between non-name characters instead.
+        return re.search(r"(?<![\w?@$])" + re.escape(p) + r"(?![\w?@$])", limited_text) is not None
     cls, meth = p.split("::", 1)
     if p in limited_text:
```

