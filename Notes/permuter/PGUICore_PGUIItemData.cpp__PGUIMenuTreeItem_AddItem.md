# Permuter: PGUIMenuTreeItem::AddItem in Src\PGUICore\PGUIItemData.cpp

Started 2026-11-13 19:35, seed None, 30 rounds x 20 variants. Score: bytes without a counterpart in the original (0 = exact). An exact result is a candidate until a normal build round verifies it.

Start (unchanged file): score 11
- round   1: 1 variants, best of round 12, best so far 11
Round 2: no new rewrites left - stopped.

Tried 2 variants (0 did not compile). Best score 11.

### score 12: swap statements

```diff
--- current
+++ variant
@@ -1,4 +1,4 @@
 
+    m_oChildren.InsertTail(item);
     item->m_pParent = this;
-    m_oChildren.InsertTail(item);
 
```

