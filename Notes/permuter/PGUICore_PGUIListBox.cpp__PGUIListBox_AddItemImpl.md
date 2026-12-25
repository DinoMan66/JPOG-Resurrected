# Permuter: PGUIListBox::AddItemImpl in Src\PGUICore\PGUIListBox.cpp

Started 2026-11-13 19:35, seed None, 30 rounds x 20 variants. Score: bytes without a counterpart in the original (0 = exact). An exact result is a candidate until a normal build round verifies it.

Start (unchanged file): score 17
- round   1: 8 variants, best of round 17, best so far 17
Round 2: no new rewrites left - stopped.

Tried 9 variants (0 did not compile). Best score 17.

### score 17: swap operands

```diff
--- current
+++ variant
@@ -1,5 +1,5 @@
 
     m_oItemData.InsertTail(item);
-    if (m_pFirstItem == 0) {
+    if (0 == m_pFirstItem) {
         m_pFirstItem = item;
     }
```

### score 17: if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -1,5 +1,5 @@
 
     m_oItemData.InsertTail(item);
-    if (m_pFirstItem == 0) {
+    if (!m_pFirstItem) {
         m_pFirstItem = item;
     }
```

### score 17: swap operands; if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -1,8 +1,8 @@
 
     m_oItemData.InsertTail(item);
-    if (m_pFirstItem == 0) {
+    if (!m_pFirstItem) {
         m_pFirstItem = item;
     }
-    if (m_pSelectedItem == 0) {
+    if (0 == m_pSelectedItem) {
         SelectItemImpl(item);
     }
```

### score 17: swap operands; swap operands

```diff
--- current
+++ variant
@@ -1,8 +1,8 @@
 
     m_oItemData.InsertTail(item);
-    if (m_pFirstItem == 0) {
+    if (0 == m_pFirstItem) {
         m_pFirstItem = item;
     }
-    if (m_pSelectedItem == 0) {
+    if (0 == m_pSelectedItem) {
         SelectItemImpl(item);
     }
```

### score 17: if (x)  <->  if (x != 0)

```diff
--- current
+++ variant
@@ -4,5 +4,5 @@
         m_pFirstItem = item;
     }
-    if (m_pSelectedItem == 0) {
+    if (!m_pSelectedItem) {
         SelectItemImpl(item);
     }
```

