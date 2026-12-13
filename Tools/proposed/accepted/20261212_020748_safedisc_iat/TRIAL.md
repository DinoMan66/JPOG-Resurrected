# Trial of tool proposal 'safedisc_iat' - JPOGDecompiled

Run 2026-12-12 02:01 by AntiCheat/anticheat.py. Proposal hash `8e7c4e08ebe6f367`.

**Result: LOOSER - review every newly accepted function below**

- functions verified: 7744 rows with the current tools (6955 MATCH), 7744 with the proposed tools (6989 MATCH)
- newly accepted (MISMATCH -> MATCH): **34**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 1
- not tested here (build scripts): none

## Newly accepted - each one must be explained by PROPOSAL.md

- `?ApplyForce@AAirSteer@@IAEXABVTVector3@Toshi@@@Z` 0x62db90 (function): MISMATCH -> MATCH
- `?ConstMaxPitch@ADebugCamera@@UBEMXZ` 0x48d650 (function): MISMATCH -> MATCH
- `?ConstMinPitch@ADebugCamera@@UBEMXZ` 0x48d670 (function): MISMATCH -> MATCH
- `?CreateObject@AAnimatableObject@@CGPAVTObject@Toshi@@XZ` 0x654e50 (function): MISMATCH -> MATCH
- `?CreateObject@ABuildingSteer@@CGPAVTObject@Toshi@@XZ` 0x62f910 (function): MISMATCH -> MATCH
- `?CreateObject@ACreatureSteer@@CGPAVTObject@Toshi@@XZ` 0x63e230 (function): MISMATCH -> MATCH
- `?CreateObject@ADynamicsSteer@@CGPAVTObject@Toshi@@XZ` 0x6300f0 (function): MISMATCH -> MATCH
- `?CreateObject@ALODRoadSteer@@CGPAVTObject@Toshi@@XZ` 0x635370 (function): MISMATCH -> MATCH
- `?CreateObject@AParkInfo@@CGPAVTObject@Toshi@@XZ` 0x5cbb20 (function): MISMATCH -> MATCH
- `?CreateObject@AParkManager@@CGPAVTObject@Toshi@@XZ` 0x5d24d0 (function): MISMATCH -> MATCH
- `?CreateObject@ASafariSteer@@CGPAVTObject@Toshi@@XZ` 0x643410 (function): MISMATCH -> MATCH
- `?CreateObject@AStationarySteer@@CGPAVTObject@Toshi@@XZ` 0x643720 (function): MISMATCH -> MATCH
- `?CreateObject@AWeatherManager@@CGPAVTObject@Toshi@@XZ` 0x5fce10 (function): MISMATCH -> MATCH
- `?GetAge@AUnitDinosaur@@QAEXAAVPPropertyValue@@@Z` 0x4ced80 (function): MISMATCH -> MATCH
- `?GetDNA@AUnitDinosaur@@QAEXAAVPPropertyValue@@@Z` 0x4ced20 (function): MISMATCH -> MATCH
- `?GetExperience@AUnitDinosaur@@QAEXAAVPPropertyValue@@@Z` 0x4ced00 (function): MISMATCH -> MATCH
- `?GetFacingDir@ACreatureSteer@@UAE?AVTVector3@Toshi@@XZ` 0x498a00 (function): MISMATCH -> MATCH
- `?GetFacingDir@ACreatureSteer@@UAEXAAVTVector3@Toshi@@@Z` 0x498aa0 (function): MISMATCH -> MATCH
- `?GetFacingDir@ADynamicsSteer@@UAE?AVTVector3@Toshi@@XZ` 0x630000 (function): MISMATCH -> MATCH
- `?GetFacingDir@ADynamicsSteer@@UAEXAAVTVector3@Toshi@@@Z` 0x62ffe0 (function): MISMATCH -> MATCH
- `?GetMovementDir@ACreatureSteer@@UAE?AVTVector3@Toshi@@XZ` 0x4989c0 (function): MISMATCH -> MATCH
- `?GetMovementDir@ACreatureSteer@@UAEXAAVTVector3@Toshi@@@Z` 0x63e130 (function): MISMATCH -> MATCH
- `?GetMovementDir@AStationarySteer@@UAE?AVTVector3@Toshi@@XZ` 0x46a370 (function): MISMATCH -> MATCH
- `?GetMovementDir@AStationarySteer@@UAEXAAVTVector3@Toshi@@@Z` 0x46a2b0 (function): MISMATCH -> MATCH
- `?GetParkDensity@AParkInfo@@QAEXAAVPPropertyValue@@@Z` 0x5cb990 (function): MISMATCH -> MATCH
- `?GetParkPopulation@AParkInfo@@QAEXAAVPPropertyValue@@@Z` 0x5cb9d0 (function): MISMATCH -> MATCH
- `?GetParkSecurityRating@AParkInfo@@QAEXAAVPPropertyValue@@@Z` 0x5cb970 (function): MISMATCH -> MATCH
- `?GetParkStatus@AParkInfo@@QAEXAAVPPropertyValue@@@Z` 0x5cba10 (function): MISMATCH -> MATCH
- `?GetSpeciesName@AUnitDinosaur@@QAEXAAVPPropertyValue@@@Z` 0x4cedd0 (function): MISMATCH -> MATCH
- `?GetSpeed@AAirSteer@@UAEMXZ` 0x4686c0 (function): MISMATCH -> MATCH
- `?GetVelocity@AStationarySteer@@UAE?AVTVector3@Toshi@@XZ` 0x46a390 (function): MISMATCH -> MATCH
- `?GetVelocity@AStationarySteer@@UAEXAAVTVector3@Toshi@@@Z` 0x46a2d0 (function): MISMATCH -> MATCH
- `?GetVelocity@ASteerKinematicsSimple2D@@UAE?AVTVector3@Toshi@@XZ` 0x6479c0 (function): MISMATCH -> MATCH
- `?ThrowEvent_JeepDestroyed@ASafariSteer@@QAEXXZ` 0x6431c0 (function): MISMATCH -> MATCH

## Other changes

- `??0ASteer@@QAE@XZ` 0x643760 (function): MISMATCH -> MISMATCH - relocation target differs: __imp_??0TGenericEmitter@Toshi@@IAE@PAX@Z: original uses 0xd8cec0, not an import slot

## Diff

```diff
--- Tools/symcheck.py (current)
+++ Tools/symcheck.py (proposed)
@@ -69,4 +69,34 @@
                     k += 1
                 o += 20
+        self._shadow = None
+
+    def shadow_imports(self):
+        """The binary's own import slots when a copy-protection wrapper (SafeDisc in SimJP.exe) has replaced the
+        import directory with its own: runs of 8 or more consecutive dwords that are RVAs of hint/name entries
+        (2-byte hint, then a printable name). The code still calls through these slots; the loader-visible table
+        is the wrapper's. -> {slot va: ("(original IAT)", name)}"""
+        if self._shadow is not None:
+            return self._shadow
+        d, out = self.d, {}
+        name_ok = lambda b: b and all(32 < c < 127 for c in b)
+        for name, vs, va, rs, rp in self.secs:
+            run = []
+            for o in range(rp, rp + rs - 3, 4):
+                v = struct.unpack_from("<I", d, o)[0]
+                no = self.r2o(v) if 0 < v < self.size else None
+                nm = d[no + 2:no + 600].split(b"\0")[0] if no is not None else b""
+                if name_ok(nm):
+                    run.append((self.base + va + (o - rp), nm.decode("latin1")))
+                    continue
+                if v == 0 and run:              # a zero ends one DLL's slots; the next DLL follows
+                    run.append(None)
+                    continue
+                if sum(1 for x in run if x) >= 8:
+                    out.update(x for x in run if x)
+                run = []
+            if sum(1 for x in run if x) >= 8:
+                out.update(x for x in run if x)
+        self._shadow = {k: ("(original IAT)", v) for k, v in out.items() if k not in self.imports}
+        return self._shadow
     def r2o(self, rva):
         for name, vs, va, rs, rp in self.secs:
@@ -159,5 +189,5 @@
     if sym.startswith("__imp_"):
         want = import_name(sym)
-        got = pe.imports.get(target)
+        got = pe.imports.get(target) or pe.shadow_imports().get(target)
         if got is None:
             return "bad", f"{sym}: original uses {target:#x}, not an import slot"
```

