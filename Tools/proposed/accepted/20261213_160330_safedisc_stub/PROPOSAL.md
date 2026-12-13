# safedisc_stub: calls SafeDisc rewrote are "unverified", not wrong

**What:** symcheck.py's `__imp_` check answers "unverified" instead of "bad" when the original's target lies in
one of SafeDisc's own sections (`.cms_t`, `.cms_d`, `PSGSFD*`). It adds `PEInfo.section_of()`.
(It builds on safedisc_iat, which is already accepted.)

**Why:** SafeDisc replaced some of SimJP.exe's import calls with a call into its own stub at 0xd8cec0. In the
2026-12-12 06:36 run, `ADinoInfo::CreateObject`, `ASafariSteer::GetVelocity` and `ASteer::ASteer` all call
0xd8cec0 for three different imports (`tmalloc`, `TVector3::operator*`, the `TGenericEmitter` constructor).
The original no longer says which import it meant, so the reference cannot be checked either way.

**How it stays strict:** only targets inside SafeDisc's sections get this answer. A wrong normal import slot is
still "bad", and so is any other address. The bytes must still match. These functions show up as matched
WITH an unverified reference, exactly as functions whose callee address is not known yet.

**Expected effect:** the 3 functions above move from MISMATCH to MATCH (with 1 unverified reference each).
Nothing else should change.
