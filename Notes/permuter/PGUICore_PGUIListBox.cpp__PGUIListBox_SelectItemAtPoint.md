# Permuter: PGUIListBox::SelectItemAtPoint in Src\PGUICore\PGUIListBox.cpp

Started 2026-11-13 19:35, seed None, 30 rounds x 20 variants. Score: bytes without a counterpart in the original (0 = exact). An exact result is a candidate until a normal build round verifies it.

Start (unchanged file): score 15
- round   1: 20 variants, best of round 15, best so far 15
- round   2: 2 variants, best of round 45, best so far 15
- round   3: 1 variants, best of round 15, best so far 15
Round 4: no new rewrites left - stopped.

Tried 24 variants (8 did not compile). Best score 15.

### score 15: split declaration and assignment

```diff
--- current
+++ variant
@@ -1,5 +1,6 @@
 
     Toshi::TGUIWidget* widget = GetChildAtPoint(x, y, 4, 4);
-    PGUIItemData* item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
+    PGUIItemData* item;
+    item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
     SelectItemImpl(item);
     RefreshItemList();
```

### score 15: split declaration and assignment

```diff
--- current
+++ variant
@@ -1,4 +1,5 @@
 
-    Toshi::TGUIWidget* widget = GetChildAtPoint(x, y, 4, 4);
+    Toshi::TGUIWidget* widget;
+    widget = GetChildAtPoint(x, y, 4, 4);
     PGUIItemData* item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
     SelectItemImpl(item);
```

### score 15: split declaration and assignment; split declaration and assignment

```diff
--- current
+++ variant
@@ -1,5 +1,7 @@
 
-    Toshi::TGUIWidget* widget = GetChildAtPoint(x, y, 4, 4);
-    PGUIItemData* item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
+    Toshi::TGUIWidget* widget;
+    widget = GetChildAtPoint(x, y, 4, 4);
+    PGUIItemData* item;
+    item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
     SelectItemImpl(item);
     RefreshItemList();
```

### score 15: split declaration and assignment; reorder declarations

```diff
--- current
+++ variant
@@ -1,5 +1,6 @@
 
+    PGUIItemData* item;
     Toshi::TGUIWidget* widget = GetChildAtPoint(x, y, 4, 4);
-    PGUIItemData* item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
+    item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
     SelectItemImpl(item);
     RefreshItemList();
```

### score 15: split declaration and assignment; reorder declarations; split declaration and assignment

```diff
--- current
+++ variant
@@ -1,5 +1,7 @@
 
-    Toshi::TGUIWidget* widget = GetChildAtPoint(x, y, 4, 4);
-    PGUIItemData* item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
+    PGUIItemData* item;
+    Toshi::TGUIWidget* widget;
+    widget = GetChildAtPoint(x, y, 4, 4);
+    item = widget ? FindWidgetItem(static_cast<PGUIListItem*>(widget)) : 0;
     SelectItemImpl(item);
     RefreshItemList();
```

