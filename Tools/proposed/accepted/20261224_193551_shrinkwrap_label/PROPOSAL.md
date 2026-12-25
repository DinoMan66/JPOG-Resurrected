# shrinkwrap_label: an ordinary push is no longer labelled "shrink-wrap"

What:     one line in triage_lib.py, in classify(): is_cs_push() now always answers True or False.
          `mnem(t) == "push" and len(regs_of(t)) == 1 and regs_of(t) <= CALLEE_SAVED`

Why:      the old line returned an empty set for a push of anything but a callee-saved register (`push eax`, `push 0`)
          and False for any other instruction. classify() compares the two sides with !=, and set() != False is true,
          so such a pair was labelled "shrink-wrap" although no saved register is involved. "shrink-wrap" is a
          compiler-limited kind: verdict.py files it after 2 attempts instead of leaving it open as a source difference.
          Example: AHeadOfficePerformanceDialog::OnActivate (ours `mov edx,[edi+0x74]`, original `push 0`) was filed
          as compiler-limited, shrink-wrap, after 2 attempts.

Expected: neutral. No function changes between MATCH and MISMATCH: classify() only names the kind of difference of a
          function that already failed. From now on such a difference is called what it is (mostly "source").
          Real saved-register differences (`push ebx` against `sub esp,N`) keep the label.
          Nothing is unfiled by this: COMPILER_LIMITED.md and attempts.csv stay as they are until the user's
          mismatch sessions.

Tested:   verdict.py (dry run) over the listings of round 965, old and new classify() side by side on all 1,275
          mismatches: exactly 1 label differs, the function above (shrink-wrap -> source). The five shader DLLs
          (TLineShader, TSkinShader, TSpriteShader, TSysShader, TTerrainShader) were not in that test.
