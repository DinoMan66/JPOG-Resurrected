# Permuter: PGUITableBox::AddItemImpl in Src\PGUICore\PGUITableBox.cpp

Started 2026-11-13 19:35, seed None, 30 rounds x 20 variants. Score: bytes without a counterpart in the original (0 = exact). An exact result is a candidate until a normal build round verifies it.

Start (unchanged file): score 17
- round   1: 8 variants, best of round 17, best so far 17
Round 2: no new rewrites left - stopped.

Tried 9 variants (0 did not compile). Best score 17.

### score 17: swap operands; swap operands

```diff
--- current
+++ variant
@@ -1,8 +1,8 @@
 
     m_oRows.InsertTail(row);
-    if (m_pFirstRow == 0) {
+    if (0 == m_pFirstRow) {
         m_pFirstRow = row;
     }
-    if (m_pSelectedRow == 0) {
+    if (0 == m_pSelectedRow) {
         SelectItemImpl(row);
     }
```

### score 17: swap operands

```diff
--- current
+++ variant
@@ -1,5 +1,5 @@
 
     m_oRows.InsertTail(row);
-    if (m_pFirstRow == 0) {
+    if (0 == m_pFirstRow) {
         m_pFirstRow = row;
     }
```

### score 17: swap operands; swap operands; swap operands

```diff
--- current
+++ variant
@@ -4,5 +4,5 @@
         m_pFirstRow = row;
     }
-    if (m_pSelectedRow == 0) {
+    if (0 == m_pSelectedRow) {
         SelectItemImpl(row);
     }
```

### score 17: if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -4,5 +4,5 @@
         m_pFirstRow = row;
     }
-    if (m_pSelectedRow == 0) {
+    if (!m_pSelectedRow) {
         SelectItemImpl(row);
     }
```

### score 17: if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -1,5 +1,5 @@
 
     m_oRows.InsertTail(row);
-    if (m_pFirstRow == 0) {
+    if (!m_pFirstRow) {
         m_pFirstRow = row;
     }
```

