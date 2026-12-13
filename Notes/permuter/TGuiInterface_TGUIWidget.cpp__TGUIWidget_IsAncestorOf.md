# Permuter: TGUIWidget::IsAncestorOf in Src\TGuiInterface\TGUIWidget.cpp

Started 2026-11-13 19:35, seed None, 30 rounds x 20 variants. Score: bytes without a counterpart in the original (0 = exact). An exact result is a candidate until a normal build round verifies it.

Start (unchanged file): score 14
- round   1: 2 variants, best of round 14, best so far 14
Round 2: no new rewrites left - stopped.

Tried 3 variants (0 did not compile). Best score 14.

### score 14: swap operands

```diff
--- current
+++ variant
@@ -1,4 +1,4 @@
 
-    if (descendant == 0) {
+    if (0 == descendant) {
         return false;
     }
```

### score 14: if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -1,4 +1,4 @@
 
-    if (descendant == 0) {
+    if (!descendant) {
         return false;
     }
```

