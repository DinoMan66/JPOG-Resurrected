# Trial of tool proposal 'safedisc_stub' - JPOGDecompiled

Run 2026-12-13 16:01 by AntiCheat/anticheat.py. Proposal hash `b108486bb486199c`.

**Result: LOOSER - review every newly accepted function below**

- functions verified: 11947 rows with the current tools (10523 MATCH), 11947 with the proposed tools (10551 MATCH)
- newly accepted (MISMATCH -> MATCH): **28**
- newly rejected (MATCH -> MISMATCH): 0
- tier changes: 0;  other status/note changes: 0
- not tested here (build scripts): none

## Newly accepted - each one must be explained by PROPOSAL.md

- `??0ASteer@@QAE@XZ` 0x643760 (function): MISMATCH -> MATCH
- `?CreateObject@ADNAModificationDialog@@CGPAVTObject@Toshi@@XZ` 0x571d40 (function): MISMATCH -> MATCH
- `?CreateObject@ADinoInfo@@CGPAVTObject@Toshi@@XZ` 0x5fe920 (function): MISMATCH -> MATCH
- `?CreateObject@ADinoSummaryDialog@@CGPAVTObject@Toshi@@XZ` 0x56eae0 (function): MISMATCH -> MATCH
- `?CreateObject@AFossilHuntDialog@@CGPAVTObject@Toshi@@XZ` 0x590e10 (function): MISMATCH -> MATCH
- `?CreateObject@AHeadOfficeGameEventDialog@@CGPAVTObject@Toshi@@XZ` 0x5a9130 (function): MISMATCH -> MATCH
- `?CreateObject@AKinematicsObstructionCircle@@CGPAVTObject@Toshi@@XZ` 0x6462b0 (function): MISMATCH -> MATCH
- `?CreateObject@AMiniGameController@@CGPAVTObject@Toshi@@XZ` 0x691be0 (function): MISMATCH -> MATCH
- `?CreateObject@AMusterTrigger@@CGPAVTObject@Toshi@@XZ` 0x6ac310 (function): MISMATCH -> MATCH
- `?CreateObject@ATriggerPlaceState@@CGPAVTObject@Toshi@@XZ` 0x567fd0 (function): MISMATCH -> MATCH
- `?CreateObject@AWildLifeAnalyserComponent@@CGPAVTObject@Toshi@@XZ` 0x5c18a0 (function): MISMATCH -> MATCH
- `?CreateObjectInPlace@StaticCameraTransition@ACameraMove@@CGPAVTObject@Toshi@@PAX@Z` 0x511320 (function): MISMATCH -> MATCH
- `?GetBonusChoiceIndex@AVisShopComponent@@QAEXAAVPPropertyValue@@@Z` 0x4ff6d0 (function): MISMATCH -> MATCH
- `?GetCurrentDinoClass@AHatcheryComponent@@QAEXAAVPPropertyValue@@@Z` 0x5066e0 (function): MISMATCH -> MATCH
- `?GetLastMonthCost@AStaffController@@QAEXAAVPPropertyValue@@@Z` 0x4ebc70 (function): MISMATCH -> MATCH
- `?GetTotalThroughput@ACommonBuildingComponent@@QAEXAAVPPropertyValue@@@Z` 0x4ef050 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@QAE_NAAHPBD1@Z` 0x46c8e0 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@QAE_NAAMABVTPCString@Toshi@@1@Z` 0x49a8f0 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@QAE_NAAMPBD1@Z` 0x46c800 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@QAE_NAAVTVector2@Toshi@@PBD1@Z` 0x46c6b0 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@QAE_NAAVTVector3@Toshi@@ABVTPCString@3@1@Z` 0x49aa70 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@SG_NAAIABVTPCString@Toshi@@PBVPProperties@@@Z` 0x49ab30 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@SG_NAAIPBDPBVPProperties@@@Z` 0x46c5a0 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@SG_NAAVTVector2@Toshi@@PBDPBVPProperties@@@Z` 0x46c460 (function): MISMATCH -> MATCH
- `?GetUnitAttribute@AUnitFactoryUnitType@@SG_NAAVTVector3@Toshi@@ABVTPCString@3@PBVPProperties@@@Z` 0x49ad10 (function): MISMATCH -> MATCH
- `?GetVelocity@ASafariSteer@@UAE?AVTVector3@Toshi@@XZ` 0x643390 (function): MISMATCH -> MATCH
- `?GetVisitorCapacity@AVisComponent@@QAEXAAVPPropertyValue@@@Z` 0x4f81f0 (function): MISMATCH -> MATCH
- `?GetVisitorStatusRescue@AVisitorInterface@@QAEXAAVPPropertyValue@@@Z` 0x68a260 (function): MISMATCH -> MATCH

## Diff

```diff
--- Tools/symcheck.py (current)
+++ Tools/symcheck.py (proposed)
@@ -71,4 +71,10 @@
         self._shadow = None
 
+    def section_of(self, va):
+        for name, vs, rva, rs, rp in self.secs:
+            if rva <= va - self.base < rva + max(vs, rs):
+                return name.rstrip(b"\0").decode("latin1")
+        return ""
+
     def shadow_imports(self):
         """The binary's own import slots when a copy-protection wrapper (SafeDisc in SimJP.exe) has replaced the
@@ -191,4 +197,7 @@
         got = pe.imports.get(target) or pe.shadow_imports().get(target)
         if got is None:
+            sec = pe.section_of(target)
+            if sec.startswith((".cms", "PSGSFD")):     # SafeDisc rewrote this call to go through its own stub
+                return "unverified", f"{sym}: the original calls through the SafeDisc stub at {target:#x}"
             return "bad", f"{sym}: original uses {target:#x}, not an import slot"
         return ("ok", "") if got[1] == want or got[1].split("@")[0].lstrip("_") == want else \
```

