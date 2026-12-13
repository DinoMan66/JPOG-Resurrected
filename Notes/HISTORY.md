# History - JPOG

The "Current state" section of CLAUDE.md as it was on 2026-11-12, kept whole when CLAUDE.md was shortened.
Newer sessions are in CLAUDE.md; move an entry here when CLAUDE.md has more than three.

## Entries moved from CLAUDE.md on 2026-12-13
- **2026-12-12 (SimJP.exe, rounds up to 709; ended early on the usage limit).** Last SCORED build is round 708: scoreall SimJP 5,239 matched,
  774 open, 12 compiler-limited, 7,639 not written (scoreall only; anti-cheat results for this work not reviewed here). Round 709 (52 files)
  was committed and queued but NOT scored: it was only syntax-checked with clang, so score it first and fix any compile errors. Round 710
  edits were never copied to the PC. Changed bases: AVisFoodComponent/AVisShopComponent -> AUnitComponent; and in 709: ABalloonSteer ->
  AHelicopterSteer, ADinopediaDialog -> AFullScreenDialog, AManualInteraction/ARoadPairInteraction -> ASteerInteraction. New headers in 709:
  AFullScreenDialog.h, TInputInterface.h. Check for regressions from these and from the Toshi::TManagedPtr<AUnitProxy> member changes (708).
  Open: AVisibleUnit SetHashing/SetControl/SetMovement/SetAesthetics [regalloc, 1/2]; AVisShopComponent::GetServiceQuality fix untested.
  Slot 0xd8cec0 / TApplication destructor stubs cannot be matched. Not done: FOR_OPUS.md and PERMUTER_TARGETS.txt lines for this session.
  Next step: score round 709, then continue the small SimJP functions.
- **2026-12-12 (SimJP.exe, rounds 669-692, includes a VM crash and restart).** scoreall (NOT anti-cheat verified): SimJP.exe: 4361 matched | 723 open differences | 4 compiler-limited | 8576 not written yet (2453 matched at round 668). Main source: script accessors `AParam AActiveUnit::X` / `AParam AMission::X`, class registration functions, small getters. Lever: ICC inlines an exported accessor only if it is defined inline in the header with __declspec(dllexport). Open: AParam::GetInt32 is a shrink-wrap diff and many AMission functions that use it differ in register choice (fix GetInt32 first); float-argument functions have a 4-byte stack diff; AVisBalloonComponent.h still declares a stub `AWeatherManager` that duplicates AWeatherManager.h (merge them). A header error in round 689 was fixed in round 690; rounds 690-692 compiled clean. Anti-cheat NOT run on these rounds. Next: run the anti-cheat, then fix GetInt32 and continue the AActiveUnit/AMission accessors.

## Entries moved from CLAUDE.md on 2026-12-12
- **2026-11-14 (TRenderD3DInterface, rounds 530-568, largest-first session).** scoreall: TRenderD3DInterface 144 -> 227 matched (13 open, 2 compiler-limited, 68 not written); regress rebuilds after the shared-header changes (TObject.h, TMath.h, TModel.h, TTextureResource.h): TRenderInterface 923 / TGuiInterface 716 / PGUICore 475 / PPropertyParser 206 / TInputDXInterface 92 / TInputInterface 85, all unchanged. Levers: gamma/colour helpers (TMath::Clip/Gain, GetHALMemInfo), index/vertex pool and block resources, TModelD3D (TModel slots renamed to the exported Create/Delete/Load/Unload/LoadTMDHAL; inline IsLoaded in TModel.h), the SAFE_RELEASE macro (original double null test, in d3d8min.h with the evidence comment), CreateModel, DestroyDisplay/AdjustDisplay, FailedD3D/FailedDisplay message boxes (strings read from the original), accelerator table, SetTextureAddressMode/SetDefaultRenderStates (new D3D enums), TTextureFactoryHAL::CreateTextureFromFile (friend + overload slot order: ICC gives overloaded virtuals their slots in reverse declaration order). Open/parked (in PERMUTER_TARGETS.txt and FOR_OPUS.md): IsTextureFormatSupported, Supports32BitTextures (filed), TMSWindow::Destroy and CreateAcceleratorTableA (the original does not inline the small callees), TVertexBlockResource::DestroyHAL, DestroyAdapterDatabase, TIndexBlockResource copy ctor. Handed to Opus: 7 lines. Placeholders renamed: m_iUnk10 -> m_hInstance (TMSWindow). Anti-cheat NOT re-run. Last build round: round-568. Next step: TRenderD3DInterface emitter/TWString/TD3DAdapter headers (BeginScene/EndScene/Update/Create/Destroy), HALBuffer structs, then the smaller DLLs without a Src dir (TRenderD3DInterface is the largest DLL already started; continue with the next unstarted DLL).
- **2026-11-13 (PGUICore + TGuiInterface, rounds 468-516, evening session).** scoreall: PGUICore 456 -> 475 matched (59 open, 15 compiler-limited, 274 not written; PGUIDialog::OnButtonPress now matches, TGUIScreen::GetPointerPositionX/Y moved inline into the header); TGuiInterface 689 -> 716 (49 open, 26 compiler-limited, 368 not written; new minimal TGUIInputContext.h/.cpp with SetScreen, TGUIScreen::SetInputContext, TGUIScreen::OnButtonRelease; FindLayoutClass/FindComponentClass filed 2/2). Levers: GetStaticWidgetInfo/ms_widget_info on the 11 PGUICore widgets, TGUIInterface class-list statics (Add*/Get*ClassList), TGUIFont::SetScale, TGUIScreen accessors and members (+0xF8..+0x140), Clone for ListBox/MenuDialog/MenuBar/SliderBar/TableBox (MenuBar/SliderBar/TableBox needed trailing member placeholders m_unkAC/m_unkB4/m_unkDC to get the object size right; the TableBox member layout before +0xDC does not match its constructor and needs a rework). Open: Find*Class loops and FindFont/DeleteAllSkus (shrink-wrap/regalloc), TNodeList InsertTail family, dtor 'set vtable then call base' wall. Handed to Opus: 6 lines in FOR_OPUS.md. No placeholders renamed. Anti-cheat NOT re-run. Last build round: round-516. Next step: fix the PGUITableBox member layout against its ctor (0x18d90: emitters at +0x8C/+0x98, list at +0xA4), TGUIInputManager slots, then the smaller DLLs (no Src dir yet).
- **2026-11-13 (PGUICore, session 07:14-09:09 UTC, rounds up to 467).** scoreall: PGUICore 433 matched (62 open differences, 14 compiler-limited,
  314 not written yet; the last full figure of the previous list was 399 at round 436). Anti-cheat NOT re-run: scoreall numbers only. New/extended
  sources: PGUIMenuDialog/MenuBar/MenuTree (FindItemData, GetItemAtIndex, OnButtonRepeat, AddMenus/RemoveMenus, InvokeMenu(int,int,int)),
  PGUIMenuTreeItem (RemoveItem, ChooseChildItem, ChooseNextItem, FindChildItem), PGUIListBox (NotifyFocusLost, OnButtonRepeat, FindItemWidget,
  FindWidgetItem, GetFirstItemWidget, Deserialise, DeleteItemList; new TU PGUIListBoxStyles.cpp for the style properties), PGUITableBox
  (OnButtonRepeat, IsItemVisible), PGUIButton/PGUILayoutManager abstract factories, DiscLayout Val_offsetangle, TableBox Initialise/InsertStampWidgets, MenuTreeItemStyle::GetParameterCount, OverlayLayout::SetForceSameWidth, GridLayout::SetNumRows. Open walls (2/2 or 1/2, in
  PERMUTER_TARGETS.txt): TNodeList::InsertTail hoisted-lea family (ListBox/TableBox AddItemImpl, MenuTreeItem::AddItem, DiscardButton x2,
  DiscardDialog), callee-saved rotation (RemoveAllItemsImpl x2, SizeToFit, EnsureVisibleImpl x2), Val_ regalloc, PropagateState (stack frame).
  Not written: functions that need TGUIWidget slots 34+ (slot 33 = Pack, 34 = Layout(-1,-1)), TGUIScreen members (+0x114/+0x118, +0xCC stack),
  emitters (Throw), TMath::PI (kernel-internal header only), the TGUIInterface FindStyleInstance declaration. Last build round: round-467.
  Next step: declare TGUIWidget slots 34-41 in TGUIWidget.h (check that TGuiInterface's vtable still links), then Layout/Paint/UpdateSelection
  families; then PGUICore ctors/dtors and InitialiseStatic/DeinitialiseStatic; then the next smaller DLL (TRenderD3DInterface).

## Current state (2026-10-29, TGuiInterface session, rounds 192-225) (archived 2026-11-12)
- **2026-11-10 (setup update).** TGFXFileInstanceObject.cpp: the shader accessors used raw offsets
  (`*(int*)((char*)this + 0x30)`), now declared members of TGFXInstanceShaderI (m_iTextureStagesState 0x30,
  m_unk34, m_fAlpha 0x38) - round-258 (TRenderInterface) was queued to confirm that Render still matches; check its
  result first. New rules: raw offset arithmetic, steering pragmas, `original macro:` evidence for boilerplate
  macros (the CreateObject / CreateObjectInPlace family is a candidate), notes through Notes\NOTES_INDEX.md,
  wall budget (section "Mismatch sessions"). Last build round: round-258.
- **Mismatch clean-up, rounds 228-242 (all DLLs).** scoreall (full build round-241): TKernelInterface 977 -> 1004 matched
  (24 open, 57 compiler-limited), TGuiInterface 490 -> 504, TRenderInterface 923, PPropertyParser 201, TInputInterface 90,
  TInputDXInterface 97, TApplication 20; no regressions. scoreall numbers only until the anti-cheat is re-run. Main levers:
  missing header inlines found from call-site evidence (MATCHING_NOTES "Header inlines and call-site evidence"), TU splits
  (TKernelDebugFile.cpp, TGUIEffectManagerCreate.cpp, TVectorCalls.cpp), struct sizes (ISO9660Directory/File), TMemory's two
  TNodeList<MemBlockSlot> lists, and source bugs (TGUIWidget::AllowsFocus returns 0). Most of what is left is register
  allocation, scheduling, block layout or x87 constant size (see COMPILER_LIMITED.md); the rest are unwritten bodies (the GUI
  InitialiseStatic/DeinitialiseStatic property-set code, TGUIWindow/TGUILayoutInfo/TGUIWidgetInfo ctors and dtors).
  Anti-cheat 2026-10-29 21:55: 2,433 verified (readable), 285 mismatches, 0 wrong targets; its one hard-rule violation
  (packed statements in TRandom.cpp) is fixed. Last build round: round-246.
- **Mismatch clean-up, round 226 (TKernelInterface):** the 4 wrong-target string operator+ (anti-cheat 2026-10-29 13:26) fixed by
  moving every by-value TCString/TWString function into TCStringCtors.cpp (MATCHING_NOTES "round 226"). scoreall: 886 -> 900 matched,
  0 regressions; anti-cheat 14:22: 2,339 verified, 0 wrong targets. Round 227: TCString::Mid MATCH (901). Last build round: round-227.
- **TGuiInterface.dll (rounds 192-225, written from scratch).** scoreall at round 225: 490 matched, 47 open differences,
  7 compiler-limited, 0 need a human, 613 not written yet (22 matched at round 192). scoreall numbers only: the anti-cheat has NOT
  been re-run, VERIFIED_PROGRESS.md is stale. Same session: TKernelInterface 876 -> 888, PPropertyParser 201 -> 203.
- Sources in `Src\TGuiInterface\` (flags.txt empty), one header per class in `Src\include\`: TGUIFunction family, TGUIAudioContext,
  TGUIMemory, TGUIComponentInfo, TGUIRectangle/Alignment/Colour/Point, TGUIDisplayContext, TGUIStateRule/StyleState/StyleRootComponent,
  TGUILayoutInfo/PropertySpec, TGUIDeserialisable, TGUIElement, the five TGUI*Component classes (+ TGUIComponentConstructors.cpp: the
  default constructors live in their own file on purpose, see MATCHING_NOTES "TU-split rule"), the seven PPropertyBlock-derived
  TGUI*Block classes, TGUIWidget, TGUIWindow, TGUIStyle, TGUIWidgetInfo, TGUILayoutManager, TGUITextureSection/FontGlyph/TextureAnimation.
  Details: MATCHING_NOTES.md "TGuiInterface (rounds 192-208 ...)".
- Last build round: round-225. Open / retry candidates (all 2/2 or compiler-limited unless noted): TGUIWidget::AllowsFocus (source: the
  no-parent path returns 0, 2/2 used), GetInteriorWidth/Height (2/2), TGUIElement ctor, TGUIDeserialisable::ValidatePropertyInfo,
  TGUIIconComponent factories, TGUIHorizontalTripletComponent::GetPreferredSize, TGUIPropertySpec::IsEnumerated; the empty
  InitialiseStatic/DeinitialiseStatic stubs in the new classes are placeholders (the originals build the property sets).
- Not written yet / entangled: TGUIScreen (second vtable, 74 todo), TGUIInterface (72), TGUIFont (needs a hash table), TGUIWidgetAction
  (TDList/TFreeList/TGenericEmitter), TGUIActionMap, TGUIInputContext, TSortedArray<T, Comparator> (needed by every
  GetPropertyInfoOrderedSet = vf12), TGUIStateVarInfo, the `ms_oPropertySetOrdered` statics, all constructors/destructors of the new
  classes, Deserialise/Serialise bodies and the property Val_/Get_/Set_ functions that use other types.
- Next step: TSortedArray + the vf12/ordered-set statics (unlocks ~10 small functions per class), then the constructors of the
  classes written here, TGUIScreen accessors, then PGUICore.dll (823 functions).

### Earlier state (2026-10-29, TKernelInterface sessions, rounds 090-188)
- **TKernelInterface.dll (rounds 090-188).** scoreall at round 188: 876 matched, 115 open differences, 66 compiler-limited,
  1 need a human (TCString::Mid, attempt 4/2), 569 not written yet. These are scoreall numbers; the anti-cheat has NOT
  been re-run since, so VERIFIED_PROGRESS.md is stale. Run `C:\AntiCheat\anticheat.py` before quoting any number as verified.
  Session notes: MATCHING_NOTES.md "rounds 123-178" and "rounds 180-188".
- Sources in `Src\TKernelInterface\` (flags.txt empty on purpose, no `-Qsfalign`): TAABox, TPlane, TSphere,
  TVector2/3/4, TQuaternion, TMatrix44, TMath (+TMathData.cpp for the exported PI), TRandom, TSystem, TCString
  (TCString + TWString), TBitArray, TDList, TNodeList, TNTree, TPool, TFreeList, TKernelFiles (TFile family),
  TKernelClass (TClass), TKernelSystem (ISO9660 structs, TKernelInterface and TScheduler accessors).
  Kernel-internal headers: TKernelMisc.h, TKernelContainers.h, TGenericLists.h, TKernelFiles.h, TKernelClass.h,
  TKernelSystem.h. Details and the matching tricks are in MATCHING_NOTES.md ("TKernelInterface rounds 093-122").
- Open / filed lists and wall classes are in COMPILER_LIMITED.md and scoreall output (regalloc, shrink-wrap,
  sched, fp, branch). Retry candidates with 1/2 attempts left: TVector2::IsNormalised, TVector3::IsReasonable,
  SetUnitVectorProjection, SetVectorProjection, TMath::LineSegmentVsLine2D, ISO9660 operator=, TISOFileSystem ctor.
- Not written yet: TMemory (nested MemNode/MemBlock), TObject-based classes (TTask, TTimer, TScheduler body,
  TKernelInterface body), TLocale, TFileLexerUTF8/UTF16, string operator+ (needs an inline TCString ctor),
  x87 TMath functions (Sin/Cos/Tan/ATan2/SinCos/Pow/Log/Exp: probably need `__asm`, a user decision),
  the Ceil/Floor/Round family, TFileSystem Create/Open.
- Next step: TObject-style layout for TKernelInterface/TScheduler/TTask, TMemory, then more TKernelInterface
  FREE WIN clusters; after that TGuiInterface.dll (1157 functions, no Src dir yet) or PGUICore.dll (823).

### Earlier state (2026-10-27)
- **Mismatch clean-up (2026-10-28, rounds 85-88):** fixed the wrong-target match (PutPropertyUnique) and 7 more:
  TQList::InsertTail through the node, iterator comparisons by value, `End()` cached in GetMaterial/GetProperty
  (MATCHING_NOTES, last 5 lines). PPropertyParser 201, TRenderInterface 923 matched; no regressions. Leftover
  experiment chains (VAR_*, TML_POS, TKF_FORM) resolved to their active branch. Tracker statuses caught up
  (297 earlier matches were still 'todo'). Open: TQLIST_FORM (two forms of TQList.h in different files); ICC
  branch-layout differences don't follow the source spelling (don't spend attempts swapping if/else).
  Remaining differences: PPropertyParser 44, TRenderInterface 60 open + 50 compiler-limited, TInput 9 + 4.
  Last build round: round-088.
- **SimJP.exe added to the tracker (2026-10-28, user's decision - keep the numbers honest):** Notes\function_tracker.csv
  now has 20,432 functions = 6,768 in the 18 DLLs + 13,664 in SimJP.exe (rows `SimJP.exe`; its 1,775 data exports
  are not functions and are left out). Still to do: 19,298. trivial.py (re-run, Notes\generated\): 4,677 trivial
  bodies, 815 identical-code clusters (52 FREE WIN) covering another 2,602, about 12,000 need real work.
  The tracker lists exported functions only, in every binary: unexported statics/library code are not counted.
  SimJP.exe source goes in `Src\SimJP\` (build request folder name `SimJP`; not built yet, so the first round may need build fixes). Tools\scoreall.py scores SimJP builds
  (change applied 2026-10-28).
- Readability review (2026-10-27, calibrated standard): 106 files readable, 6 "decompiled, not fully documented"
  (TInputInterface.h m_unk04/m_unk10/m_unk34, TFileLexer.h m_pad04/m_pad09, TKernelInterface.h Slot0,
  TMaterialLibrary/TGFXFileInstanceObject _SlotNN - names recoverable from the D3D DLL exports). Only the 5 old
  copies in Src\*.cpp (root) are deleted. Documentation to-do: Notes\READABILITY_REVIEW.md.
- Anti-cheat run 2026-10-27: 917 TRenderInterface functions verified, all readable (real names), 0 wrong
  relocation targets, 0 rule violations. The other DLLs were not in the last build - re-verify with --rebuild.
- verdict.py now tolerates only real relocations (exact .rel data) and checks every relocation target.

### Earlier state (2026-10-21)
- TRenderInterface: 917/1048 exported functions matched, 65 open differences (mostly regalloc/shrink-wrap: they
  will be auto-filed on their next changed attempt), 45 known compiler-limited, 21 not written yet.
- TApplication 16/16 and TInputInterface 74 matched earlier; PPropertyParser partly written (rounds 13-26).
- Whole project: 5,634 functions still to do. trivial.py: 1,267 trivial (C++ generated), 371 identical-code
  clusters cover another 1,024 (37 FREE WIN clusters, e.g. 99x `CreateObjectInPlace` = copy from
  TCameraObject). About 3,300 need real work.
- Next steps: (1) the 21 unwritten TRenderInterface functions; (2) FREE WIN clusters in clusters.md;
  (3) paste trivial functions DLL by DLL, starting with the DLL you work on next.
- Last build round: round-084.

## Moved from CLAUDE.md on 2026-11-12
- **Mismatch clean-up, round 226 (TKernelInterface):** the 4 wrong-target string operator+ (anti-cheat 2026-10-29 13:26) fixed by
  moving every by-value TCString/TWString function into TCStringCtors.cpp (MATCHING_NOTES "round 226"). scoreall: 886 -> 900 matched,
  0 regressions; anti-cheat 14:22: 2,339 verified, 0 wrong targets. Round 227: TCString::Mid MATCH (901). Last build round: round-227.
- **TGuiInterface.dll (rounds 192-225, written from scratch).** scoreall at round 225: 490 matched, 47 open differences,
  7 compiler-limited, 0 need a human, 613 not written yet (22 matched at round 192). scoreall numbers only: the anti-cheat has NOT
  been re-run, VERIFIED_PROGRESS.md is stale. Same session: TKernelInterface 876 -> 888, PPropertyParser 201 -> 203.
- Sources in `Src\TGuiInterface\` (flags.txt empty), one header per class in `Src\include\`: TGUIFunction family, TGUIAudioContext,
  TGUIMemory, TGUIComponentInfo, TGUIRectangle/Alignment/Colour/Point, TGUIDisplayContext, TGUIStateRule/StyleState/StyleRootComponent,
  TGUILayoutInfo/PropertySpec, TGUIDeserialisable, TGUIElement, the five TGUI*Component classes (+ TGUIComponentConstructors.cpp: the
  default constructors live in their own file on purpose, see MATCHING_NOTES "TU-split rule"), the seven PPropertyBlock-derived
  TGUI*Block classes, TGUIWidget, TGUIWindow, TGUIStyle, TGUIWidgetInfo, TGUILayoutManager, TGUITextureSection/FontGlyph/TextureAnimation.
  Details: MATCHING_NOTES.md "TGuiInterface (rounds 192-208 ...)".
- Last build round: round-225. Open / retry candidates (all 2/2 or compiler-limited unless noted): TGUIWidget::AllowsFocus (source: the
  no-parent path returns 0, 2/2 used), GetInteriorWidth/Height (2/2), TGUIElement ctor, TGUIDeserialisable::ValidatePropertyInfo,
  TGUIIconComponent factories, TGUIHorizontalTripletComponent::GetPreferredSize, TGUIPropertySpec::IsEnumerated; the empty
  InitialiseStatic/DeinitialiseStatic stubs in the new classes are placeholders (the originals build the property sets).
- Not written yet / entangled: TGUIScreen (second vtable, 74 todo), TGUIInterface (72), TGUIFont (needs a hash table), TGUIWidgetAction
  (TDList/TFreeList/TGenericEmitter), TGUIActionMap, TGUIInputContext, TSortedArray<T, Comparator> (needed by every
  GetPropertyInfoOrderedSet = vf12), TGUIStateVarInfo, the `ms_oPropertySetOrdered` statics, all constructors/destructors of the new
  classes, Deserialise/Serialise bodies and the property Val_/Get_/Set_ functions that use other types.
- Next step: TSortedArray + the vf12/ordered-set statics (unlocks ~10 small functions per class), then the constructors of the
  classes written here, TGUIScreen accessors, then PGUICore.dll (823 functions).

- **Mismatch clean-up, rounds 228-242 (all DLLs).** scoreall (full build round-241): TKernelInterface 977 -> 1004 matched
  (24 open, 57 compiler-limited), TGuiInterface 490 -> 504, TRenderInterface 923, PPropertyParser 201, TInputInterface 90,
  TInputDXInterface 97, TApplication 20; no regressions. scoreall numbers only until the anti-cheat is re-run. Main levers:
  missing header inlines found from call-site evidence (MATCHING_NOTES "Header inlines and call-site evidence"), TU splits
  (TKernelDebugFile.cpp, TGUIEffectManagerCreate.cpp, TVectorCalls.cpp), struct sizes (ISO9660Directory/File), TMemory's two
  TNodeList<MemBlockSlot> lists, and source bugs (TGUIWidget::AllowsFocus returns 0). Most of what is left is register
  allocation, scheduling, block layout or x87 constant size (see COMPILER_LIMITED.md); the rest are unwritten bodies (the GUI
  InitialiseStatic/DeinitialiseStatic property-set code, TGUIWindow/TGUILayoutInfo/TGUIWidgetInfo ctors and dtors).
  Anti-cheat 2026-10-29 21:55: 2,433 verified (readable), 285 mismatches, 0 wrong targets; its one hard-rule violation
  (packed statements in TRandom.cpp) is fixed. Last build round: round-246.


## Moved from CLAUDE.md on 2026-11-13
- **2026-11-10 (setup update).** TGFXFileInstanceObject.cpp: the shader accessors used raw offsets
  (`*(int*)((char*)this + 0x30)`), now declared members of TGFXInstanceShaderI (m_iTextureStagesState 0x30,
  m_unk34, m_fAlpha 0x38) - round-258 (TRenderInterface) was queued to confirm that Render still matches; check its
  result first. New rules: raw offset arithmetic, steering pragmas, `original macro:` evidence for boilerplate
  macros (the CreateObject / CreateObjectInPlace family is a candidate), notes through Notes\NOTES_INDEX.md,
  wall budget (section "Mismatch sessions"). Last build round: round-258.

## Archived 2026-11-13
- **2026-11-13 (TKernelInterface, TGuiInterface, PGUICore; rounds 361-400).** scoreall: TKernelInterface 1146 -> 1183 matched (52 open, 72 compiler-limited), TGuiInterface 629 -> 663 (TGUIInterface, TGUIFont, TGUIFormattedText, TGUIWidgetAction accessors), PGUICore 0 -> 59 (new Src\PGUICore: PGUIDiscLayout/OverlayLayout/StackLayout/GridLayout, PGUIItemData/MenuTreeItem/MenuTreeItemStyle, PGUIRowData accessors; PGUIAPI.h export macro, TGUILayoutManager::Alignment enum added). Kernel: file Read tails, TTask::Activate, TScheduler::Update, TKernelInterface::Update, the TFileLexerUTF8/16 helpers, TEmitter<Owner,Event>. TTimer::OnUpdate is filed compiler-limited (2/2); TScheduler::SetDebugSlowTime stays a DIFF on purpose (only a named temporary matches). scoreall numbers only; the anti-cheat has NOT been re-run. TKernelEmitter.h lives in Src\TKernelInterface, so TGuiInterface cannot include it yet (TGUIWidgetAction::Throw waits for that). Next step: PGUICore widget classes (PGUIListItem, PGUISliderBar, PGUIMenuTree margins), TDList for TGUIWidget lists. Last build round: round-400.

## Moved from CLAUDE.md on 2026-11-14
- **2026-11-12 (TGuiInterface, rounds 311-341).** scoreall: TGuiInterface 596 -> 629 matched (40 open, 22 compiler-limited, 466 not written);
  other DLLs unchanged. No placeholders renamed (no documentation round). Main levers: the covariant Clone return types (the mangled
  name returns the own class, so the five components, TextureSection, TextureAnimation and FontGlyph now count), TGUIDeserialisable
  Set/Get/ValidateProperty, TGUIWidget lookups (FindChildManager, FindIndexedChild, SetPositionCenter, HitTest, GetScreen, RequestFocus,
  NotifyFocusLost), TGUITextureAnimation ctors in their own TU (TGUITextureAnimationCtors.cpp: defining them next to CreateObject made
  ICC inline them there). New minimal TGUIScreen.h (m_sClass, ReleaseFocus, ChangeWidgetFocus) - its implicit ctor/dtor now show as open
  diffs. Parked (2/2): TGUIWidget::CanMove, FindNamedChild, RemoveFocus, TGUITextureAnimation::RemoveFrame. Filed: Val_width/height_property,
  Val_default_focus_property, TGUITextureSection::Assign, TGUIElement ctor. Anti-cheat NOT re-run: scoreall numbers only. Last build round: round-341.
  Next step: TGUIScreen (ReleaseFocus/ChangeWidgetFocus bodies, ctor/dtor), TGUIWidget slots 34-41 (RemoveWidget family), TDList-based
  StateSlave/Action lists, TSortedArray + the ordered-set statics, then PGUICore.dll.

## Entries moved from CLAUDE.md on 2026-12-13
- **2026-12-12 (largest-first session, rounds up to 668; ended early at the usage limit).** scoreall (NOT anti-cheat verified): SimJP.exe: 2453 matched (219 new) | 317 open differences (281 unchanged since last run, hidden) | 1 compiler-limited (hidden) | 0 need a human | 10893 not written yet. Also new D3D shader and unit sources earlier in the session. Unsent: fixes for TGUIColour copy, ATurretComponent/ASecurityCameraComponent/AFossilHuntGround diffs and ~25 small SimJP classes (container only, not in Src). Anti-cheat NOT run. Next: check round-668 compile errors, commit notes, continue SimJP getters/setters in classes without headers (next.py).
