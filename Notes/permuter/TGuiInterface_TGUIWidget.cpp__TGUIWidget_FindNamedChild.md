# Permuter: TGUIWidget::FindNamedChild in Src\TGuiInterface\TGUIWidget.cpp

Started 2026-11-13 19:35, seed None, 30 rounds x 20 variants. Score: bytes without a counterpart in the original (0 = exact). An exact result is a candidate until a normal build round verifies it.

Start (unchanged file): score 14
- round   1: 20 variants, best of round 14, best so far 14
- round   2: 1 variants, best of round 16, best so far 14
Round 3: no new rewrites left - stopped.

Tried 22 variants (0 did not compile). Best score 14.

### score 14: swap operands; swap operands; swap operands

```diff
--- current
+++ variant
@@ -6,5 +6,5 @@
         }
         TGUIWidget* found = it->FindNamedChild(name);
-        if (found != 0) {
+        if (0 != found) {
             return found;
         }
```

### score 14: split declaration and assignment

```diff
--- current
+++ variant
@@ -5,5 +5,6 @@
             return it.Get();
         }
-        TGUIWidget* found = it->FindNamedChild(name);
+        TGUIWidget* found;
+        found = it->FindNamedChild(name);
         if (found != 0) {
             return found;
```

### score 14: swap operands; split declaration and assignment

```diff
--- current
+++ variant
@@ -5,6 +5,7 @@
             return it.Get();
         }
-        TGUIWidget* found = it->FindNamedChild(name);
-        if (found != 0) {
+        TGUIWidget* found;
+        found = it->FindNamedChild(name);
+        if (0 != found) {
             return found;
         }
```

### score 14: if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -6,5 +6,5 @@
         }
         TGUIWidget* found = it->FindNamedChild(name);
-        if (found != 0) {
+        if (found) {
             return found;
         }
```

### score 14: split declaration and assignment; if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -5,6 +5,7 @@
             return it.Get();
         }
-        TGUIWidget* found = it->FindNamedChild(name);
-        if (found != 0) {
+        TGUIWidget* found;
+        found = it->FindNamedChild(name);
+        if (found) {
             return found;
         }
```

