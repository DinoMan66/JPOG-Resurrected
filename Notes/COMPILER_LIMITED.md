# Functions skipped as compiler-limited (build 010525Z vs the original 020125Z)

These functions are written. They match the original's logic, but our ICC 5.0.1 build 010525Z
generates different code for reasons no source change has fixed. Re-test them when another
compiler is available (ICC 6.0 comparison builds, or build 020125Z if it turns up).

The patterns (see MATCHING_NOTES.md #23) are:
- **inline** — the original keeps small inline functions as calls; ours inlines them (no -Ob/-Qip option changes this)
- **shrink-wrap** — the original saves callee-saved registers in the prologue; ours saves them inside the branch that needs them
- **sched** — instruction order or register choice differs, with the same operations
- **dead-store** — the original keeps dead temporaries or stores
- **fp-const** — float constants are used as DWORD vs QWORD operands, 2*x is fmul vs fadd, or float-to-int conversion differs

## TRenderInterface.dll

| Function | Pattern | Notes |
|---|---|---|
| TAnimation::GetSequencePtr | sched | |
| ~TKeyframeLibraryInstance | sched | |
| TResource::IsValid | inline | IsCreated is kept as a call |
| TResource / TNullResource / TShader copy ctor | sched | movzx vs mov in the char[] copy |
| TResource::SetName | sched | |
| TAtmosphere::SetAtmHGg, InitVSConstants, CalculateScatteringConstants | fp-const | |
| TSun::ComputeAttenuation | fp-const | constants and slot order |
| TSun::SetTheta / Set | sched | static-guard block layout |
| TSun::SetBiasColour | fp-const | |
| TRenderAdapter::~TRenderAdapter | shrink-wrap | |
| TRenderContext::CullSphereToFrustum | sched | 1 byte |
| TRenderContext::GetWorldPlanes / GetWorldGuardPlanes | sched | induction-variable choice |
| TRenderContext ctor | sched / dead-store | |
| TRenderInterface ctor | sched / dead-store | vtable store position; the original keeps a dead TVector2 temp (the memset now matches) |
| TRenderInterface dtor | shrink-wrap | |
| TRenderInterface::CreateResource / CreateResourceInPlace | sched | the parent parameter is reloaded from the stack |
| TRenderInterface::FlushShadersRecurse | shrink-wrap | |
| TRenderInterface::MakeRGBA(float x4) | fp-const | the original truncates double to uint inline (shld/shr); ours uses fistp + fldcw |
| TRenderInterface::FindDevice, DumpStats | (re-testing) | GetModeList turned out to be TRenderAdapter.cpp's only function (non-inline): fixed in round 67 |
| TNodeTree<TResource>::Recurse (0xc840) | inline | the original calls the out-of-line TResource::Next/Child (0x7e30/0x7e40) |
| TRenderInterface::DestroyDyingResources, DestroyResourceTypeRecurse | padding | 3 bytes: a different encoding of the nop padding inside the loop |
| TMaterialLibrary::Create, ReadHeader, LoadMaterial, LoadTerrainMaterial | sched | the original duplicates the small `return false` epilogues; ours merges them |
| TMaterialLibrary::LoadMaterials, LoadTexture, LoadSkin/System/SpriteMaterial | sched | register allocation: the original keeps the flags local in a stack slot |
| TMaterialLibraryManager::LoadMaterialLibrary, TModel::CreateInstance | inline | the original calls the protected constructors out of line; ours inlines them |
| ~TMaterialLibraryManager | sched | null-checked list stepping / loop layout |
| TMaterial / TMesh / TShader copy ctors | sched | movzx vs mov in the inherited TResource name copy |
| TDBase::TKeyFrame::IsInTimeRange, IsInExclusiveTimeRange | sched | the original pops the x87 stack on each early exit and keeps two `return false` epilogues; ours merges them. 5 source forms tried (round 83) |
| TDBase::TKeySequence::DeleteData, TSequence::DeleteData | sched | the original saves registers with pushes and keeps RemoveHead's empty-list `return 0` inline; ours uses stack spills and an out-of-line block |
| TKeyframeLibraryManager::GetLibrary, DebugDump | dead-store | ours stores the End() iterator to two stack slots and rotates the loop; same family as FindTexture |
| TSkeleton::GetSequence(name), GetBone(name) | inline | the original calls GetSequence(int)/GetBone(int) out of line (same file) |

## SimJP.exe build signature (filed 2026-12-17, cloud round 864)

Evidence: the original SimJP.exe has the layout `jcc L; jmp <shared return>; L:` (a conditional jump over a jump to the common epilogue, where
our build duplicates the `ret`) in 961 functions; none of the 18 DLLs has it, and none of the 7,171 SimJP functions matched with our flags has it
(scan of Original\ by function_tracker sizes). The 53 functions in NOT_MATCHING.md "Depends on -Op" that share it matched only with `-Op`, which is
deferred (DEFERRED_DECISIONS.md B). `x * 2.0f` as `fmul` against our `fadd` is the fp-const pattern above and differs even with `-Op`.
Re-test these with the -Op decision.

| Function | Pattern | Notes |
|---|---|---|
| AUnitComponent::UpdateControl | layout | `jne; jmp` to the return; no float code at all, 4 source forms tried |
| AActiveUnit::EatUnit | layout | same, 5 forms tried |
| AVisitorInterface::GetVisitorDriveThresholded | layout | same, 6 forms tried |
| AWorldCamera::InputRotateUp | layout / fp-const | same, plus `fmul` by 2.0 |
| AWeatherManager::RenderLightning | layout | same |
| AUnitHelicopter::SetDefaultFuelTankSize, SetFuelTankSize | layout | same |
| ASteer::SetSpeedModifier | layout | same |
| AAxon::SetWeight | layout | same |
| ATurretComponent::CanFireGun | layout | same |
| AFreeCamera::InputRotateRight, InputRotateUp | fp-const | `fmul` by the 2.0 constant at 0xd0fbc0; ours `fadd st(0)` |
| AParkManager::GetToggleParkEmergencyState | layout | the empty `case 0` is kept as `test eax,eax; je` to the very next `ret` (the same jump with a zero-length gap); 3 shapes tried in round 864, 14-25 bytes |
| AVisitorInterface::CanCheckForSteerInteraction | layout | `ja; jmp` to the shared `ret`, nothing else differs (round 864 dump) |
| ASafariSteer::HasFuelLeft | layout | same, `ja; jmp` |
| ADriveSystem::Subsume | layout | same, `ja; jmp` |
| ATarget::OnUpdate | layout | same, `jne; jmp` |
| AWeatherManager::GetWindStrengthAsMag, GetWeatherInterp | layout | same, `jb; jmp` / `jbe; jmp` around the divide |
| ATacMapCamera::InputRotateDown, InputRotateLeft | layout | same, `jne; jmp` |
| AFollowCamera::InputPushLeft, InputRotateRight | layout | same, `jne; jmp`; the store is also `faddp; fst` where ours is `fadd; fstp` |
| AUnitDinosaur::DecreaseRampageTime | -Op | `a - b` as `fld b; fchs; fadd a` and the result stored to a stack slot and loaded back (`sub esp,0x14`); `fchs; fadd` is in 281 unwritten SimJP functions and in no matched one (scan of Original\ by tracker sizes) |
| ASteer::GetSpeedFromModifier | -Op | the product goes through a stack slot (`fstp [esp+8]; fld [esp+8]`, `sub esp,0x14`); DEFERRED_DECISIONS.md B |
| APhotoAlbum::AdjustPenalty | -Op | `m -= d` as `fld d; fchs; fadd m`, the fchs form above, and `m += d` loads m first; 4 forms tried |
| AActiveUnit::IsAwayFromFlock, IsUnitInsideTerritory, SeekRandomPointInsideTerritory, SetSpeedModifier, SetSpeedModifierWalk, SetVisibility | -Op | the int parameter's `fild` result goes through a stack slot (`fstp [esp+8]; fld [esp+8]`), 8 bytes more frame; nothing else differs (round 865 dump) |
| AActiveUnit::SetVariable | -Op | same, and the value kept across the call as an 80-bit `fstp xword` spill where ours keeps a qword |
| ARootStateController ctor | sched | `ms_pRootStateController = this` is stored before the vptr; ours stores the vptr first. 4 shapes (body, both members in the initialiser list, the static last, round 864 VarRootState1-3) |

## Copy constructors with the TResource name copy (filed 2026-12-17, cloud round 864)

Evidence: the rows "TResource / TNullResource / TShader copy ctor" and "TMaterial / TMesh / TShader copy ctors" above already file these as
sched, but in a form verdict.py does not read, so they stayed open. The only difference in each is the last byte of the copied
`char m_szName[15]`: the original loads it with `movzx`, ours with `mov bl`/`mov bx`. The copy is the compiler's own member copy (no
source expression decides the load), the original TLineShaderD3D local TResource copy shows the same `movzx`, and every default
constructor of these classes matches. The rows below name them so the scorer files them.

| Function | Pattern | Notes |
|---|---|---|
| TResource ctor (copy, 0x7d90) | sched | `movzx` vs `mov` in the m_szName tail |
| TNullResource ctor (copy, 0x7cf0) | sched | same, inherited TResource copy |
| TShader ctor (copy, 0x6c40) | sched | same |
| TMesh ctor (copy, 0x6a70) | sched | same |
| TMaterial ctor (copy, 0x6b20) | sched | same |
| TBone ctor (copy, 0x8d70) | sched | same, its own name copy |

## Duplicated early-return epilogue (filed 2026-12-17, cloud round 865)

Evidence: the round 864 variant of TGUIInterface::InitialiseStatic with the body under `if (ms_bStaticInitialised != true)` lays the body out
as the original does and differs only at the end: the original gives the early return its own copy of `add esp,4; ret` (bytes
`83 c4 04 c3 83 c4 04 c3`), ours jumps to the shared one. This is the "duplicates the small `return false` epilogues; ours merges them"
pattern already filed for TMaterialLibrary above. The source keeps the readable early return.

| Function | Pattern | Notes |
|---|---|---|
| TGUIInterface::InitialiseStatic | sched | duplicated early-return epilogue; 2 shapes tried in round 864 (8 and 41 bytes) |

## Evidence for the round 871 filings (cloud round 871)

verdict.py filed these four after their second attempt. A second miss alone is not evidence, so this is the wall each one hit.
Steps 1-3 were checked for all four: the same call targets, the same out-of-line calls (inlinecheck.py lists no
inline candidate called by any open function), and the same branches and block layout in the closest shape.

| Function | Pattern | Notes |
|---|---|---|
| ASimJPHeightFieldGeneration::EnableScratchPad | regalloc | Round 870 shape (early return, then the allocation loop) has the original's exact instruction sequence and block layout, including the duplicated epilogue at the loop exit; only registers differ (`this` in esi vs ebx, the loop counter in ebx vs esi). The round 871 if-block shape merged the epilogues (worse), so the source goes back to the early return. |
| TAnimation::ChangeToManaged | regalloc | Round 870 shape (sequence looked up before the flag and speed stores) has the original's instructions apart from register choice (`this` in ebx vs ebp, the sequence in edi vs ebx, speed in eax vs ecx, IsActive's result in cl vs al) and one movsx scheduled one slot later. The round 871 order (lookup after the stores) moved the loads below the store and is worse, so the source goes back to the round 870 order. |
| TMath::RaySegmentVsLine2D | fp | Same operations, the same TVector2::Subtract call and the same three branches; the original multiplies each product right after its load (`fld; fmul; fld; fmul`) while ours loads both factors first and adds two fxch. Three shapes tried: round 870 source, round 871 source (numerator terms swapped, 111 bytes) and VarRayLine2 (numerator in a local, 101 bytes). |
| TMath::SphereIntersectionPlanar | regalloc | NOT a proven wall. The original loads the 0.0 for `penetration` onto the x87 stack before the radius sum is computed and zeroes esi for `offset->y` up front; ours loads it after the compare. The matched TMath::SphereIntersection declares `penetration` first, before the radius sum; that declaration order has not been tried here yet (round 871 put it after the squared distance, 153 bytes; VarSpherePlanar1 134 bytes). |

## Evidence for the round 872 filings (cloud round 872)

verdict.py filed six functions limited after round 872. Two hit a named wall; three are NOT walls (a declaration error was found and
is fixed in round 873); TMath::SphereIntersectionPlanar, filed in round 871, matched in round 872.

| Function | Pattern | Notes |
|---|---|---|
| ASimJPHeightFieldGeneration::CalcPercentageLand | sched | Same instructions, calls, branches and block layout; only `lea edi,[edx+edx]` and `mov ebx,[eax+4]` (independent: neither reads the other's result) come in the other order. Three shapes tried: rounds 870 and 871 source (seaLevel < height compare) and round 872 (back to the round 870 shape). |
| TScene::Update | sched | Same instructions and layout; the original moves the first child into ecx after the `m_fTime += dt` load-add-store, ours before it (independent). Four shapes: round 871 (first child read before the time update) and VarSceneUpdate1-3 (three child-list walk orders): 12, 12, 12 and 13 bytes off. |
| TGUIStyle::InitialiseStatic | declaration | NOT a wall. The member pointer types were formed with TGUIDeserialisable complete, so ICC used the 4-byte form (spec size 0x30, 7 argument words) where the original passes 8-byte member pointers (size 0x40, 9 words); and ms_oPropertySet is built with the out-of-line TArray(4, 0) ctor. Both fixed in round 873. |
| TGUIWidget::InitialiseStatic | declaration | NOT a wall: the same two causes as TGUIStyle::InitialiseStatic. |
| TGUIWindow::InitialiseStatic | declaration | NOT a wall: the same member pointer size (its arrays use the default ctors, as written). |
| TMath::SphereIntersectionPlanar | - | Matched in round 872 (penetration declared first). |

## Evidence for the round 873 filings (cloud round 873)

verdict.py filed HeightBasedSmooth and moved the three TGUI InitialiseStatic bodies to a third attempt. One named wall (the inliner);
HeightBasedSmooth is not a proven wall and stays in play.

| Function | Pattern | Notes |
|---|---|---|
| TGUIStyle::InitialiseStatic | inline | The round 872 declaration causes are fixed: the 8-byte Setter/Getter member pointers now copy word for word as in the original. What is left is the inliner. In the original, the same TArray::Push and TSortedArray::Insert are called out of line at some sites and inlined at others in this one function (the first pair calls 0x19ea0 / 0x19e50; the next four are inlined), and TArray(int, int) is called out of line (0x19fe0) while the matched PPropertyValueArray ctors (PPropertyParser 0x2710, 0x27a0) inline the same ctor. Our build inlines every site. One inline definition gives both results in the original, so the choice is ICC's inline budget for the TU, which source cannot set without `__forceinline` (not allowed). Untested: the TU still has unwritten functions (~TGUIStyle, the TGUIStyleRootComponent operator=), which may change the budget. 2,506 bytes off. |
| TGUIWidget::InitialiseStatic | inline | As TGUIStyle: in the original all nine Push / Insert pairs are out-of-line calls and TArray(4, 0) is out of line; ours inlines them. 4,844 bytes off. |
| TGUIWindow::InitialiseStatic | inline | The same inliner split the other way: in the loop that copies TGUIWidget's specs, the original inlines Push together with its TArray::SetCapacity (the realloc path is placed at the end of the function), where ours inlines Push but calls SetCapacity. The rest follows from that (one more saved register, frame 0xb8 against our 0xa4). TArray::SetCapacity inlining is a known open problem (CLAUDE.md, SETCAP variants). 2,134 bytes off. |
| ASimJPHeightFieldGeneration::HeightBasedSmooth | - | NOT a proven wall. The original works out the window start in x after the y-loop guard (inside the y loop, hoisted) and loads 0.0 before 1.0; ours does both the other way. VarSmooth3-5 test these in round 874. 396 bytes off (453 in round 872). |

## Compiler build wall, register / order-only functions (filed 2026-12-18, cloud round 885)

The user chose to file these 18 after round 885 (the "middle path"). Named wall: **compiler build**. Every object record in the 18
original _inst DLLs (all 270 of them) reads `Intel(R) C++ ... Version 5.0.1 Build 020125Z` with `-Qvc6 -nologo -Gz -MD -W3 -vmg -vmm -Zi -O2`
and our /D and /I list, no -G option (Units has no -Zi). Our VM compiler is the same version, build 010525Z. The original flags are
therefore ours already, and the -O1/-O3/-G5/-G7/-Qunroll0 builds of rounds 883-884 matched nothing. Two behaviour differences between
the builds are on record: the inliner (MATCHING_NOTES #23) and the unsigned wrap test that ours folds away in
IncreaseVertexCacheTStamp (11 spellings, 4 flag settings). The register shift below repeats across unrelated functions with
identical instructions, which is the register allocator, not the source.

In every row the instruction count and the operations are the same (the diff kind is from the round 885 build with registers and
jump targets normalised); "forms" counts the throw-away variant files in the history that define the function (rounds 862-885),
"flag builds" the variant flag files. Edits made straight in the source are not counted, so the real numbers are higher.

| Function | Pattern | Notes |
|---|---|---|
| PGUIPanel::Pack | sched | Same 22 instructions; order/layout only. 5 forms, 2 flag builds. |
| ATarget ctor | sched | Same operations; 4 instructions placed differently (29 in the original, 33 in ours counting the moved stores). 9 forms, 2 flag builds; round 866 noted every form 32 bytes off. |
| AParams::SetNumParams | sched | Same 50 instructions; the bounds test is laid out with the other branch sense (`je` vs `jne`), 1 instruction differs. 8 forms, 2 flag builds. |
| ASimJPSingleTendril::GetNext | sched | Same 38 instructions; order/layout only. 9 forms, 2 flag builds. |
| ASimJPTerrain::GetUIFlags | sched | Same 75 instructions; block order only (`jb` vs `jae`). 9 forms, 1 flag build. |
| TInputDXDeviceKeyboard::EnumObjectCallback | sched | Same 69 instructions; order/layout only. 3 forms. |
| TInputDeviceController::UpdateVirtualButtons | regalloc | Same 274 instructions; only register and stack-slot choice differ. 6 forms, 2 flag builds. |
| TGenericFifo::Create | sched | Same 34 instructions; order/layout only. 2 forms, 2 flag builds. |
| TThreadManager::FindThread | sched | Same 47 instructions; order/layout only. 8 forms, 3 flag builds. |
| TVector2::Normalise | regalloc | Same 35 instructions; ours uses ebx where the original uses edi, nothing else. 7 forms, 2 flag builds. |
| TVector3::Normalise | regalloc | Same 42 instructions; ours uses edi where the original uses esi. 8 forms, 2 flag builds. The matched PreRideComplete uses edi in both builds, so the choice follows the allocator, not the source. |
| TVector4::Normalise | regalloc | As TVector3::Normalise. 4 forms, 2 flag builds. |
| TRenderInterface::CreateSystemResources | sched | Same 216 instructions; 1 differs after normalising. 2 forms. |
| TRenderInterface::DeleteResourceAtomic | dead-store | Ours keeps a redundant null test before the delete (48 instructions against 47); the early-return and branch-swap shapes both keep it. 6 forms, 2 flag builds. |
| TSkeletonInstance::GetBoneTransformCurrent | regalloc | Same 63 instructions; register choice (ebp vs edx for the argument) and order only. 2 forms, 3 flag builds. |
| TTransformObject::GetLocalMatrix | regalloc | Same 122 instructions; ours saves esi where the original saves edi, 1 differs. 5 forms, 4 flag builds. |
| TMaterialLibrary::LoadSkinMaterial | sched | Same 115 instructions; block placement (branch targets 8 bytes apart), 1 differs. 3 forms. |
| TTransformObject::Push | regalloc | 145 against 146 instructions; register choice (edi vs ecx for the parent matrix) and order. 5 forms, 4 flag builds. |

Not filed from the middle-path list: TGUIPropertySpec's long-signature constructor (TGuiInterface 0x12bb0). The scorer reads rows
by class and method name, so a row for it would also file the copy constructor at 0x12cf0, which has a structural difference. Both
stay open with the TPCString copy-loop tests.

## Compiler build wall, second set (filed 2026-12-19, cloud round 890)

The user chose to file these 14 after the round 889 evidence review (after889\EVIDENCE_REVIEW.md, group A). Named wall: **compiler
build**, as in the round 885 section above (originals built with Intel C++ 5.0.1 build 020125Z, ours 010525Z, same flags). In each
row the source forms tried (rounds 862-889) leave the same or a worse difference, and what is left is the compiler's own choice:
register allocation, instruction order, where a callee-saved register is stored, or what the inliner copies in. Byte counts are
from varcmp after round 889. Re-test when the original compiler build is available.

| Function | Pattern | Notes |
|---|---|---|
| TGUIScreen ctor | inline | 314 bytes. The original inlines the array growth (SetCapacity: tmalloc, the Min copy loop, the zero-capacity free) inside m_oFocusGrabWidgets.Add(0); ours calls it. Round 888 built the ctor alone in its own file: the same 314 bytes, so nothing else in the file decides it. Same inliner difference as the widget InitialiseStatic rows above. |
| TArray::SetCapacity | regalloc / shrink-wrap | Both open copies. RepeatInfo (TInputInterface 0x17a0, 58 bytes): the same instructions with esi / ebp in place of edi / esi. Item (TRenderInterface 0x131b0, 281 bytes): the original pushes ebx in the prologue and repeats the epilogue after the zero-capacity path; ours stores ebx in the frame only where it is used. Header form shared with matched copies; no source spelling picks registers or save placement. |
| TLightingNode::Render | sched | 324 bytes. One load (the ambient colour) is scheduled earlier in the original; the 0x8c frame, the matrix copies and the calls are the same. Every source form gives the same bytes; only -O1 moved it. |
| TTerrainObject::Render | sched | 27 bytes. The original interleaves each component's load and store; Set() and member forms tried, the source stays closest. |
| AUnitIcons::CreateIcons | sched | 32 bytes. The original reloads the managed pointer from the stack before Delete; 7+ forms give the same 32 bytes. |
| ABuildingSteer::Deserialise | sched | 8 bytes, instruction order only; every other form is worse (45 bytes). |
| ABuildingSteer::Serialise | sched | 30 bytes, 2 instructions in a different order; best form 29, none closer. |
| TTerrainInterface::IncreaseVertexCacheTStamp | fold | 7 bytes. The original keeps the unsigned wrap test (lea / cmp / ja), ours folds it away; 13+ spellings and 4 flag settings, only -O1 got to 6. |
| TISOFile::LoadBuffer | regalloc / layout | 102 bytes with the closest form (round 889): ebp / esi in place of esi / edi and the successful seek's store placed out of line; the then / else forms tried give 102-143. |
| TTextureFactory::Dump | regalloc | 237 bytes with the closest form (round 889): register choice and the stack slot of the loop's string; named string, hoisted list end and count placement tried. |
| TQuaternion::Lerp | layout | 108 bytes. The dot test written either way round compiles to the same bytes (ICC picks the layout); the 1 - t load order differs. TVector4 target, member copy and 1 - t first are all worse. |
| TScheduler::CreateTask | regalloc | 191 bytes. Which pointer the inlined tree insert keeps in a register and which it spills; Insert / InsertAtRoot / GetRoot forms give the same bytes, only -O1 got closer (182). |
| TInputDevice::ProcessRepeats | regalloc | 181 bytes. The original keeps the slot pointer in ebp and stores ebp in the frame; iterator forms got to 180, the while / for / continue forms are the same as the source. |

The SetCapacity row is on record but the scorer cannot apply it: rows are matched by Class::method, and a template member keeps its
mangled name (triage_lib.pretty), which already_listed only finds after a word character. Both copies still count as open until
the scorer can read such a row (a change to a protected tool, so a proposal).
Their names for the scorer (proposal Tools\proposed\limited_template_rows reads them):
`?SetCapacity@?$TArray@URepeatInfo@TInputDevice@Toshi@@@Toshi@@QAEXH@Z`
`?SetCapacity@?$TArray@VItem@TResourceNameMap@Toshi@@@Toshi@@QAEXH@Z`

## Shelved after the TPString.h test (filed 2026-12-19, cloud round 891)

The user asked (2026-12-19) for one last test on group B of the round 889 review and said these would be shelved depending on its
result. Round 890 changed TPCString::operator= in TPString.h to take the new pointer from its local instead of re-reading
o.m_pPooled. All three got worse and 25 matched functions broke (they came back in round 891 with the line restored), so the
original inline is the one already in TPString.h. What is left is where the compiler places the null-pointer block of that inline
inside each copy loop: the same inline is placed like the original's in the matched functions that use it.

| Function | Pattern | Notes |
|---|---|---|
| TGUIPropertySpec ctor | layout | Copy constructor (0x12cf0, 38 bytes) and the enum-name constructor (0x12bb0, 55 bytes): the null-pointer block of the inline string assignment sits in line in the original and out of line in ours. With the round 890 header change: 149 and 116. |

Shelved too, but still counted as open by the scorer: the TPCString array copy assignment (TGuiInterface 0x7b50, 50 bytes; 106 with the
round 890 change), same cause. It is a template member, so a row cannot name it for the scorer, as with the two SetCapacity copies.
Its name for the scorer: `??4?$TArray@VTPCString@Toshi@@@Toshi@@QAEXABV01@@Z`

## Compiler build wall, group C (filed 2026-12-19, cloud round 893)

The user chose (2026-12-19) to try every untried idea on group C of the round 889 review, then file what stays unsolved. Rounds
887-893 tested each lead read off the original's code (decoded loops, branch layouts, load orders, return shapes); none matched.
Named wall: **compiler build**, as in the sections above (originals 5.0.1 build 020125Z, ours 010525Z, same flags). In every row the
remaining difference is register choice, spill placement, block layout or instruction order inside code whose operations already
agree. Byte counts are varcmp after round 893; "best" is the closest readable form built.

| Function | Pattern | Notes |
|---|---|---|
| ASimJPTerrain::IsGrass | layout | 15 bytes: the water test's return false is its own block after return true in the original; ours shares the building / road one. 16 return shapes tried (chain, result local, !water, if / else, each test its own return, early returns): best 15 (source), next 16. |
| ASimJPHeightFieldGeneration::SetEdgesZero | regalloc / spill | 698 bytes (was 739). The loop was decoded from the original: same divisions, compares and power loop; the original keeps -half sizes as two spilled doubles and this in ecx (frame 0x3c against 0x2c). Per-column fraction, plain-comparison min and the Min / ternary forms tried; only -O1 got closer (492, not usable). |
| ASimJPHeightFieldGeneration::SobelDualEdgeMask | regalloc / address | 222 bytes. The original's expression and indexing were decoded (three row indices, a column index beside x): written that way it builds at 226 / 245; pointer, row-index and running-index forms tried. Only -O1 got closer (195). |
| TInputDXDeviceMouse::ProcessEvents | switch layout | 586 bytes (was 639). Case order 0, 1, 2 as the original compares; the original then falls into the button 2 case where ours falls into button 1, and keeps this spilled. Ternary, if / else, default and preset -1 forms all give 586-610. |
| TMatrix44::Invert | spill | Invert(source), 296 bytes (was 315) with the original's operand order. The original keeps source products as spilled doubles across its stores; locals, all-cofactors-first and member forms are worse (366-370). |
| TDImpMaterial::FileRead | regalloc | 233 bytes. The original keeps the codebook size in two registers through the image-format switch; locals at the top, if / else codebook and codebook-first case order give 233-517. |
| TRenderInterface::FindResource | layout | Name-and-parent overload, 80 bytes (was 86) as a do-while under if (list). The original null-tests the resource before stepping and carries the match in another register; TNode base step, loop-condition, for and found-variable forms give 80-210. |
| TMaterialLibrary::LoadSpriteMaterial | layout | 200 bytes: which return false is placed in line (null material in the original, short read in ours). The work-inside-if, then / else, flag-and-break, counter types and slot forms give 200-232. |
| TTerrainInterface::SafeGetHeightPositionSet | layout / regalloc | 150 bytes (147 with both upper limits worked out first). The original jumps past the upper clamp after setting 0 and keeps this in ecx; else-if, in-range-first, Max / Min and limit-local forms give 147-181. |

## Auto-filed by verdict.py

Filed after 2 real attempts with a difference of a compiler-limited kind (see Tools/triage_lib.py). Re-test when another compiler build is available.

| Module | Function | Address | Kind | First difference (ours / orig) | Filed |
|---|---|---|---|---|---|
| TRenderInterface.dll | TSkeletonInstance::RemoveAnimation | 0x47c0 | regalloc | `push   ebx` / `push   ebp` | 2026-10-28 |
| TRenderInterface.dll | TAnimation::SetTime | 0x5360 | regalloc | `push   esi` / `push   edi` | 2026-10-28 |
| TRenderInterface.dll | TAnimation::UpdateTime | 0x54c0 | regalloc | `push   edi` / `push   esi` | 2026-10-28 |
| TRenderInterface.dll | TDImp::ComposeHierarchy | 0x156f0 | shrink-wrap | `push   esi` / `sub    esp,0xc` | 2026-10-28 |
| TRenderInterface.dll | TDImp::ReorderAllKeySeqs | 0x15730 | shrink-wrap | `push   edi` / `sub    esp,0x6c` | 2026-10-28 |
| TRenderInterface.dll | TDImp::MarkMeshSet | 0x16b70 | regalloc | `mov    esi,ecx` / `mov    edi,ecx` | 2026-10-28 |
| TRenderInterface.dll | TBone::ReorderKeySeqs | 0x17bb0 | shrink-wrap | `push   edi` / `sub    esp,0x24` | 2026-10-28 |

**Resolved 2026-10-28 (rounds 85-88):** TMaterialLibraryManager::GetMaterial and TTextureFactory::FindTexture were
not the compiler: the iterators' comparison operators take the iterator BY VALUE (TNodeList.h / TQList.h), and
GetMaterial / PProperties::GetProperty cache `End()` in a local. Also fixed: TKeySequence::GenerateExportCloseKey,
PProperties::PutProperty x2 and PutPropertyUnique (TQList::InsertTail through the node). The 7 functions filed
above on 2026-10-28 were counted as a second attempt because the header change altered their code.
| TKernelInterface.dll | TMatrix44::Add | 0x1bcf0 | regalloc | `push   edi` / `push   ebx` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::Subtract | 0x1bd40 | regalloc | `push   edi` / `push   ebx` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::IsEqual | 0x1bf80 | regalloc | `push   edi` / `push   ebx` | 2026-10-28 |
| TKernelInterface.dll | TBitArray::Create | 0x8e80 | regalloc | `push   esi` / `push   ebp` | 2026-10-28 |
| TKernelInterface.dll | TCString::MakeLower | 0xa880 | regalloc | `push   ebx` / `push   ebp` | 2026-10-28 |
| TKernelInterface.dll | TCString::MakeUpper | 0xa8a0 | regalloc | `push   ebx` / `push   ebp` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::TransformVector | 0x1c460 | regalloc | `mov    edx,dword ptr [esp+0x4]` / `mov    ecx,dword ptr [esp+0x4]` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::TransformVector | 0x1c4d0 | regalloc | `mov    eax,dword ptr [esp+0x4]` / `mov    ecx,dword ptr [esp+0x4]` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::RotateVector | 0x1c570 | regalloc | `mov    edx,dword ptr [esp+0x4]` / `mov    ecx,dword ptr [esp+0x4]` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::RotateVector | 0x1c5d0 | sched | `fxch   st(1)` / `mov    edx,dword ptr [ecx+0xc]` | 2026-10-28 |
| TKernelInterface.dll | TCString::Concat | 0x9c60 | regalloc | `mov    edi,dword ptr [esp+0x24]` / `mov    ebp,dword ptr [esp+0x24]` | 2026-10-28 |
| TKernelInterface.dll | TCString::Concat | 0x9da0 | regalloc | `mov    edi,dword ptr [esp+0x24]` / `mov    ebp,dword ptr [esp+0x24]` | 2026-10-28 |
| TKernelInterface.dll | TCString::FindReverse | 0x9f20 | regalloc | `push   esi` / `push   edi` | 2026-10-28 |
| TKernelInterface.dll | TWString::Concat | 0x287e0 | regalloc | `mov    ebx,dword ptr [esi+0x4]` / `mov    edi,dword ptr [esi+0x4]` | 2026-10-28 |
| TKernelInterface.dll | TWString::Concat | 0x28880 | regalloc | `mov    ebx,dword ptr [esi+0x4]` / `mov    edi,dword ptr [esi+0x4]` | 2026-10-28 |
| TKernelInterface.dll | TWString::FindReverse | 0x28a00 | regalloc | `push   esi` / `push   edi` | 2026-10-28 |
| TKernelInterface.dll | TMath::PointVsPlane3D | 0x1a510 | regalloc | `push   ebp` / `push   ebx` | 2026-10-28 |
| TKernelInterface.dll | TMath::LineVsLine2D | 0x19fe0 | regalloc | `push   ebx` / `push   ebp` | 2026-10-28 |
| TKernelInterface.dll | TMath::ClosestPointOnLine2D | 0x1a330 | regalloc | `mov    edx,dword ptr [esp+0x24]` / `mov    eax,dword ptr [esp+0x24]` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::RotateX | 0x1c210 | regalloc | `fld    dword ptr [esp+0x4]` / `fld    dword ptr [edi+0x10]` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::RotateY | 0x1c2b0 | regalloc | `push   esi` / `push   edi` | 2026-10-28 |
| TKernelInterface.dll | TMatrix44::RotateZ | 0x1c340 | regalloc | `fld    dword ptr [esp+0x4]` / `fld    dword ptr [edi+0x10]` | 2026-10-28 |
| TKernelInterface.dll | THPTimer::Update | 0x12d80 | sched | `mov    edx,dword ptr [ebx+0x14]` / `fild   qword ptr [ebx]` | 2026-10-29 |
| TKernelInterface.dll | TQuaternion::RotateAroundAxis | 0x23840 | regalloc | `push   ebp` / `push   esi` | 2026-10-29 |
| TKernelInterface.dll | TMath::Pow | 0x1acf0 | shrink-wrap | `sub    esp,0x14` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TMath::Log | 0x1ad40 | shrink-wrap | `sub    esp,0xc` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TMath::Exp | 0x1ad90 | shrink-wrap | `sub    esp,0xc` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TMath::ATan | 0x1ade0 | shrink-wrap | `sub    esp,0xc` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TMath::ACos | 0x1ae30 | shrink-wrap | `sub    esp,0xc` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TMath::ASin | 0x1ae80 | shrink-wrap | `sub    esp,0xc` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TNativeFile::GetSize | 0x6800 | regalloc | `push   ebp` / `push   esi` | 2026-10-29 |
| TKernelInterface.dll | TFreeList::ctor | 0x12be0 | regalloc | `push   ebp` / `push   esi` | 2026-10-29 |
| TKernelInterface.dll | TRandom::GetInt | 0x24a00 | regalloc | `push   edi` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TRandom::GetInt | 0x24a40 | regalloc | `push   esi` / `push   ebp` | 2026-10-29 |
| TKernelInterface.dll | TSumOfMinterms::ctor | 0x1f160 | shrink-wrap | `push   ebp` / `sub    esp,0xc` | 2026-10-29 |
| PPropertyParser.dll | PPropertyValueArray::ctor | 0x6f20 | shrink-wrap | `push   esi` / `sub    esp,0xc` | 2026-10-29 |
| TGuiInterface.dll | TGUIComponentInfo::dtor | 0x24ba0 | regalloc | `push   ebp` / `push   edi` | 2026-10-29 |
| TGuiInterface.dll | TGUIComponentInfo::AddElementName | 0x261b0 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-10-29 |
| TGuiInterface.dll | TGUIDisplayContext::PushClip | 0xa100 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-10-29 |
| TKernelInterface.dll | TMatrix44::LookAtTarget | 0x1c3d0 | sched | `mov    dword ptr [ebp+0x0],eax` / `fld    dword ptr [ebp+0x20]` | 2026-10-29 |
| TKernelInterface.dll | TMath::DistancePointToLineSq | 0x1a3a0 | sched | `mov    eax,dword ptr [eax+0x4]` / `mov    dword ptr [esp+0x8],edx` | 2026-10-29 |
| TKernelInterface.dll | TQuaternion::RotateVector | 0x23b20 | regalloc | `push   edi` / `push   esi` | 2026-10-29 |
| TKernelInterface.dll | TVector3::SetVectorProjection | 0x274e0 | regalloc | `push   esi` / `push   edi` | 2026-10-29 |
| TKernelInterface.dll | TGenericPriList::operator= | 0x7540 | regalloc | `mov    edx,dword ptr [esp+0x4]` / `mov    ecx,dword ptr [esp+0x4]` | 2026-10-29 |
| TKernelInterface.dll | TMemFile::Read | 0x1d610 | regalloc | `jmp    0x33` / `jmp    0x37` | 2026-10-29 |
| TKernelInterface.dll | TGenericPool::ResetBlock | 0x219f0 | regalloc | `push   ebp` / `push   esi` | 2026-10-29 |
| TKernelInterface.dll | TAABox::ComparePlane | 0x8210 | sched | `fld    dword ptr ds:0x4` / `fld    qword ptr [esp+0x10]` | 2026-10-29 |
| TKernelInterface.dll | TMemFile::Seek | 0x1d650 | regalloc | `push   edi` / `push   esi` | 2026-10-29 |
| TKernelInterface.dll | TRandom::GetFloatMinMax | 0x24980 | regalloc | `fxch   st(2)` / `fxch   st(1)` | 2026-10-29 |
| TKernelInterface.dll | TMemory::dtor | 0x1ec30 | regalloc | `push   ebx` / `push   edi` | 2026-10-29 |
| TKernelInterface.dll | TVector2::Rotate | 0x26900 | regalloc | `fld    dword ptr [esp]` / `fld    dword ptr [ebp+0x0]` | 2026-10-29 |
| TKernelInterface.dll | TVector3::RotateX | 0x27200 | sched | `fld    dword ptr [esp]` / `fld    dword ptr [ebp+0x4]` | 2026-10-29 |
| TKernelInterface.dll | TVector3::RotateY | 0x27250 | regalloc | `fld    dword ptr [esp]` / `fld    dword ptr [ebp+0x0]` | 2026-10-29 |
| TKernelInterface.dll | TVector4::RotateX | 0x28010 | sched | `fld    dword ptr [esp]` / `fld    dword ptr [ebp+0x4]` | 2026-10-29 |
| TKernelInterface.dll | TVector4::RotateY | 0x28060 | regalloc | `fld    dword ptr [esp]` / `fld    dword ptr [ebp+0x0]` | 2026-10-29 |
| TRenderInterface.dll | TSkeleton::CreateInstance | 0x61f0 | regalloc | `movzx  edi,word ptr [ebp+0x6]` / `movzx  esi,word ptr [ebp+0x6]` | 2026-10-29 |
| TGuiInterface.dll | TGUISawtoothFunction::ComputeNormalised | 0x6fe0 | fp | `fld    qword ptr ds:0x70` / `fld    dword ptr ds:0x100490b8` | 2026-10-29 |
| TGuiInterface.dll | TGUIStyleState::ctor | 0x15bb0 | shrink-wrap | `push   ebx` / `sub    esp,0x10` | 2026-10-29 |
| TGuiInterface.dll | TGUIElement::Assign | 0x27ea0 | regalloc | `push   esi` / `push   edi` | 2026-10-29 |
| TKernelInterface.dll | TVector3::SetUnitVectorProjection | 0x27490 | regalloc | `push   esi` / `push   edi` | 2026-10-29 |
| TGuiInterface.dll | TGUIPropertySpec::operator= | 0x129a0 | regalloc | `mov    edi,ecx` / `mov    esi,ecx` | 2026-10-30 |
| TGuiInterface.dll | TGUIWidgetInfo::dtor | 0x1b0c0 | regalloc | `push   ebx` / `push   esi` | 2026-10-30 |
| TGuiInterface.dll | TGUIWidget::DeinitialiseStatic | 0x1c970 | regalloc | `push   ebx` / `push   ebp` | 2026-10-30 |
| TGuiInterface.dll | TGUIWindow::DeinitialiseStatic | 0x22300 | regalloc | `push   ebx` / `push   edi` | 2026-10-30 |
| PPropertyParser.dll | PPropertyReader::GetValue | 0x4e00 | regalloc | `mov    dword ptr [esi+0x4],edx` / `mov    dword ptr [esi+0x8],eax` | 2026-10-30 |
| TKernelInterface.dll | TGenericFifo::Push | 0x7be0 | regalloc | `push   ebp` / `push   esi` | 2026-11-03 |
| TKernelInterface.dll | TGenericFifo::Pop | 0x7c70 | regalloc | `push   ebp` / `push   esi` | 2026-11-03 |
| PPropertyParser.dll | PPropertyWriter::Put | 0x8890 | regalloc | `push   esi` / `push   edi` | 2026-11-03 |
| TKernelInterface.dll | TRandom::Isaac | 0x24370 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-11-03 |
| TKernelInterface.dll | TMatrix44::MatToQuat | 0x1c780 | sched | `fld    dword ptr [edx+0x14]` / `fld    dword ptr [edx]` | 2026-11-12 |
| TKernelInterface.dll | TMath::TruncToInt | 0x19030 | shrink-wrap | `push   esi` / `fld    dword ptr [esp+0x4]` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::ValidatePropertyInfo | 0x1d420 | regalloc | `push   esi` / `push   edi` | 2026-11-12 |
| TGuiInterface.dll | TGUIStyleRootComponent::FindState | 0x15c40 | regalloc | `push   edi` / `push   esi` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::GetPropertyCount | 0x20e10 | sched | `movzx  eax,byte ptr [eax+0x20]` / `mov    edx,dword ptr [ecx+0x38]` | 2026-11-12 |
| TGuiInterface.dll | TGUIStyle::IsCompatibleWith | 0x177d0 | regalloc | `push   esi` / `push   ebx` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::Get_state_property | 0x20a40 | regalloc | `mov    edx,dword ptr [esp+0x4]` / `mov    ecx,dword ptr [esp+0x4]` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::TransformDeviceToWidget | 0x1e3c0 | shrink-wrap | `sub    esp,0x8` / `push   ebx` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::TransformWidgetToDevice | 0x1e410 | shrink-wrap | `sub    esp,0x8` / `push   ebx` | 2026-11-12 |
| TGuiInterface.dll | TGUIElement::ctor | 0x28660 | shrink-wrap | `push   esi` / `mov    edi,ecx` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::Val_width_property | 0x1da30 | regalloc | `push   esi` / `push   ebx` | 2026-11-12 |
| TGuiInterface.dll | TGUIWidget::Val_height_property | 0x1daa0 | regalloc | `push   esi` / `push   ebx` | 2026-11-12 |
| TGuiInterface.dll | TGUIWindow::Val_default_focus_property | 0x22710 | regalloc | `push   esi` / `push   ebp` | 2026-11-12 |
| TGuiInterface.dll | TGUITextureSection::Assign | 0x1ae30 | regalloc | `push   ebp` / `push   edi` | 2026-11-12 |
| TKernelInterface.dll | Token::ctor | 0xf0a0 | regalloc | `push   ebx` / `push   edi` | 2026-11-13 |
| TKernelInterface.dll | Token::ctor | 0x12190 | regalloc | `push   ebx` / `push   edi` | 2026-11-13 |
| TKernelInterface.dll | TProfiler::Stop | 0x21e50 | sched | `mov    eax,dword ptr [esp]` / `mov    edi,dword ptr [esi+0x58]` | 2026-11-13 |
| TKernelInterface.dll | TLString::dtor | 0x18b60 | regalloc | `push   esi` / `push   edi` | 2026-11-13 |
| TKernelInterface.dll | TCStringPool::Get | 0x20670 | regalloc | `push   ebp` / `push   ebx` | 2026-11-13 |
| TKernelInterface.dll | TCStringPool::GetOptional | 0x20770 | regalloc | `push   ebp` / `push   ebx` | 2026-11-13 |
| TKernelInterface.dll | TCStringPool::IsPresent | 0x20820 | regalloc | `push   ebp` / `push   esi` | 2026-11-13 |
| TKernelInterface.dll | TCStringPool::GetVolatile | 0x208c0 | regalloc | `push   ebp` / `push   ebx` | 2026-11-13 |
| TKernelInterface.dll | TWStringPool::Get | 0x22c00 | regalloc | `push   ebp` / `push   ebx` | 2026-11-13 |
| TKernelInterface.dll | TWStringPool::GetVolatile | 0x22ca0 | regalloc | `push   ebp` / `push   ebx` | 2026-11-13 |
| TKernelInterface.dll | TTimer::OnUpdate | 0x263a0 | shrink-wrap | `sub    esp,0x44` / `push   edi` | 2026-11-13 |
| PGUICore.dll | PGUITableBox::ctor | 0x18d90 | regalloc | `push   edi` / `push   ebp` | 2026-11-13 |
| PGUICore.dll | PGUITableBox::dtor | 0x18e40 | regalloc | `push   ebx` / `push   esi` | 2026-11-13 |
| PGUICore.dll | PGUIDialog::Pack | 0x4a00 | shrink-wrap | `push   esi` / `mov    edi,ecx` | 2026-11-13 |
| PGUICore.dll | PGUILabel::Pack | 0x8260 | shrink-wrap | `push   esi` / `mov    edi,ecx` | 2026-11-13 |
| PGUICore.dll | PGUIListItem::Pack | 0xce40 | shrink-wrap | `push   esi` / `mov    edi,ecx` | 2026-11-13 |
| PGUICore.dll | PGUIPushButton::Pack | 0x134a0 | shrink-wrap | `push   esi` / `mov    edi,ecx` | 2026-11-13 |
| PGUICore.dll | PGUIHorizontalSplit::Val_stretchtop_property | 0x70a0 | regalloc | `push   edi` / `push   ebp` | 2026-11-13 |
| PGUICore.dll | PGUIVerticalSplit::Val_stretchleft_property | 0x1d120 | regalloc | `push   edi` / `push   ebp` | 2026-11-13 |
| PGUICore.dll | PGUIGridLayout::Val_columns_property | 0x21a30 | regalloc | `push   ebp` / `push   edi` | 2026-11-13 |
| PGUICore.dll | PGUILayoutManager::Val_padx_property | 0x230b0 | regalloc | `push   ebp` / `push   edi` | 2026-11-13 |
| PGUICore.dll | PGUILayoutManager::Val_pady_property | 0x230f0 | regalloc | `push   ebp` / `push   edi` | 2026-11-13 |
| PGUICore.dll | PGUIMenuDialog::Pack | 0xe640 | sched | `movsx  edx,word ptr [edi+0x70]` / `xor    ecx,ecx` | 2026-11-13 |
| PGUICore.dll | PGUIDiscMenuDialog::dtor | 0x5b70 | regalloc | `push   ebx` / `push   esi` | 2026-11-13 |
| PGUICore.dll | PGUIMenuBar::dtor | 0xde30 | regalloc | `push   ebx` / `push   esi` | 2026-11-13 |
| PGUICore.dll | PGUIMenuDialog::dtor | 0xf600 | regalloc | `push   ebx` / `push   esi` | 2026-11-13 |
| TKernelInterface.dll | TLString::operator= | 0x18b20 | regalloc | `push   esi` / `push   edi` | 2026-11-13 |
| TKernelInterface.dll | TLocalisedString::Delete | 0x17970 | regalloc | `push   esi` / `push   edi` | 2026-11-13 |
| TKernelInterface.dll | TScheduler::ctor | 0x24b80 | sched | `mov    dword ptr [ebp+0x0],0x0` / `xor    eax,eax` | 2026-11-13 |
| PGUICore.dll | PGUIMenuTree::ctor | 0xff50 | regalloc | `push   ebx` / `push   esi` | 2026-11-13 |
| PGUICore.dll | PGUIListBox::ctor | 0x9be0 | regalloc | `lea    ecx,[ebx+0xc4]` / `lea    ecx,[ebx+0x8c]` | 2026-11-13 |
| TGuiInterface.dll | TGUIFont::dtor | 0xbbf0 | regalloc | `push   ebx` / `push   esi` | 2026-11-13 |
| TGuiInterface.dll | TGUIInterface::FindFont | 0x10bc0 | shrink-wrap | `push   edi` / `mov    edx,dword ptr [esp+0x4]` | 2026-11-13 |
| TGuiInterface.dll | TGUIInterface::FindLayoutClass | 0x10a50 | shrink-wrap | `push   esi` / `mov    ecx,dword ptr [esp+0x4]` | 2026-11-13 |
| TGuiInterface.dll | TGUIInterface::FindComponentClass | 0x10a90 | shrink-wrap | `push   esi` / `mov    ecx,dword ptr [esp+0x4]` | 2026-11-13 |
| TRenderD3DInterface.dll | TRenderContextD3D::Update | 0x6ac0 | regalloc | `push   esi` / `push   ebp` | 2026-11-13 |
| TRenderD3DInterface.dll | TRenderD3DInterface::Supports32BitTextures | 0x8630 | regalloc | `push   ebp` / `push   esi` | 2026-11-14 |
| SimJP.exe | AParam::GetInt32 | 0x6dc00 | shrink-wrap | `push ebx` / `sub esp, 0x1c` | 2026-12-12 |
| SimJP.exe | AUnitDinosaur::IsOrderAllowed_Move | 0xcef30 | regalloc | `mov eax, dword ptr [eax + 0xc]` / `mov eax, dword ptr [eax + 8]` | 2026-12-12 |
| SimJP.exe | BlendOutTransition::CreateObjectInPlace | 0x111540 | sched | `mov dword ptr [ebp], 0` / `xor eax, eax` | 2026-12-12 |
| SimJP.exe | BlendOutTransition::CreateObject | 0x111580 | sched | `mov dword ptr [ebx], 0` / `xor edx, edx` | 2026-12-12 |
| SimJP.exe | AActiveUnit::SetInterpolation | 0xb19c0 | regalloc | `push ebp` / `push esi` | 2026-12-12 |
| SimJP.exe | AActiveUnit::IsAnimStatePlaying | 0xb04d0 | regalloc | `push ebp` / `push esi` | 2026-12-12 |
| SimJP.exe | AActiveUnit::SetAutoLinkAnimOffTarget | 0xb0bf0 | inline | `mov eax, dword ptr [ecx + 0xc8]` / `call 0xffff6f30` | 2026-12-12 |
| SimJP.exe | ADinopediaDialog::PrevPage | 0x136120 | regalloc | `call dword ptr [eax + 0x24]` / `call dword ptr [eax + 0x68]` | 2026-12-13 |
| SimJP.exe | ADinopediaDialog::NextPage | 0x136130 | regalloc | `call dword ptr [eax + 0x24]` / `call dword ptr [eax + 0x68]` | 2026-12-13 |
| SimJP.exe | ADinopediaPopularityDialog::HandleDown | 0x1a2210 | regalloc | `call dword ptr [eax + 0x2c]` / `call dword ptr [eax + 0x60]` | 2026-12-13 |
| SimJP.exe | ADinopediaPopularityDialog::HandleUp | 0x1a2220 | regalloc | `call dword ptr [eax + 0x28]` / `call dword ptr [eax + 0x64]` | 2026-12-13 |
| SimJP.exe | ADinopediaTextDialog::HandleDown | 0x1a5ca0 | regalloc | `call dword ptr [eax + 0x2c]` / `call dword ptr [eax + 0x60]` | 2026-12-13 |
| SimJP.exe | ADinopediaTextDialog::HandleUp | 0x1a5cb0 | regalloc | `call dword ptr [eax + 0x28]` / `call dword ptr [eax + 0x64]` | 2026-12-13 |
| SimJP.exe | AActiveUnit::SetKillCause | 0xafb50 | regalloc | `call dword ptr [eax + 0x21c]` / `call dword ptr [eax + 0x20c]` | 2026-12-13 |
| SimJP.exe | AParkEntranceComponent::HaveArrival | 0xf4eb0 | shrink-wrap | `mov eax, dword ptr [0]` / `push esi` | 2026-12-13 |
| SimJP.exe | AUnitBuilding::GetMasterBuilding | 0xc9110 | shrink-wrap | `mov eax, ecx` / `push esi` | 2026-12-13 |
| SimJP.exe | AMiniGameState::GetVehicle | 0x14c5e0 | shrink-wrap | `mov eax, dword ptr [ecx + 0x68]` / `push esi` | 2026-12-13 |
| SimJP.exe | AGeomRayIntersectResult::Set | 0x24c9c0 | regalloc | `push ebx` / `push ebp` | 2026-12-13 |
| SimJP.exe | ASteerManager::GetPassabilityRaw | 0x98db0 | shrink-wrap | `push eax` / `mov eax, dword ptr [ecx + eax*4 + 0x104]` | 2026-12-13 |
| SimJP.exe | ADinoInfo::GetCommonRatingFromWorth | 0x695b0 | fp | `fmul dword ptr [0xc]` / `fdiv dword ptr [0xce6124]` | 2026-12-13 |
| SimJP.exe | AHurtDrive::Need | 0x213960 | shrink-wrap | `mov    eax,dword ptr [esp+0x4]` / `push   esi` | 2026-12-13 |
| SimJP.exe | ADebugCamera::ConstDefaultPitch | 0x8d620 | fp | `fmul   dword ptr ds:0x3c` / `fdiv   dword ptr ds:0xcf37fc` | 2026-12-13 |
| SimJP.exe | APhotoAlbum::GetPhotoFromIndex | 0x1be1e0 | regalloc | `mov    eax,dword ptr [esp+0x4]` / `mov    edx,dword ptr [esp+0x4]` | 2026-12-13 |
| SimJP.exe | AActualStaffController::Serialise | 0xe7ad0 | regalloc | `mov    eax,dword ptr [edi+0x48]` / `mov    eax,dword ptr [edi+0x14]` | 2026-12-13 |
| SimJP.exe | ARoadPath::dtor | 0x228740 | shrink-wrap | `sub    esp,0xc` / `push   esi` | 2026-12-14 |
| SimJP.exe | AUnitHelicopterCommon::CmdRemoveUserControl | 0xd3400 | shrink-wrap | `xor    eax,eax` / `push   ebp` | 2026-12-14 |
| TKernelInterface.dll | TWString::Print | 0x28b60 | regalloc | `push   ebx` / `push   edi` | 2026-12-15 |
| SimJP.exe | ATurretComponent::CanSetControlTurretState | 0x108fc0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-15 |
| PGUIRenderer.dll | PGUITRViewportHandler::GetRenderer | 0x6770 | regalloc | `push   ebx` / `push   ebp` | 2026-12-15 |
| SimJP.exe | AFrontEndMovieState::CreateObject | 0x86e30 | regalloc | `push   0x50` / `push   0x54` | 2026-12-16 |
| SimJP.exe | AActiveUnit::PlayAnimParamTarget | 0xb0f10 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AActiveUnit::SetDispInjured | 0xb5b90 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| SimJP.exe | AServiceTarget::IsValid | 0xeafa0 | shrink-wrap | `mov    eax,dword ptr [ecx+0x24]` / `push   esi` | 2026-12-16 |
| SimJP.exe | AVisBalloonComponent::CalcNextCrashTime | 0xf7600 | regalloc | `push   ebx` / `push   ebp` | 2026-12-16 |
| SimJP.exe | ADebugCamera::CreateObject | 0x113430 | regalloc | `push   0x390` / `push   0x370` | 2026-12-16 |
| SimJP.exe | ATacMapDialog::CreateObject | 0x179ea0 | regalloc | `push   0x60` / `push   0x68` | 2026-12-16 |
| SimJP.exe | AParkInfo::DoesJPIBuildingExist | 0x1cba80 | shrink-wrap | `mov    eax,dword ptr [ecx+0x58]` / `push   esi` | 2026-12-16 |
| SimJP.exe | ATreeDistribution::CreateObject | 0x1d9300 | regalloc | `push   0x44` / `push   0x50` | 2026-12-16 |
| SimJP.exe | ACreatureSteer::GetRadius | 0x23c710 | regalloc | `mov    eax,dword ptr [ecx+0x9c]` / `mov    edx,dword ptr [ecx+0x9c]` | 2026-12-16 |
| SimJP.exe | AAnimationState::CreateObject | 0x256bd0 | regalloc | `push   0x20` / `push   0x28` | 2026-12-16 |
| SimJP.exe | ADinoBehaviourLOD::CreateObject | 0x25d500 | regalloc | `push   0x8` / `push   0xc` | 2026-12-16 |
| SimJP.exe | AVisitorInterface::ConvertStateThoughtToIndex | 0x28a1e0 | regalloc | `mov    edx,dword ptr [esp+0x4]` / `mov    eax,dword ptr [esp+0x4]` | 2026-12-16 |
| SimJP.exe | AUnitFood::CreateObject | 0xcfbe0 | regalloc | `push   0x194` / `push   0x214` | 2026-12-16 |
| SimJP.exe | AAwardTrophyEffect::CreateObject | 0x20cf30 | regalloc | `push   0x10` / `push   0x14` | 2026-12-16 |
| SimJP.exe | AActiveUnit::HasMusterTarget | 0xbfd90 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| TGuiInterface.dll | TGUIHorizontalTripletComponent::GetPreferredSize | 0x29750 | regalloc | `mov ebp, dword ptr [esp + 0x30]` / `mov ebp, dword ptr [esp + 0x2c]` | 2026-12-16 |
| PGUICore.dll | PGUIListBox::dtor | 0x9cb0 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| PGUICore.dll | PGUIListBox::RemoveAllItemsImpl | 0xc2d0 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| PGUICore.dll | PGUIMenuTree::dtor | 0x10030 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| PGUICore.dll | PGUIMenuTreeItem::dtor | 0x11cf0 | regalloc | `lea    esi,[ebx+0x20]` / `lea    eax,[ebx+0x20]` | 2026-12-16 |
| PGUICore.dll | PGUISliderBar::dtor | 0x17df0 | shrink-wrap | `mov    dword ptr [ecx],0x0` / `push   ebx` | 2026-12-16 |
| PGUICore.dll | PGUITableBox::UpdateWidgetWidths | 0x19ce0 | sched | `test   eax,eax` / `mov    dword ptr [edx+ecx*4],esi` | 2026-12-16 |
| PGUICore.dll | PGUITableBox::RemoveAllItemsImpl | 0x1aea0 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| PGUICore.dll | PGUIGridLayout::Set_columns_property | 0x219e0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| PGUICore.dll | PGUIGridLayout::Set_rows_property | 0x21a70 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| PPropertyParser.dll | PPropertyValueArray::GetTVector2 | 0x6fe0 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| PPropertyParser.dll | PPropertyWriter::PutPropertyName | 0x8220 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AActiveUnit::IsTargetTerritoryAllowed | 0xae480 | regalloc | `push   edi` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AUnitBuilding::GetHealthRatio | 0xc9000 | regalloc | `push   ebx` / `push   edi` | 2026-12-16 |
| SimJP.exe | AShootingUnitComponent::GetFireRoundSound | 0xf2640 | regalloc | `cmp    eax,0x1` / `cmp    eax,0x5` | 2026-12-16 |
| SimJP.exe | AHatcheryComponent::GetCurrentDinoType | 0x105030 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AFollowCamera::ConstMaxPitch | 0x114320 | sched | `mov    al,byte ptr [ecx+0x3ea]` / `fld    dword ptr ds:0xd0f94c` | 2026-12-16 |
| SimJP.exe | AFossilHuntGroundMap::CreateObject | 0x1957b0 | regalloc | `push   0xffffffff` / `push   0xbc` | 2026-12-16 |
| SimJP.exe | AFossilHuntRegionMap::CreateObject | 0x199660 | regalloc | `push   0xffffffff` / `push   0xa0` | 2026-12-16 |
| SimJP.exe | AHelicopterSteer::OverWaypoint | 0x233910 | shrink-wrap | `push   esi` / `sub    esp,0x14` | 2026-12-16 |
| SimJP.exe | AGUIRenderObject::CreateObject | 0x27b220 | regalloc | `push   0xffffffff` / `push   0xcc` | 2026-12-16 |
| SimJPTerrain.dll | ASimJPTerrain::SetUIFlags | 0x18660 | regalloc | `mov    esi,dword ptr [esp+0x18]` / `mov    ebx,dword ptr [esp+0x18]` | 2026-12-16 |
| SimJPTerrain.dll | ASimJPTerrain::PlaceRegion | 0x1b0f0 | regalloc | `mov    ebx,esi` / `mov    ebp,ecx` | 2026-12-16 |
| TKernelInterface.dll | TPWString::GetWString | 0xf400 | shrink-wrap | `push   esi` / `mov    eax,dword ptr [ecx]` | 2026-12-16 |
| TKernelInterface.dll | TPCString::GetCString | 0x12510 | shrink-wrap | `push   esi` / `mov    eax,dword ptr [ecx]` | 2026-12-16 |
| TKernelInterface.dll | TMath::RayVsCircle2D | 0x19400 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| TKernelInterface.dll | TMath::RayVsCircle3D | 0x19500 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| TKernelInterface.dll | TMath::PointInsideCapsule2D | 0x19c70 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| TKernelInterface.dll | TMath::GetCapsuleZone | 0x1ab20 | sched | `mov    edx,dword ptr [ebx+0x4]` / `mov    dword ptr [esp],eax` | 2026-12-16 |
| TRenderD3DInterface.dll | TRenderD3DInterface::DestroyAdapterDatabase | 0x9ad0 | shrink-wrap | `sub    esp,0xc` / `push   ebx` | 2026-12-16 |
| TRenderD3DInterface.dll | TIndexBlockResource::CanFit | 0xb8a0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| TRenderD3DInterface.dll | TIndexBlockResource::ctor | 0xbd90 | regalloc | `mov    eax,dword ptr [esi+0x30]` / `mov    edx,dword ptr [esi+0x30]` | 2026-12-16 |
| TRenderInterface.dll | TKeySequence::GenerateCloseKey | 0x136a0 | shrink-wrap | `sub    esp,0x8` / `push   ebx` | 2026-12-16 |
| TRenderInterface.dll | TSequence::dtor | 0x13be0 | regalloc | `push   ebp` / `push   edi` | 2026-12-16 |
| TTerrainInterface.dll | THeightField::GetSection | 0x1c90 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| TTerrainInterface.dll | TTerrainSection::GetBox | 0x6060 | shrink-wrap | `push   edi` / `sub    esp,0x14` | 2026-12-16 |
| SimJP.exe | ASafariSteer::GetNormalisedFuelLeft | 0x66640 | regalloc | `jmp    0x26` / `jmp    0x2a` | 2026-12-16 |
| SimJP.exe | ATacMapCamera::InputRotateUp | 0x838f0 | regalloc | `jmp    0x23` / `jmp    0x29` | 2026-12-16 |
| SimJP.exe | ATacMapCamera::InputRotateRight | 0x83930 | regalloc | `jmp    0x23` / `jmp    0x29` | 2026-12-16 |
| SimJP.exe | AActiveUnit::CanFlock | 0xa9900 | regalloc | `call   dword ptr [eax+0xa0]` / `call   dword ptr [eax+0xb8]` | 2026-12-16 |
| SimJP.exe | AActiveUnit::SetMass | 0xacfb0 | regalloc | `call   dword ptr [eax+0x214]` / `call   dword ptr [eax+0x220]` | 2026-12-16 |
| SimJP.exe | AActiveUnit::SetLookSpeed | 0xb1eb0 | regalloc | `mov    edx,dword ptr [eax+0x8]` / `mov    ecx,dword ptr [ecx+0x30]` | 2026-12-16 |
| SimJP.exe | AActiveUnit::IAmLarge | 0xb9010 | regalloc | `call   dword ptr [eax+0xa0]` / `call   dword ptr [eax+0xb8]` | 2026-12-16 |
| SimJP.exe | AActiveUnit::IAmSmall | 0xb9070 | regalloc | `call   dword ptr [eax+0xa0]` / `call   dword ptr [eax+0xb8]` | 2026-12-16 |
| SimJP.exe | AUnitDinosaur::GetSpeciesRating | 0xceda0 | regalloc | `movzx  eax,byte ptr [eax+edx*1+0x38]` / `movzx  eax,byte ptr [edx+eax*1+0x38]` | 2026-12-16 |
| SimJP.exe | ASecurityCameraComponent::HasMinMailTimeElapsed_Breakout | 0xf1ba0 | shrink-wrap | `fld    dword ptr [ecx+0x6c]` / `push   edi` | 2026-12-16 |
| SimJP.exe | ASecurityCameraComponent::HasMinMailTimeElapsed | 0xf1bd0 | shrink-wrap | `fld    dword ptr [ecx+0x68]` / `push   edi` | 2026-12-16 |
| SimJP.exe | AParkTime::Deserialise | 0x1d5960 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AMission::SetObjectiveStatus | 0x295870 | sched | `mov    edx,dword ptr [eax+0x8]` / `mov    ecx,dword ptr ds:0x852e44` | 2026-12-16 |
| SimJP.exe | AMission::GetObjectiveStatus | 0x2958e0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AMission::StartTimer | 0x2967d0 | regalloc | `push   ebp` / `push   edi` | 2026-12-16 |
| SimJP.exe | AMission::StartMissionTimer | 0x296910 | regalloc | `push   esi` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AMission::HasMissionTimerElapsed | 0x296960 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| SimJP.exe | AMission::SendWeather | 0x296b80 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| SimJP.exe | AMission::GetVisitorSatisfaction | 0x299180 | regalloc | `push   ebp` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AMission::GetParkMode | 0x299ce0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AMission::SetCPHIL | 0x299e70 | sched | `mov    edx,dword ptr [eax+0x8]` / `mov    ecx,dword ptr ds:0x850050` | 2026-12-16 |
| SimJP.exe | AMission::SetMaximumPhotos | 0x29dd40 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| SimJPTerrain.dll | APerlinNoise::GetCurSectionTextureValue | 0x28e0 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| TKernelInterface.dll | TISOFile::ReadUnbuffered | 0x13fe0 | regalloc | `mov    edi,ecx` / `mov    esi,ecx` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdLand | 0xd37a0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdFlyAway | 0xd37d0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdFlyToStrafe | 0xd37f0 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdFlyTo | 0xd3820 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdFlyTo | 0xd3840 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdFlyTo | 0xd3860 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::CmdFlyTo | 0xd3880 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AHatcheryComponent::ModifyCurrentDinoClass | 0x1050e0 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| TRenderD3DInterface.dll | TIndexBlockResource::Unlock | 0xba20 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AUnitHelicopter::GetFlyingCoordinate | 0xc0e40 | inline | `mov    ecx,dword ptr [ecx+0x10]` / `call   0xffffffe0` | 2026-12-16 |
| SimJP.exe | ABuildingExit::IsNormalRoadPoint | 0xe2860 | shrink-wrap | `push   esi` / `mov    eax,dword ptr [ecx+0x24]` | 2026-12-16 |
| SimJP.exe | AAirSteer::GetMaxSpeed | 0x68540 | fp | `fstp   qword ptr [esp+0x8]` / `fstp   tbyte ptr [esp+0x8]` | 2026-12-16 |
| SimJP.exe | AAutoLoadingData::GetVariableAsFloat | 0x6da20 | shrink-wrap | `push   esi` / `sub    esp,0x14` | 2026-12-16 |
| SimJP.exe | APrimCapsule::GetLengthDiv2 | 0x9c460 | fp | `fmul   dword ptr ds:0x4` / `fdiv   dword ptr ds:0xcf4d1c` | 2026-12-16 |
| SimJP.exe | AActiveUnit::SetSpeedDirect | 0xab930 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AActiveUnit::StopLoopingSound | 0xada40 | regalloc | `push   edi` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AStaffController::GetWagesPerMonth | 0xd3ad0 | shrink-wrap | `push   ebx` / `sub    esp,0x1c` | 2026-12-16 |
| SimJP.exe | AStaffController::GetMonthlyCost | 0xebbf0 | shrink-wrap | `push   edi` / `sub    esp,0x1c` | 2026-12-16 |
| SimJP.exe | ACommonBuildingComponent::AddSatChange | 0xef140 | fp | `fld    dword ptr [ecx+0x34]` / `fld    dword ptr ds:0xd07464` | 2026-12-16 |
| SimJP.exe | ACamera::SetFieldOfViewDegrees | 0x10c6f0 | fp | `fmul   dword ptr ds:0x4` / `fdiv   dword ptr ds:0xd0e794` | 2026-12-16 |
| SimJP.exe | AMiniGameState::TimePenalty | 0x14c3e0 | regalloc | `fld    dword ptr [ecx+0x80]` / `fld    dword ptr [esp+0x4]` | 2026-12-16 |
| SimJP.exe | ACorporateInfo::GetCurrentCEO | 0x1c5b20 | sched | `fld    dword ptr [ecx+0x8]` / `mov    edx,0x1` | 2026-12-16 |
| SimJP.exe | AParkTime::Serialise | 0x1d5820 | fp | `fld    dword ptr ds:0x0` / `fld    dword ptr [edi+0x8]` | 2026-12-16 |
| SimJP.exe | AInteriorPath::GetTimeToEnd | 0x224240 | regalloc | `fld    dword ptr [eax+0x1c]` / `fld    dword ptr [edx+0x4]` | 2026-12-16 |
| SimJP.exe | ADynamics::SetFriction | 0x245570 | fp | `fld    dword ptr ds:0x4` / `fld    dword ptr [eax]` | 2026-12-16 |
| SimJP.exe | AMission::SetHintFlag | 0x295fe0 | shrink-wrap | `push   esi` / `sub    esp,0x20` | 2026-12-16 |
| SimJP.exe | AMission::HasTimerElapsed | 0x296850 | regalloc | `push   edi` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AMission::TriggerConditionMet | 0x29b8b0 | shrink-wrap | `push   ebp` / `sub    esp,0x20` | 2026-12-16 |
| SimJP.exe | AMission::SetCurrentMiniGameParamList | 0x29b9b0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AMission::SetDefaultMiniGameParamList | 0x29ba10 | regalloc | `push   edi` / `push   ebx` | 2026-12-16 |
| SimJP.exe | AMission::SetAreaTriggerColour | 0x29c1b0 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| PGUICore.dll | PGUIMenuTree::PropagateState | 0x112f0 | regalloc | `mov    edi,dword ptr [esp+0x10]` / `mov    eax,dword ptr [esp+0x10]` | 2026-12-16 |
| PPropertyParser.dll | PProperties::GetRequiredProperty | 0x1520 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| PPropertyParser.dll | PProperties::GetRequiredProperty | 0x1580 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| PPropertyParser.dll | PPropertyReader::AddDefinitionBlock | 0x3570 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| PPropertyParser.dll | PPropertyReader::Load | 0x38c0 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| PPropertyParser.dll | PPropertyWriter::AddDefinitionBlock | 0x9330 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AActiveUnit::SetStandStillTarget | 0xaa960 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AActiveUnit::IsHumanWaitingToDie | 0xaf820 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| SimJP.exe | AActiveUnit::IsHumanAttached | 0xaf890 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| SimJP.exe | AActiveUnit::IsTargetSameSpecies | 0xafae0 | regalloc | `mov    eax,dword ptr [ecx+0xc8]` / `mov    edx,dword ptr [ecx+0xc8]` | 2026-12-16 |
| SimJP.exe | AUnit::Deserialise | 0xc1fb0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AUnitDinosaur::InitialiseStatic | 0xc9c00 | shrink-wrap | `mov    ecx,0x0` / `push   esi` | 2026-12-16 |
| SimJP.exe | AAnimatableObject::UpdateAllBones | 0x2549f0 | regalloc | `push   ebx` / `push   edi` | 2026-12-16 |
| SimJP.exe | AVisitorInterface::CanBeRescued | 0x2855d0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJP.exe | AMissionController::OnCreate | 0x2a30b0 | sched | `lea    ecx,[ebx+0x9c]` / `mov    eax,ds:0x84b060` | 2026-12-16 |
| TKernelInterface.dll | TISOFile::Open | 0x13f10 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| TKernelInterface.dll | TGenericNodeList::IsEmpty | 0x1fa50 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| TKernelInterface.dll | TObject::IsExactly | 0x201e0 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| TKernelInterface.dll | TCStringPool::ctor | 0x20e40 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| TKernelInterface.dll | TCStringPool::ctor | 0x20ea0 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| TKernelInterface.dll | TSphere::ComparePlane | 0x25620 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| TRenderInterface.dll | ResourceName::Compare | 0x8b90 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| TRenderInterface.dll | ResourceName::Compare | 0x8bd0 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| Units.dll | AUnitBalloon::StaticGetOrders | 0xd930 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | AShootingUnitComponent::SetShootRange | 0xf3990 | regalloc | `mov    dword ptr [ecx+0x40],edx` / `mov    dword ptr [ecx+0x3c],edx` | 2026-12-16 |
| SimJP.exe | ACreatureSteer::Imp_SetFacing | 0x23df60 | regalloc | `mov    dword ptr [ecx+0x78],eax` / `mov    dword ptr [ecx+0x70],eax` | 2026-12-16 |
| SimJP.exe | ACreatureSteer::Imp_GetCollisionRadius | 0x23dfa0 | shrink-wrap | `mov    eax,dword ptr [ecx+0x24]` / `push   esi` | 2026-12-16 |
| TGuiInterface.dll | TGUIInputContext::ctor | 0xf1c0 | regalloc | `mov    dword ptr [edi+0x18],0x4` / `mov    dword ptr [edi+0x18],0xa` | 2026-12-16 |
| TGuiInterface.dll | TGUIInputContext::dtor | 0xf660 | regalloc | `push   ebx` / `push   esi` | 2026-12-16 |
| TKernelInterface.dll | TMatrix44::Multiply | 0x1bd90 | regalloc | `fstp   dword ptr [eax+ebx*1-0x4]` / `fstp   dword ptr [ebx+eax*1-0x4]` | 2026-12-16 |
| TKernelInterface.dll | TMatrix44::Multiply | 0x1be50 | regalloc | `fstp   dword ptr [eax+ecx*1-0x4]` / `fstp   dword ptr [ecx+eax*1-0x4]` | 2026-12-16 |
| TKernelInterface.dll | TRandom::RandRaw | 0x24920 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| TRenderInterface.dll | TKeySequence::GenerateKey | 0x13560 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| TRenderInterface.dll | TRenderInterface::SetAsLastChild | 0xba00 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-16 |
| PGUICore.dll | PGUIButton::DeinitialiseStatic | 0x3440 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIDialog::DeinitialiseStatic | 0x4940 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIDiscMenuDialog::DeinitialiseStatic | 0x53d0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIHorizontalSplit::DeinitialiseStatic | 0x6c30 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUILabel::DeinitialiseStatic | 0x81a0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIListBox::DeinitialiseStatic | 0x9b20 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIListItem::DeinitialiseStatic | 0xcd80 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIMenuBar::DeinitialiseStatic | 0xd610 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIMenuDialog::DeinitialiseStatic | 0xe4e0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIMenuTree::DeinitialiseStatic | 0xfea0 | sched | `mov    eax,0xffffffff` / `mov    dword ptr [esp+0x4],edx` | 2026-12-16 |
| PGUICore.dll | PGUIOwnerDraw::DeinitialiseStatic | 0x122c0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIPanel::DeinitialiseStatic | 0x12aa0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIPushButton::DeinitialiseStatic | 0x133e0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUISliderBar::DeinitialiseStatic | 0x151a0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUITableBox::DeinitialiseStatic | 0x18cd0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIToggleButton::DeinitialiseStatic | 0x1bd90 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIVerticalSplit::DeinitialiseStatic | 0x1cd10 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIDiscLayout::DeinitialiseStatic | 0x1f1d0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIGridLayout::DeinitialiseStatic | 0x20c90 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUILayoutManager::DeinitialiseStatic | 0x22fb0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIOverlayLayout::DeinitialiseStatic | 0x246a0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| PGUICore.dll | PGUIStackLayout::DeinitialiseStatic | 0x25c20 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-16 |
| SimJP.exe | ATarget::GetTargettedUnit | 0x120170 | regalloc | `push   esi` / `push   ebx` | 2026-12-16 |
| TGuiInterface.dll | TGUILayoutManager::DeinitialiseStatic | 0x12580 | sched | `mov    eax,0xffffffff` / `mov    dword ptr [esp+0x4],edx` | 2026-12-16 |
| TGuiInterface.dll | TGUIStyle::DeinitialiseStatic | 0x16e80 | sched | `mov    eax,0xffffffff` / `mov    dword ptr [esp+0x4],edx` | 2026-12-16 |
| TInputInterface.dll | TInputDevice::StartRepeat | 0x1100 | sched | `mov    eax,0xffffffff` / `mov    dword ptr [esp+0x4],ecx` | 2026-12-16 |
| TInputInterface.dll | TInputDevice::StopRepeat | 0x11f0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-16 |
| TInputInterface.dll | TInputDevice::Latch | 0x12a0 | shrink-wrap | `sub    esp,0x10` / `push   ebx` | 2026-12-16 |
| TInputInterface.dll | TInputDevice::Unlatch | 0x1450 | regalloc | `mov    eax,dword ptr [ecx+0x28]` / `mov    edx,dword ptr [ecx+0x28]` | 2026-12-16 |
| TRenderInterface.dll | TSkeletonInstance::IsAnimating | 0x48a0 | regalloc | `push   esi` / `push   ebp` | 2026-12-16 |
| TRenderInterface.dll | TSkeletonInstance::UpdateTime | 0x49c0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-16 |
| TTerrainInterface.dll | TTerrainSection::GetDecalWithMaterial | 0x7390 | shrink-wrap | `sub    esp,0xc` / `push   ebx` | 2026-12-16 |
| PPropertyParser.dll | PProperties::dtor | 0x1100 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| SimJP.exe | AUnitHelicopterCommon::InitialiseStatic | 0xd1920 | regalloc | `push   edi` / `push   ebp` | 2026-12-16 |
| SimJP.exe | ADinoLureComponent::ModifyEmitState | 0x101180 | regalloc | `push   ebx` / `push   ebp` | 2026-12-16 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::IsBuildableArea | 0xbcc0 | regalloc | `push   edi` / `push   esi` | 2026-12-16 |
| SimJPTerrain.dll | ASimJPTerrain::ctor | 0x17060 | regalloc | `mov    dword ptr [edi+0x688],0x394d9a67` / `mov    dword ptr [edi+0x688],0x394d9a68` | 2026-12-16 |
| TRenderD3DInterface.dll | TVertexBlockResource::CreateHAL | 0xa7a0 | regalloc | `movzx  esi,word ptr [ebx+0x38]` / `movzx  edx,word ptr [ebx+0x38]` | 2026-12-16 |
| TRenderInterface.dll | TKeyframeLibrary::Create | 0x55e0 | regalloc | `mov    edi,dword ptr [esp+0x20]` / `mov    esi,dword ptr [esp+0x20]` | 2026-12-16 |
| TRenderInterface.dll | TRenderInterface::dtor | 0xae30 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| TRenderInterface.dll | TKeySequence::dtor | 0x13d30 | regalloc | `lea    eax,[ebx+0x24]` / `lea    edx,[ebx+0x24]` | 2026-12-16 |
| TRenderInterface.dll | TDImp::dtor | 0x142f0 | shrink-wrap | `sub    esp,0xc` / `push   esi` | 2026-12-16 |
| TRenderInterface.dll | TSkinMesh::DeleteResources | 0x17690 | regalloc | `mov    ecx,dword ptr [ebx+0x14]` / `mov    edx,dword ptr [ebx+0x14]` | 2026-12-16 |
| TRenderInterface.dll | TSkeleton::DeleteResources | 0x17ec0 | sched | `mov    dword ptr [eax],0x0` / `mov    eax,dword ptr [esi+0x8]` | 2026-12-16 |
| TRenderInterface.dll | TSkeleton::dtor | 0x17f20 | regalloc | `lea    eax,[ebx+0x4]` / `lea    edx,[ebx+0x4]` | 2026-12-16 |
| TRenderInterface.dll | TSkinMesh::dtor | 0x180d0 | regalloc | `push   esi` / `push   edi` | 2026-12-16 |
| TTerrainInterface.dll | TTerrainDecalSection::dtor | 0x2950 | regalloc | `push   esi` / `push   ebx` | 2026-12-16 |
| TTerrainInterface.dll | TTerrainSection::dtor | 0x6f00 | shrink-wrap | `push   esi` / `sub    esp,0xc` | 2026-12-16 |
| TTerrainInterface.dll | TTerrainInterface::DiscardSectionList | 0x9440 | regalloc | `push   edi` / `push   ebx` | 2026-12-16 |
| TKernelInterface.dll | TPile::RawAlloc | 0x21790 | regalloc | `mov    ebx,dword ptr [esp+0x1c]` / `mov    ebp,dword ptr [esp+0x1c]` | 2026-12-16 |
| TKernelInterface.dll | TGenericPool::AllocBlock | 0x21990 | regalloc | `push   ebx` / `push   ebp` | 2026-12-16 |
| PPropertyParser.dll | PPropertyReader::LoadPropertyName | 0x44f0 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| TKernelInterface.dll | TMath::ClosestPointOnLineOverTime2D | 0x1a440 | sched | `mov    edx,dword ptr [esi+0x4]` / `mov    dword ptr [esp],eax` | 2026-12-16 |
| TKernelInterface.dll | TMatrix44::TransformPlane | 0x1c640 | regalloc | `mov    edx,dword ptr [ebx]` / `mov    ecx,dword ptr [ebx]` | 2026-12-16 |
| TRenderInterface.dll | TResourceNameMap::AddItem | 0x13120 | regalloc | `push   ebp` / `push   esi` | 2026-12-16 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::AveragePoint | 0xdd00 | regalloc | `mov    ebp,dword ptr [esp+0x2c]` / `mov    esi,dword ptr [esp+0x2c]` | 2026-12-16 |
| TKernelInterface.dll | TMatrix44::Determinant4 | 0x1af80 | regalloc | `fld    st(0)` / `fld    st(1)` | 2026-12-16 |
| TKernelInterface.dll | TMatrix44::SetFromQuaternion | 0x1c8d0 | fp | `fld    dword ptr ds:0x0` / `fld    dword ptr [edx]` | 2026-12-16 |
| SimJP.exe | AFossilHuntGroundMap::DeinitialiseStatic | 0x194ea0 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-17 |
| SimJP.exe | AFossilHuntRegionMap::DeinitialiseStatic | 0x198a40 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-17 |
| SimJP.exe | AGUIRenderObject::DeinitialiseStatic | 0x278280 | sched | `mov    edx,0xffffffff` / `mov    dword ptr [esp+0x4],eax` | 2026-12-17 |
| SimJP.exe | AVisitorInterface::DeinitialiseStatic | 0x283f80 | regalloc | `push   esi` / `push   edi` | 2026-12-17 |
| TRenderInterface.dll | TDImp::ImportKeySequence | 0x16000 | regalloc | `mov    esi,dword ptr [esp+0xf4]` / `mov    ebp,dword ptr [esp+0xf4]` | 2026-12-17 |
| TTerrainInterface.dll | TTerrainInterface::SafeGetHeight | 0xb140 | regalloc | `push   ebp` / `push   esi` | 2026-12-17 |
| TTerrainInterface.dll | TTerrainInterface::CacheSectionHeights | 0xbbf0 | sched | `xor    edi,edi` / `mov    edx,ebx` | 2026-12-17 |
| TInputInterface.dll | TInputInterface::dtor | 0x2840 | sched | `mov    ecx,dword ptr [ebx+0x10]` / `lea    eax,[ebx+0xc]` | 2026-12-17 |
| TKernelInterface.dll | TProfilerStarter::ctor | 0x22460 | regalloc | `push   ebp` / `push   ebx` | 2026-12-17 |
| TKernelInterface.dll | TScheduler::dtor | 0x24be0 | shrink-wrap | `sub    esp,0x14` / `push   edi` | 2026-12-17 |
| SimJP.exe | AFlockManager::dtor | 0x929d0 | regalloc | `mov    edx,ecx` / `mov    eax,ecx` | 2026-12-17 |
| SimJP.exe | AAnimationState::GetFirstAnimationID | 0x256b10 | regalloc | `lea    edx,[ecx+0x4]` / `lea    eax,[ecx+0x4]` | 2026-12-17 |
| SimJP.exe | AUnitTypeList::dtor | 0x26b870 | sched | `mov    ecx,dword ptr [esi+0x8]` / `mov    dword ptr [ecx],0x0` | 2026-12-17 |
| TGuiInterface.dll | TGUIStyleState::dtor | 0x6990 | regalloc | `mov    edx,ecx` / `mov    eax,ecx` | 2026-12-17 |
| TGuiInterface.dll | TGUIComponentCache::Invalidate | 0x25d00 | sched | `mov    edx,ecx` / `lea    edx,[ecx+0x10]` | 2026-12-17 |
| TKernelInterface.dll | TScheduler::DeleteTaskAtomic | 0x25040 | regalloc | `mov    edi,dword ptr [esp+0x18]` / `mov    eax,dword ptr [esp+0x18]` | 2026-12-17 |
| TRenderD3DInterface.dll | TOrderTable::DeregisterAllMaterials | 0x5f60 | regalloc | `lea    eax,[ecx+0x10]` / `lea    edx,[ecx+0x10]` | 2026-12-17 |
| TRenderInterface.dll | TViewport::dtor | 0x12250 | regalloc | `mov    edx,dword ptr [ebx+0x3c]` / `mov    ecx,dword ptr [ebx+0x3c]` | 2026-12-17 |
| TRenderInterface.dll | TViewport::DeleteHandlers | 0x129f0 | regalloc | `mov    edx,ecx` / `mov    eax,ecx` | 2026-12-17 |
| TTerrainInterface.dll | THeightField::dtor | 0x10d0 | regalloc | `mov    edx,dword ptr [ebx+0x20]` / `mov    ecx,dword ptr [ebx+0x20]` | 2026-12-17 |
| TRenderInterface.dll | TTransformObject::ctor | 0x119e0 | regalloc | `push   esi` / `push   edi` | 2026-12-17 |
| PPropertyParser.dll | PPropertyWriter::Save | 0x81a0 | sched | `mov    dword ptr [esp],ecx` / `mov    dword ptr [esp+0x4],eax` | 2026-12-17 |
| TInputInterface.dll | TInputDevice::IsLatched | 0x14e0 | sched | `mov    dword ptr [esp],ebp` / `mov    dword ptr [esp+0x4],edx` | 2026-12-17 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::EmphasizeCenter | 0x14190 | sched | `inc    esi` / `movsx  ebp,word ptr [ecx+0xa]` | 2026-12-17 |
| SimJP.exe | AGeomIntersectResult::ctor | 0x1214c0 | regalloc | `push   ebp` / `push   esi` | 2026-12-17 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::EnableScratchPad | 0x9750 | regalloc | `push   edi` / `push   ebx` | 2026-12-17 |
| TKernelInterface.dll | TMath::SphereIntersectionPlanar | 0x19180 | regalloc | `push   ebx` / `push   esi` | 2026-12-17 |
| TKernelInterface.dll | TMath::RaySegmentVsLine2D | 0x19610 | fp | `fld    dword ptr [esi]` / `fmul   dword ptr [eax]` | 2026-12-17 |
| TRenderInterface.dll | TAnimation::ChangeToManaged | 0x5400 | regalloc | `push   edi` / `push   ebp` | 2026-12-17 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::CalcPercentageLand | 0x14270 | sched | `lea    edi,[edx+edx*1]` / `mov    ebx,dword ptr [eax+0x4]` | 2026-12-17 |
| TGuiInterface.dll | TGUIStyle::InitialiseStatic | 0x15da0 | regalloc | `push   ebp` / `push   esi` | 2026-12-17 |
| TGuiInterface.dll | TGUIWidget::InitialiseStatic | 0x1b510 | regalloc | `push   esi` / `push   edi` | 2026-12-17 |
| TGuiInterface.dll | TGUIWindow::InitialiseStatic | 0x21660 | regalloc | `push   esi` / `push   edi` | 2026-12-17 |
| TRenderInterface.dll | TScene::Update | 0x10a10 | sched | `mov    ecx,edx` / `fld    dword ptr [eax+0x4c]` | 2026-12-17 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::HeightBasedSmooth | 0xc9b0 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-17 |
| PGUICore.dll | PGUIListBox::EnsureVisibleImpl | 0xc160 | regalloc | `push   ebp` / `push   edi` | 2026-12-18 |
| PGUICore.dll | PGUITableBox::EnsureVisibleImpl | 0x1abc0 | regalloc | `mov    ecx,ebp` / `mov    eax,ebp` | 2026-12-18 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::CopyRegion | 0xc7d0 | regalloc | `mov    esi,dword ptr [esp+0x4c]` / `mov    ebx,dword ptr [esp+0x4c]` | 2026-12-18 |
| TInputDXInterface.dll | TInputDXInterface::EnumerateDeviceCallback | 0x3890 | regalloc | `mov    edi,dword ptr [esp+0x40]` / `mov    esi,dword ptr [esp+0x40]` | 2026-12-18 |
| TGuiInterface.dll | TGUIScreen::ctor | 0x13510 | regalloc | `push   esi` / `push   edi` | 2026-12-18 |
| TKernelInterface.dll | TISOFile::LoadBuffer | 0x140a0 | regalloc | `push   esi` / `push   edi` | 2026-12-19 |
| TRenderInterface.dll | TTextureFactory::Dump | 0xdf10 | regalloc | `push   esi` / `push   ebp` | 2026-12-19 |
| TKernelInterface.dll | TMatrix44::Invert | 0x1b570 | regalloc | `push   esi` / `push   edi` | 2026-12-19 |
| SimJP.exe | AUnitDinosaur::IsCarnivore | 0xcf030 | shrink-wrap | `push   esi` / `mov    edx,dword ptr ds:0x850064` | 2026-12-20 |
| SimJP.exe | ACommonBuildingComponent::CanHaveNormalVisitors | 0xee760 | regalloc | `push   esi` / `push   ebp` | 2026-12-20 |
| SimJP.exe | ADinopediaState::CreateObject | 0x135c70 | regalloc | `push   0x9c` / `push   0x54` | 2026-12-20 |
| SimJP.exe | ASafariSteer::IsAtRestPoint | 0x66770 | shrink-wrap | `mov    edx,dword ptr [ecx+0xcc]` / `push   esi` | 2026-12-22 |
| SimJP.exe | ATurretControlState::ProcessCommand | 0x168270 | regalloc | `push   esi` / `push   ebx` | 2026-12-22 |
| SimJP.exe | AUnitDinosaur::MatchIsLiveSickHerbivoreDinosaur | 0xcd2c0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AUnitDinosaur::MatchIsLiveSickCarnivoreDinosaur | 0xcd330 | regalloc | `push   ebx` / `push   esi` | 2026-12-23 |
| SimJP.exe | ARangerControllerList::IsBadWeather | 0xe9f40 | shrink-wrap | `push   ebx` / `mov    eax,ds:0x8500a0` | 2026-12-23 |
| SimJP.exe | AMission::ShowMissionFailure | 0x294d30 | regalloc | `mov    dword ptr [esp+0xc],0x3` / `mov    dword ptr [esp+0xc],0x4` | 2026-12-23 |
| SimJP.exe | AMission::ShowObjectiveTip | 0x295450 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | AMission::GetStatistic | 0x2969a0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | AMission::GetDinoTypeCount | 0x298740 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::SetAllVisitorFlags | 0x299340 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::IsCurrentResearch | 0x29a500 | regalloc | `push   ebp` / `push   esi` | 2026-12-23 |
| SimJP.exe | AMission::IsCurrentHunt | 0x29a710 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AMission::SetBuildingArrowTop | 0x29b100 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::GetDinoTypeCountInArea | 0x29c100 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | AMission::IsUnitBeingRescued | 0x29c570 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::IsUnitRescued | 0x29c660 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::ForceLeavePark | 0x29c750 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::IsJeepAtDepot | 0x29c830 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::IsJeepDestroyed | 0x29c920 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::SetUnitUserControlEnable | 0x29cdd0 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AParam::operator= | 0x25f930 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | AParam::Clear | 0x25ff20 | shrink-wrap | `mov    edi,ecx` / `push   esi` | 2026-12-23 |
| SimJP.exe | ??NAParam@@QAE_NABV0@@Z | 0x2601b0 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | ??OAParam@@QAE_NABV0@@Z | 0x2602c0 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | ??PAParam@@QAE_NABV0@@Z | 0x2603d0 | regalloc | `push   ebp` / `push   esi` | 2026-12-23 |
| SimJP.exe | AMission::dtor | 0x2929f0 | regalloc | `mov    eax,dword ptr [ebp+0x94]` / `mov    ecx,dword ptr [ebp+0x94]` | 2026-12-23 |
| SimJP.exe | AMission::ClearHintFlag | 0x296040 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::SetJeepsAvailable | 0x29d370 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMission::SetJeepsRemaining | 0x29d4c0 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AMissionController::SetMissionComplete | 0x2a3e90 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AMissionController::EndCurrentMission | 0x2a47b0 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AMissionParser::ParseAction | 0x2a74c0 | sched | `test   edi,edi` / `inc    esi` | 2026-12-23 |
| SimJP.exe | AActiveUnit::SetTargetPoint | 0xaa1c0 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AActiveUnit::PushTarget | 0xaa2c0 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AActiveUnit::SetRageIcon | 0xb92e0 | regalloc | `mov    eax,dword ptr [esp+0x1c]` / `mov    edx,dword ptr [esp+0x1c]` | 2026-12-23 |
| SimJP.exe | AUnitBehaviour::SetCurrentState | 0x263bd0 | regalloc | `mov    edx,dword ptr [esp+0x4]` / `mov    eax,dword ptr [esp+0x4]` | 2026-12-23 |
| SimJP.exe | AGameDialog::Create | 0x1743c0 | regalloc | `mov    ebx,ecx` / `mov    esi,ecx` | 2026-12-23 |
| SimJP.exe | ADialogUpgradeField::Connect | 0x18aeb0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AAttachedTransform::Assign | 0x256ff0 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | AMission::SysInternalSystemActiveFn | 0x29e3e0 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| TSpriteShaderD3D.dll | TSpriteShaderHAL::Invalidate | 0x28c0 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | ASaveData::GetValue | 0x7fd20 | regalloc | `push   ebx` / `push   ebp` | 2026-12-23 |
| SimJP.exe | ASaveData::PutValue | 0x805e0 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | ASaveData::PutValue | 0x80e00 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | ASaveData::GetSubProperty | 0x821d0 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | ASaveData::GetSubProperty | 0x82240 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AParkInfo::UpdateFinancialQuarter | 0x1ca0c0 | regalloc | `push   ebp` / `push   edi` | 2026-12-23 |
| SimJP.exe | AVisBalloonComponent::AttachVisitorsToRide | 0xf6220 | sched | `mov    dword ptr [esp+0x8],0xffffffff` / `mov    dword ptr [esp+0xc],ecx` | 2026-12-23 |
| SimJP.exe | AVisBalloonComponent::SpawnBalloon | 0xf63a0 | regalloc | `mov    edi,dword ptr [ebp+0xbc]` / `mov    edx,dword ptr [ebx+0x24]` | 2026-12-23 |
| SimJP.exe | AVisBalloonComponent::DetachVisitorsFromRide | 0xf6ae0 | sched | `mov    dword ptr [esp],ecx` / `mov    dword ptr [esp+0x4],ebx` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::RescueUnit | 0xfaf30 | regalloc | `mov    ebp,ecx` / `mov    edi,ecx` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::IsUnitRescued | 0xfafe0 | sched | `mov    dword ptr [esp],edx` / `mov    dword ptr [esp+0x4],ecx` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::DeleteAllContainedVisitors | 0xfb5d0 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::AddStrandedVisitor | 0xfb710 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::RemoveRescuedUnits | 0xfb850 | sched | `mov    dword ptr [esp],ecx` / `mov    dword ptr [esp+0x4],ebp` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::CloseRideStrandVisitors | 0xfb900 | shrink-wrap | `sub    esp,0xc` / `push   esi` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::AddVisitor | 0xfbc90 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::FindUserInList | 0xfbd30 | sched | `mov    dword ptr [esp],edx` / `mov    dword ptr [esp+0x4],ecx` | 2026-12-23 |
| SimJP.exe | ACamera::SetFocalPoint | 0x10b260 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | ACamera::SetPitch | 0x10b640 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AVisRideComponent::ConfirmUnitPurchase | 0xfbdd0 | regalloc | `push   0x58` / `push   0x78` | 2026-12-23 |
| SimJP.exe | AHatcheryComponent::IsValidDinoType | 0x105b50 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AHatcheryComponent::ForceOpenDoors | 0x105e50 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AHatcheryComponent::NumPopControlDinosRequired | 0x105fc0 | shrink-wrap | `push   esi` / `sub    esp,0xc` | 2026-12-23 |
| SimJP.exe | AVisibleUnit::GetSceneGraphNode | 0xdc7d0 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | AVisibleUnit::InitialLoadSteeringObject | 0xdfa80 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | ATreeManager::CreateDensityBuffer | 0x1e0610 | regalloc | `mov    edx,dword ptr [ecx+0x30]` / `mov    edx,dword ptr [ecx+0x2c]` | 2026-12-23 |
| SimJP.exe | ARoadIntersection::AddBuilding | 0x215720 | regalloc | `mov    ebx,dword ptr [esi+0x1c]` / `mov    ecx,dword ptr [esi+0x1c]` | 2026-12-23 |
| SimJP.exe | ARoadPoint::AddSegment | 0x218c20 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | ARoadPoint::GetSegmentDir | 0x21acf0 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AParticleSystem::StopParticles | 0x2d1880 | regalloc | `push   ebp` / `push   esi` | 2026-12-23 |
| SimJP.exe | ARoadNetwork::SerialiseRoadPointPtr | 0x2175b0 | sched | `shr    eax,0x3` / `movzx  edx,word ptr [edx+0x22]` | 2026-12-23 |
| SimJP.exe | ARoadNetwork::RemoveRoadPoint | 0x217c40 | shrink-wrap | `push   ebx` / `mov    esi,ecx` | 2026-12-23 |
| SimJP.exe | AAnimatableObject::PlayAnim | 0x251360 | fp | `fld    qword ptr ds:0x28` / `fld    dword ptr ds:0xd4397c` | 2026-12-23 |
| SimJP.exe | AAnimatableObject::PlayAnim | 0x251420 | fp | `fld    qword ptr ds:0x10` / `fld    dword ptr ds:0xd4398c` | 2026-12-23 |
| SimJP.exe | AUnitVehicle::PlayExplodeAnimation | 0xd8c40 | regalloc | `mov    ebp,dword ptr ds:0x0` / `mov    edx,dword ptr ds:0xd43f6c` | 2026-12-23 |
| SimJP.exe | AGUISystem::AddHudElement | 0x27c550 | regalloc | `push   edi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AWallManager::ConvertEnumDirToVector | 0x1eecc0 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AUnitBuilding::FillAccessorCollection | 0xc5830 | regalloc | `cmp    ecx,esi` / `cmp    esi,ecx` | 2026-12-23 |
| SimJP.exe | AMiniGameState::AddProxUnitsToRadar | 0x145df0 | regalloc | `mov    edi,ecx` / `mov    ebx,ecx` | 2026-12-23 |
| SimJP.exe | AMiniGameState::NearestTarget | 0x147420 | shrink-wrap | `push   ebx` / `sub    esp,0xc` | 2026-12-23 |
| SimJP.exe | AMiniRgrAttackState::OnActivate | 0x14f0a0 | sched | `call   0x15` / `lea    esi,[edi+0x7b8]` | 2026-12-23 |
| SimJP.exe | AMiniRgrAttackState::SetWeapon | 0x14f310 | regalloc | `push   ebp` / `push   esi` | 2026-12-23 |
| SimJP.exe | APhotoAlbum::RunScheduledDeletions | 0x1bf5a0 | regalloc | `mov    ecx,dword ptr [eax+0x20]` / `mov    edx,dword ptr [eax+0x20]` | 2026-12-23 |
| SimJP.exe | ALODRoadSteer::IsDecisionPoint | 0x235180 | regalloc | `push   ebx` / `push   esi` | 2026-12-23 |
| SimJP.exe | AVisSafariComponent::dtor | 0xfc570 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | ATreeDistribution::GetType1PointInRegion | 0x1d85e0 | regalloc | `mov    edx,dword ptr [esp+0x10]` / `mov    eax,dword ptr [esp+0x10]` | 2026-12-23 |
| SimJP.exe | ATreeDistribution::GetNextType1PointInRegion | 0x1d8650 | regalloc | `push   edi` / `push   ebx` | 2026-12-23 |
| SimJP.exe | ATreeDistribution::GetType2PointInRegion | 0x1d86e0 | regalloc | `mov    edx,dword ptr [esp+0x10]` / `mov    eax,dword ptr [esp+0x10]` | 2026-12-23 |
| SimJP.exe | ATreeDistribution::GetNextType2PointInRegion | 0x1d8750 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | ATreeDistribution::GetType1PointFromUISquare | 0x1d87d0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | ATreeDistribution::GetType2PointFromUISquare | 0x1d8820 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | ASafariPoint::ctor | 0x21edc0 | regalloc | `push   ebx` / `push   edi` | 2026-12-23 |
| SimJP.exe | ASafariPoint::ctor | 0x21ee10 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | ACreatureSteer::Imp_Command_SetTargetPoint | 0x23cc30 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AVisSafariComponent::RunPostCreatedGameState | 0xfd170 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AEnclosureAnalyser::Deserialise | 0x26c590 | regalloc | `cmp    ebx,0x2` / `cmp    ebx,0x3` | 2026-12-23 |
| SimJP.exe | AEnclosureAnalyser::GetClassSpeciesCount | 0x26c6c0 | sched | `mov    edx,0x1` / `mov    esi,dword ptr [edi+0xa2c]` | 2026-12-23 |
| SimJP.exe | AInputMap::IsInput | 0x116bb0 | regalloc | `lea    edx,[esp+0x8]` / `lea    eax,[esp+0x8]` | 2026-12-23 |
| SimJP.exe | AInputMap::FindDoodad | 0x116d20 | sched | `mov    dword ptr [esp],edi` / `mov    dword ptr [esp+0x4],eax` | 2026-12-23 |
| SimJP.exe | AInputMap::GetDoodadLabel | 0x117020 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | ADNAInventoryDialog::RegenerateQueue | 0x16fa30 | sched | `call   0x19` / `add    esi,0xa40` | 2026-12-23 |
| SimJP.exe | ADNAInventoryDialog::OnSellItemConfirm | 0x170140 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | ADNAItem::CalculateMoneyValue | 0x2005e0 | regalloc | `xor    edx,edx` / `xor    eax,eax` | 2026-12-23 |
| SimJP.exe | ADNAManager::GetItemIcon | 0x201080 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AMiniGameState::ProcessInput | 0x1435c0 | regalloc | `push   edi` / `push   esi` | 2026-12-23 |
| SimJP.exe | AGUIGameHUD::SetHintMessage | 0x272d90 | regalloc | `push   ebx` / `push   edi` | 2026-12-23 |
| SimJP.exe | AVisitorInterface::GetVisitorType | 0x2864c0 | regalloc | `push   esi` / `push   edi` | 2026-12-23 |
| SimJP.exe | AVisitorInterface::ChangeVisitorState | 0x287d10 | regalloc | `push   esi` / `push   ebp` | 2026-12-23 |
| SimJP.exe | AVisitorInterface::Imp_GetScreenName | 0x28a0b0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | AVisitorInterface::GetVisitorNameAux | 0x28a2f0 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | AVisitorInterface::GetVisitorName | 0x28a690 | regalloc | `push   ebp` / `push   ebx` | 2026-12-23 |
| SimJP.exe | AAwardManager::SerialiseAwardList | 0x20df60 | sched | `mov    eax,ebx` / `mov    edx,dword ptr [ebp+0x4]` | 2026-12-23 |
| SimJP.exe | AFoodDispComp::CanDispenseNow | 0x102f40 | regalloc | `mov    ebp,dword ptr [esp+0x10]` / `mov    esi,dword ptr [esp+0x10]` | 2026-12-24 |
| SimJP.exe | AFoodDispComp::StartReleaseFood | 0x1032d0 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AMiniGameState::SetCameraType | 0x146580 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AParkInfo::NewVisitorArrival | 0x1ca140 | fp | `fadd   dword ptr [esp+0x10]` / `fld    dword ptr [esp+0x10]` | 2026-12-24 |
| SimJP.exe | ASafariNetworkManager::CanPlaceGate | 0x1d6d10 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | ASoundManager::ctor | 0x28dd50 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-24 |
| SimJP.exe | ASoundManager::OnUpdate | 0x28e150 | regalloc | `mov    ebx,ecx` / `mov    ebp,ecx` | 2026-12-24 |
| SimJP.exe | ADinoInfo::dtor | 0x694a0 | regalloc | `push   ebx` / `push   esi` | 2026-12-24 |
| SimJP.exe | ADriveManager::ctor | 0x90130 | regalloc | `push   ebx` / `push   edi` | 2026-12-24 |
| SimJP.exe | ASecurityCameraComponent::GetRandomLookAtTarget | 0xf0ae0 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | ASecurityCameraComponent::LookAtTarget | 0xf1040 | regalloc | `mov    eax,dword ptr [esp+0xc]` / `mov    edx,dword ptr [esp+0xc]` | 2026-12-24 |
| SimJP.exe | ADinoAnalyserComponent::AddDinoScoreInfo | 0x1bc230 | regalloc | `mov    eax,dword ptr [edi+0x1c]` / `mov    esi,dword ptr [edi+0x1c]` | 2026-12-24 |
| SimJP.exe | AUIDMap::Exists | 0x99000 | regalloc | `lea    ecx,[ecx+edx*1]` / `lea    ecx,[edx+ecx*1]` | 2026-12-24 |
| SimJP.exe | AFloraPlacementState::PayForTree | 0x137190 | shrink-wrap | `push   ebp` / `sub    esp,0x8` | 2026-12-24 |
| SimJP.exe | AUnitOrdersState::OnActivate | 0x169c30 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | ALoadTimeProfiler::ProfileEnd | 0x72fe0 | regalloc | `push   ebx` / `push   edi` | 2026-12-24 |
| SimJP.exe | AUnitBuilding::IsBuildingFull | 0xc5210 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::ExecuteOrder_Move | 0xcb520 | regalloc | `push   0x114` / `push   0x120` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::GetActivity | 0xcc710 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::GetDiseaseName | 0xcca50 | regalloc | `push   ebp` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::MatchIsLiveSickDinosaur | 0xcd270 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::MatchIsLiveEnragedDinosaur | 0xcd3a0 | regalloc | `push   edi` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::MatchIsLiveEnragedHerbivoreDinosaur | 0xcd400 | regalloc | `push   edi` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AUnitDinosaur::MatchIsLiveEnragedCarnivoreDinosaur | 0xcd480 | regalloc | `push   edi` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AUnitHelicopterCommon::OnWeatherChanged | 0xd2d60 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AAutoLoadingData::FindVariableType | 0xebf20 | regalloc | `push   edi` / `push   ebx` | 2026-12-24 |
| SimJP.exe | ACommonBuildingComponent::CanHaveScaredVisitors | 0xee720 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | ACommonBuildingComponent::SetHealth | 0xee7d0 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | ACommonBuildingComponent::ChangeHealth | 0xee810 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AShootingUnitComponent::ReloadWeapon | 0xf2f00 | regalloc | `push   ebx` / `push   esi` | 2026-12-24 |
| SimJP.exe | AVisSafariComponent::AttachVisitorsToRide | 0xfd350 | sched | `mov    dword ptr [esp],esi` / `mov    dword ptr [esp+0x4],ebx` | 2026-12-24 |
| SimJP.exe | AUnitSelection::GetUnitGlobal | 0x1272e0 | regalloc | `mov    ecx,dword ptr [esp+0x8]` / `mov    edx,dword ptr [esp+0x8]` | 2026-12-24 |
| SimJP.exe | ABalloonWaypointState::IsValidWaypointPos | 0x12a620 | regalloc | `push   ebx` / `push   esi` | 2026-12-24 |
| SimJP.exe | AUnitInfoState::OnInsertion | 0x168d20 | regalloc | `push   ebp` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AToolbarHudElement::OnActionEvent | 0x1b7350 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | ARoadNetwork::dtor | 0x215c50 | sched | `xor    edx,edx` / `mov    edx,dword ptr [ebx+0x34]` | 2026-12-24 |
| SimJP.exe | ARoadNetwork::Create | 0x215df0 | sched | `mov    dword ptr [edi+0xc],0x5` / `mov    ecx,dword ptr ds:0x85006c` | 2026-12-24 |
| SimJP.exe | ARoadPoint::RemoveIntersectionIfNotNeeded | 0x21aac0 | shrink-wrap | `sub    esp,0xc` / `push   esi` | 2026-12-24 |
| SimJP.exe | AHelicopterSteer::SetState_FlyToTarget_Strafe | 0x231ba0 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AHelicopterSteer::SetState_FlyToOffsetTarget | 0x231c70 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AHelicopterSteer::SetState_Takeoff | 0x231d40 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AHelicopterSteer::SetState_FlyToWaypoint | 0x231e10 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AHelicopterSteer::SetState_FlyToFlightHeight | 0x231fd0 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AGeomTemplate::AddBoneGeom | 0x24b300 | sched | `mov    ebx,dword ptr [ebx+0x24]` / `lea    edi,[eax*8+0x0]` | 2026-12-24 |
| SimJP.exe | AUnitBehaviourMgr::LoadBehaviour | 0x263fe0 | regalloc | `mov    eax,0x2158` / `mov    eax,0x2150` | 2026-12-24 |
| SimJP.exe | AUnitBehaviourMgr::LoadBehaviourCallable | 0x264170 | regalloc | `mov    ebp,ecx` / `mov    edi,ecx` | 2026-12-24 |
| SimJP.exe | AVisitorInterface::IsOrderAllowed_Rescue | 0x2862a0 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AMusicManager::CreateAmbientLoop | 0x28b5c0 | regalloc | `mov    ebp,edx` / `mov    ebp,eax` | 2026-12-24 |
| SimJP.exe | AMissionController::dtor | 0x2a2f10 | regalloc | `push   ebp` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AMissionController::IsFossilGroundUnlocked | 0x2a4a80 | sched | `mov    eax,dword ptr [esp+0x8]` / `lea    ecx,[esp]` | 2026-12-24 |
| SimJP.exe | AMissionController::LoadMission | 0x2a5250 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AMissionFSMState::Update | 0x2a6450 | regalloc | `mov    edx,dword ptr [esp+0x18]` / `mov    edi,dword ptr [esp+0x18]` | 2026-12-24 |
| SimJP.exe | ACheatActivator::TriggerCheatPopup | 0x65480 | regalloc | `mov    esi,eax` / `mov    ebp,eax` | 2026-12-24 |
| SimJP.exe | ALoadTimeProfiler::ProfileBegin | 0x72ef0 | regalloc | `mov    edx,dword ptr [ebp+0x8]` / `mov    eax,dword ptr [ebp+0x8]` | 2026-12-24 |
| SimJP.exe | ASteerManager::IsPassable | 0x959c0 | regalloc | `mov    ebx,dword ptr [esp+0x1c]` / `mov    ebp,dword ptr [esp+0x1c]` | 2026-12-24 |
| SimJP.exe | ASteerManager::IsPassable | 0x95a50 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AUnitManager::ctor | 0x9f0c0 | regalloc | `mov    dword ptr [ebp+0x19094],edx` / `mov    dword ptr [ebp+0x1909c],edx` | 2026-12-24 |
| SimJP.exe | AGameMenuState::OnDeactivate | 0x138b80 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AGameMenuState::ToggleEmergencyMode | 0x139c60 | sched | `xor    eax,eax` / `mov    ecx,dword ptr ds:0x850030` | 2026-12-24 |
| SimJP.exe | AStructureSummaryDialog::SelectStructure | 0x178a40 | regalloc | `push   ebx` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AFossilHuntDialog::OnUnlockGroundResponse | 0x190750 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | ANeuralNetFile::CreateNetFile | 0x265df0 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AMiniSafariState::UpdateShootStateContextButtons | 0x154de0 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AVisBalloonComponent::CreateWaypointUnit | 0xf68e0 | sched | `mov    eax,dword ptr [edi]` / `mov    esi,dword ptr [edx+0x14]` | 2026-12-24 |
| SimJP.exe | ADriveVehicleState::ProcessCommand | 0x136240 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AHeadOfficePerformanceData::GetCurrentMessage | 0x1aa280 | sched | `mov    dword ptr [edi],0x0` / `mov    edx,dword ptr [ebp+0x4]` | 2026-12-24 |
| SimJP.exe | AWeatherHudElement::SetHudVisibility | 0x1ba250 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AResearchParkHasOpenedRequirement::IsSatisfied | 0x20ca40 | regalloc | `push   ebx` / `push   edi` | 2026-12-24 |
| SimJP.exe | AGUIInputContext::UpdateStatusDisplay | 0x273c80 | regalloc | `mov    ebx,eax` / `mov    edi,eax` | 2026-12-24 |
| SimJP.exe | AGUIInputContext::SetContextCommand | 0x273e20 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | AActiveUnit::IsFacingTarget | 0xadd00 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AVisSafariComponent::SpawnDeadJeepInFrontOfDepot | 0xfd240 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | ABuildPlacementState::PlaceThing | 0x12be40 | regalloc | `mov    ebp,ecx` / `mov    edi,ecx` | 2026-12-24 |
| SimJP.exe | ABalloonWaypointState::SetAllWaypointsVisible | 0x12a8b0 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AMiniSafariState::OnAbandonMessage | 0x156420 | regalloc | `push   ebx` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AFatalityHudElement::AddFatalityData | 0x1ab3f0 | sched | `mov    edx,dword ptr [edi+0x30]` / `mov    eax,dword ptr [eax]` | 2026-12-24 |
| SimJP.exe | ADinopediaSpeciesListDialog::OnRowChange | 0x1a4650 | sched | `mov    ebp,dword ptr [ebp+0x0]` / `xor    eax,eax` | 2026-12-24 |
| SimJP.exe | AResearchVaccineFoundEffect::OnReceive | 0x208320 | regalloc | `push   ebx` / `push   esi` | 2026-12-24 |
| SimJP.exe | AAirSteer::GetRelativeToWorld | 0x22d7e0 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| PGUIRenderer.dll | PGUITRTextureFactory::ResolveMaterials | 0x6910 | sched | `mov    dword ptr [esp],ecx` / `mov    dword ptr [esp+0x4],edx` | 2026-12-24 |
| SimJP.exe | AVisSafariComponent::DetachVisitorsFromRide | 0xfdcf0 | regalloc | `mov    eax,ebx` / `mov    edx,ebx` | 2026-12-24 |
| SimJP.exe | AVisSafariComponent::UpdateVisitorsOnRide | 0xfddb0 | sched | `mov    dword ptr [esp+0x8],0xffffffff` / `mov    dword ptr [esp+0xc],edx` | 2026-12-24 |
| SimJP.exe | AGatePlacementState::CanPlace | 0x13b890 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | ALoadSaveState::OnRemoval | 0x13e0a0 | sched | `mov    eax,0x0` / `test   edx,edx` | 2026-12-24 |
| SimJP.exe | AMiniGameState::AddAllProxTargets | 0x1471c0 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | ADNAInventoryDialog::FindDNAItem | 0x170310 | sched | `xor    eax,eax` / `add    ebx,0xa40` | 2026-12-24 |
| SimJP.exe | AFossilHuntManager::AreAllUnlockedSitesExhausted | 0x1977e0 | sched | `xor    eax,eax` / `add    edx,0x20` | 2026-12-24 |
| SimJP.exe | AUnitSelectionHudElement::OnGuiPaint | 0x1b8720 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | APhotoAlbum::RemovePhotoObjective | 0x1bd770 | sched | `xor    ebx,ebx` / `mov    esi,dword ptr [ecx+0x44]` | 2026-12-24 |
| SimJP.exe | APhotoAlbum::RemovePhotoObjective | 0x1bd840 | sched | `xor    ebx,ebx` / `mov    esi,dword ptr [ecx+0x44]` | 2026-12-24 |
| SimJP.exe | ATreeDistribution::SwapType1Tree | 0x1d89a0 | regalloc | `push   ebx` / `push   esi` | 2026-12-24 |
| SimJP.exe | ATreeManager::ReduceEntireDensity | 0x1db950 | regalloc | `mov    esi,ecx` / `mov    ebp,ecx` | 2026-12-24 |
| SimJP.exe | ACreatureSteer::HardAvoidObject | 0x23a2e0 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AFeatureInfo::ClearAll | 0x6f8b0 | sched | `mov    dword ptr [esp+0x10],0xffffffff` / `mov    dword ptr [esp+0x14],ecx` | 2026-12-24 |
| SimJP.exe | ARootTask::IsRenderWorld | 0x7af40 | regalloc | `push   ebx` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AVisComponent::AddVisitorDirtiness | 0xf7ef0 | regalloc | `push   esi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | SequenceTransition::dtor | 0x10fd10 | sched | `mov    dword ptr [esp+0x8],0xffffffff` / `mov    dword ptr [esp+0xc],ecx` | 2026-12-24 |
| SimJP.exe | ASafariLayingState::DestroyDecals | 0x15a790 | regalloc | `mov    edx,dword ptr ds:0x0` / `mov    ecx,dword ptr ds:0x85006c` | 2026-12-24 |
| SimJP.exe | ADNAModificationDialog::IsValidDinoType | 0x1717f0 | shrink-wrap | `mov    ecx,dword ptr [esp+0x4]` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AToolbarHudElement::Imp_Update | 0x1b6fc0 | regalloc | `push   edi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AUnitSelectionHudElement::ResetSelection | 0x1b8210 | sched | `mov    dword ptr [esp+0x8],0xffffffff` / `mov    dword ptr [esp+0xc],edx` | 2026-12-24 |
| SimJP.exe | AInteriorAnimatingPath::UnitExitedPath | 0x21fd60 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | ANamedAnimation::IsStartAnimation | 0x259a60 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AVisitorInterface::IncreaseWanderRandomCount | 0x287990 | sched | `mov    edx,dword ptr ds:0x0` / `movzx  eax,byte ptr [ecx+0x81]` | 2026-12-24 |
| SimJP.exe | AFadeDist::SetFadeData | 0x6ef50 | shrink-wrap | `mov    eax,dword ptr [esp+0x4]` / `push   esi` | 2026-12-24 |
| SimJP.exe | ARandomAnimations::dtor | 0x25a210 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AUnitHash::CreateHashUnitRef | 0x9d090 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AMiniRgrAttackState::ShowHudElements | 0x151710 | sched | `mov    ecx,edi` / `lea    ebx,[edi+0x2f4]` | 2026-12-24 |
| SimJP.exe | AMiniRgrAttackState::StartCameraMove | 0x151b80 | shrink-wrap | `push   ebx` / `mov    edi,ecx` | 2026-12-24 |
| SimJP.exe | ATrigger::ctor | 0x153e50 | regalloc | `mov    edx,dword ptr [eax+0x22]` / `mov    edx,dword ptr [eax+0x24]` | 2026-12-24 |
| SimJP.exe | AResearchVaccineFoundEffect::Create | 0x208260 | regalloc | `xor    eax,eax` / `xor    ebp,ebp` | 2026-12-24 |
| SimJP.exe | AResearchDiseaseFoundRequirement::Create | 0x20caa0 | regalloc | `xor    eax,eax` / `xor    ebp,ebp` | 2026-12-24 |
| SimJP.exe | ATriggerManager::GetTriggerEventEmitter | 0x2acf50 | regalloc | `add    ecx,0x22` / `add    ecx,0x24` | 2026-12-24 |
| SimJP.exe | ACameraManager::SetMRUCamera | 0x10ccd0 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | ADialogFieldManager::FindParamTransformFunction | 0x1884f0 | regalloc | `push   esi` / `push   edi` | 2026-12-24 |
| SimJP.exe | AUnitHelicopter::UpdatePassengers | 0xd0880 | regalloc | `mov    dword ptr [esp+0xc],ebx` / `mov    dword ptr [esp+0x10],edx` | 2026-12-24 |
| SimJP.exe | AFlock::GetAlphaUnit | 0x91380 | regalloc | `mov    edx,ecx` / `mov    ebp,ecx` | 2026-12-24 |
| SimJP.exe | AUIDMap::Retrieve | 0x98f80 | regalloc | `mov    ebp,eax` / `mov    edx,eax` | 2026-12-24 |
| SimJP.exe | AUnitManager::InsertTypeLookup | 0xa1c10 | regalloc | `push   esi` / `push   ebx` | 2026-12-24 |
| SimJP.exe | AUnitSelection::OnCreate | 0x126d50 | regalloc | `push   ebx` / `push   ebp` | 2026-12-24 |
| SimJP.exe | ADinopediaPopularityDialog::ctor | 0x19ffd0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AMission::IsUnitDead | 0x29b320 | regalloc | `push   edi` / `push   ebp` | 2026-12-24 |
| SimJP.exe | AHelipadEntranceComponent::UpdateParkState | 0xf41f0 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | ACommonBuildingComponent::UnitExitedBuilding | 0xee690 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AUnitSelection::GetUnitNearest | 0x1273a0 | regalloc | `mov    esi,dword ptr [esp+0x30]` / `mov    edi,dword ptr [esp+0x30]` | 2026-12-24 |
| SimJP.exe | ABuildPlacementState::PlaceBuilding | 0x12d870 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-24 |
| SimJP.exe | ALoadSaveState::FindSaveHeader | 0x13e4a0 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | ALoadSaveState::DeleteSaveHeader | 0x13e550 | regalloc | `push   ebx` / `push   edi` | 2026-12-24 |
| SimJP.exe | AUnitSelectionHudElement::AddBoxSelectionUnit | 0x1b82f0 | regalloc | `mov    edi,dword ptr [esi+0x18]` / `mov    ebp,dword ptr [esi+0x18]` | 2026-12-24 |
| SimJP.exe | APhotoAnalyserDialog::OnActivate | 0x1c2bf0 | sched | `lea    edi,[esi+0x74]` / `mov    ecx,dword ptr [esi+0x2c]` | 2026-12-24 |
| SimJP.exe | ASafariNetwork::CreateRoadPoint | 0x21dc30 | shrink-wrap | `push   esi` / `sub    esp,0xc` | 2026-12-24 |
| SimJP.exe | ARoadAddonInteraction::Update | 0x247ee0 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AActiveUnit::SeekTarget | 0xaaa20 | regalloc | `mov    ebp,ecx` / `mov    ebx,ecx` | 2026-12-24 |
| SimJP.exe | AUnitVaccinationOrderPopup::ProcessCommand | 0x1851f0 | regalloc | `push   edi` / `push   esi` | 2026-12-24 |
| SimJP.exe | AHeadOfficePerformanceDialog::OnActivate | 0x1aaa40 | shrink-wrap | `mov    edx,dword ptr [edi+0x74]` / `push   0x0` | 2026-12-24 |
| SimJP.exe | AParticleSystem::OnUpdate | 0x2d2020 | regalloc | `mov    ebx,dword ptr [esp+0x28]` / `mov    esi,dword ptr [esp+0x28]` | 2026-12-24 |
| SimJP.exe | AOptionLogic::LoadOptions | 0x742e0 | sched | `mov    eax,dword ptr [edi]` / `mov    ecx,esi` | 2026-12-24 |
| SimJP.exe | AUnitArtifact::RefreshObject | 0xc32b0 | sched | `mov    edx,dword ptr [edi+0xb4]` / `mov    ecx,dword ptr ds:0x85006c` | 2026-12-24 |
| SimJP.exe | AMiniGameState::PrevVisibleTarget | 0x147300 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | AWindowsScreenResDialog::OnAcceptButtonAction | 0x17ece0 | regalloc | `push   ebp` / `push   edi` | 2026-12-24 |
| SimJP.exe | AWallManager::SetSelectedWall | 0x1ed760 | regalloc | `push   ebp` / `push   esi` | 2026-12-24 |
| SimJP.exe | AToshiAnimationSystem::InstantiateNewModel | 0x25aac0 | shrink-wrap | `sub    esp,0x1c` / `push   esi` | 2026-12-24 |
| SimJP.exe | AEnclosureAnalyser::GetBestDinoScore | 0x26d9b0 | sched | `xor    esi,esi` / `mov    esi,dword ptr [eax+0xa2c]` | 2026-12-24 |
| SimJP.exe | ADialogVisibleDinosField::ctor | 0x18b1a0 | regalloc | `mov    dword ptr [ebx+0x24],edx` / `mov    dword ptr [ebx+0x28],edx` | 2026-12-25 |
| TGuiInterface.dll | TGUIComponent::IsReferencingTextureSection | 0x25ab0 | regalloc | `mov    ebx,ecx` / `mov    edi,ecx` | 2026-12-25 |
| TGuiInterface.dll | TGUIComponent::IsReferencingFont | 0x25b20 | regalloc | `mov    ebx,ecx` / `mov    edi,ecx` | 2026-12-25 |
| TGuiInterface.dll | TGUIFrameComponent::GetPreferredSize | 0x28a80 | regalloc | `mov    ebx,ecx` / `mov    ebp,ecx` | 2026-12-25 |
| SimJP.exe | AUnitManager::PreloadUnit | 0xa1db0 | sched | `add    edi,0x28` / `lea    edx,[esp+0x10]` | 2026-12-25 |
| SimJP.exe | SequenceTransition::Add | 0x110d50 | regalloc | `lea    eax,[ebx+0x4]` / `lea    esi,[ebx+0x4]` | 2026-12-25 |
| SimJP.exe | APhotoAlbum::AddPlayerRewardScore | 0x1bf680 | regalloc | `mov    edx,dword ptr [esp+0x28]` / `mov    ebp,dword ptr [esp+0x28]` | 2026-12-25 |
| SimJP.exe | AInteriorNetwork::Create | 0x2220b0 | regalloc | `mov    edx,dword ptr [esp+0x30]` / `mov    eax,dword ptr [esp+0x30]` | 2026-12-25 |
| PGUICore.dll | PGUIHorizontalSplit::Layout | 0x6ed0 | regalloc | `cmp    eax,0x1` / `cmp    eax,0x2` | 2026-12-25 |
| PGUICore.dll | PGUIVerticalSplit::Layout | 0x1cfb0 | regalloc | `mov    edi,ecx` / `mov    esi,ecx` | 2026-12-25 |
| SimJP.exe | AUnitHelicopterCommon::Imp_IsOrderAllowed_FlyControlOrder | 0xd28c0 | regalloc | `push   edi` / `push   esi` | 2026-12-25 |
| SimJP.exe | AUnitRoadBuilding::Serialise | 0xd3c00 | sched | `push   edi` / `mov    edx,dword ptr ds:0x739e0c` | 2026-12-25 |
| SimJP.exe | AUnitRoadBuilding::Deserialise | 0xd3c70 | sched | `push   edi` / `mov    edx,dword ptr ds:0x739e0c` | 2026-12-25 |
| SimJP.exe | ADinoSummaryDialog::OnRowChange | 0x16e690 | sched | `neg    edx` / `mov    ecx,dword ptr [esi+0x6c]` | 2026-12-25 |
| SimJP.exe | AToshiAnimationSystem::IsAnimationPlaying | 0x25b0b0 | regalloc | `push   esi` / `push   ebp` | 2026-12-25 |
| SimJP.exe | AMissionFSM::ctor | 0x2a64d0 | regalloc | `mov    dword ptr [esi+0x3c],edx` / `mov    dword ptr [esi+0x38],edx` | 2026-12-25 |
| SimJP.exe | AParamNamedTypeArray::CopyArray | 0x262280 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| PGUICore.dll | PGUIListBox::Pack | 0x9e30 | sched | `movsx  eax,word ptr [ebp+0x72]` / `xor    esi,esi` | 2026-12-25 |
| PGUICore.dll | PGUITableBox::Pack | 0x18f80 | sched | `movsx  edx,word ptr [ebx+0x70]` / `xor    esi,esi` | 2026-12-25 |
| SimJP.exe | ADriveGroup::Result | 0x8fce0 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| SimJP.exe | APlayerInfo::ModifyEntryFee | 0x1d5ff0 | regalloc | `push   ebx` / `push   esi` | 2026-12-25 |
| TTerrainShaderD3D.dll | TTerrainMeshHAL::ctor | 0x11150 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| TKernelInterface.dll | ISO9660Directory::ReadInFromPathTable | 0x13700 | regalloc | `mov    cx,word ptr [ecx]` / `movzx  ecx,word ptr [ecx]` | 2026-12-25 |
| TKernelInterface.dll | TKernelInterface::LoadInterface | 0x14c90 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| TKernelInterface.dll | TLocale::Reset | 0x15690 | regalloc | `push   ebx` / `push   ebp` | 2026-12-25 |
| TKernelInterface.dll | TLocale::ChangeLocale | 0x15e10 | regalloc | `push   ebx` / `push   ebp` | 2026-12-25 |
| TKernelInterface.dll | TLocale::ChangeLocale | 0x15e90 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| TSpriteShaderD3D.dll | TSpriteMeshHAL::ctor | 0x3830 | regalloc | `push   edi` / `push   esi` | 2026-12-25 |
| TTerrainInterface.dll | TTerrainInterface::ComputeStrataBuffer | 0xb2b0 | regalloc | `mov    edi,dword ptr [esp+0x2c]` / `mov    esi,dword ptr [esp+0x28]` | 2026-12-25 |
| TTerrainShaderD3D.dll | TGrassShaderHAL::IsCapableGrass | 0x132c0 | regalloc | `push   edi` / `push   ebp` | 2026-12-25 |
| SimJP.exe | ATerrainSelection::AddUIFootPrint | 0x122ec0 | regalloc | `lea    edx,[esi+0xa4]` / `lea    ebx,[esi+0xa4]` | 2026-12-25 |
| SimJP.exe | AMiniGameState::ProcessInput_View | 0x145320 | regalloc | `mov    eax,dword ptr [edi+0x4]` / `mov    edx,dword ptr [edi+0x4]` | 2026-12-25 |
| SimJP.exe | AUnitBehaviour::dtor | 0x263610 | regalloc | `mov    esi,ecx` / `mov    ebx,ecx` | 2026-12-25 |
| SimJP.exe | ANeuralNetFile::Assume | 0x2657a0 | sched | `xor    ecx,ecx` / `mov    edx,dword ptr [ebp+0x8]` | 2026-12-25 |
| TGuiInterface.dll | TGUIWidget::Paint | 0x1ecd0 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-25 |
| TKernelInterface.dll | TFileManager::ValidateSystemPath | 0xb4f0 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| TKernelInterface.dll | TClass::FindCommonBaseClass | 0x1feb0 | regalloc | `mov    edx,dword ptr [esp+0x98]` / `mov    eax,dword ptr [esp+0x98]` | 2026-12-25 |
| TRenderD3DInterface.dll | TRenderD3DInterface::Clear | 0x8aa0 | shrink-wrap | `sub    esp,0x14` / `push   esi` | 2026-12-25 |
| TRenderD3DInterface.dll | TIndexBlockResource::Lock | 0xb950 | sched | `mov    edi,dword ptr [esi+0x3c]` / `movzx  ebx,word ptr [esi+0x38]` | 2026-12-25 |
| TTerrainShaderD3D.dll | TGrassMaterialHAL::ctor | 0x159b0 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| PGUICore.dll | PGUITableBox::UpdateWidgets | 0x19bc0 | regalloc | `mov    esi,dword ptr [esp+0x28]` / `mov    edx,dword ptr [esp+0x28]` | 2026-12-25 |
| SimJP.exe | AFrontEndMainMenuState::ProcessInput | 0x86250 | shrink-wrap | `push   ebx` / `sub    esp,0x8` | 2026-12-25 |
| SimJP.exe | AUnitBuilding::GetDialog | 0xc5720 | sched | `mov    ebx,esi` / `mov    eax,dword ptr [esi+0xb0]` | 2026-12-25 |
| SimJP.exe | AUnitHelicopter::RemovePassenger | 0xd07b0 | regalloc | `mov    edx,dword ptr [esp+0x18]` / `mov    eax,dword ptr [esp+0x18]` | 2026-12-25 |
| SimJP.exe | AActualStaffController::StaffHireAux | 0xe8000 | regalloc | `mov    ebp,ecx` / `mov    edi,ecx` | 2026-12-25 |
| SimJP.exe | AVisSafariComponent::CanRideBeOpen | 0xfdee0 | shrink-wrap | `push   esi` / `sub    esp,0x14` | 2026-12-25 |
| SimJP.exe | ABuildPlacementState::DoRemoveState | 0x12d740 | sched | `mov    ecx,dword ptr [ecx+0x60]` / `mov    esi,dword ptr ds:0x84c3e0` | 2026-12-25 |
| SimJP.exe | ASafariLayingState::dtor | 0x159a00 | regalloc | `mov    eax,dword ptr [esi+0x18c]` / `mov    ecx,dword ptr [esi+0x18c]` | 2026-12-25 |
| SimJP.exe | AScriptMoveState::ProcessInput | 0x15b4c0 | regalloc | `push   edi` / `push   ebp` | 2026-12-25 |
| SimJP.exe | AScriptMoveState::SetHUDMessage | 0x15c020 | shrink-wrap | `push   edi` / `add    edi,0x10` | 2026-12-25 |
| SimJP.exe | AFossilMarketDialog::OnActivate | 0x1729e0 | sched | `mov    edx,dword ptr [edi+0x68]` / `lea    ecx,[edi+0xb8]` | 2026-12-25 |
| SimJP.exe | ATreeAnalyserComponent::LoadAnalyserSettings | 0x1c1380 | regalloc | `push   ebp` / `push   edi` | 2026-12-25 |
| SimJP.exe | AParkInfo::Deserialise | 0x1c87e0 | regalloc | `mov    edx,dword ptr [esi+0x9c]` / `mov    eax,dword ptr [esi+0x9c]` | 2026-12-25 |
| SimJP.exe | AParkEventSystem::EventNameToId | 0x2050e0 | shrink-wrap | `sub    esp,0xc` / `push   edi` | 2026-12-25 |
| SimJP.exe | AParkEventSystem::AddEvent | 0x2052d0 | regalloc | `push   edi` / `push   esi` | 2026-12-25 |
| SimJP.exe | ASafariNetwork::GetRoadPoint | 0x21d050 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| SimJP.exe | AInteriorPath::IsPathNumUsersFull | 0x2237a0 | regalloc | `mov    esi,edx` / `mov    ebx,edx` | 2026-12-25 |
| SimJP.exe | ABalloonSteer::Imp_Update | 0x22dff0 | regalloc | `push   ebp` / `push   esi` | 2026-12-25 |
| SimJP.exe | AModelRepos::dtor | 0x2594c0 | regalloc | `mov    ecx,dword ptr [ebx+0x28]` / `mov    eax,dword ptr [ebx+0x28]` | 2026-12-25 |
| SimJP.exe | AToshiAnimationSystem::LoadKeyFrameLibrary | 0x25bdf0 | regalloc | `push   edi` / `push   esi` | 2026-12-25 |
| TGuiInterface.dll | TGUIFont::AddTexture | 0xc4e0 | sched | `mov    edx,dword ptr [ebp+0x28]` / `movzx  edx,word ptr [esp+0x28]` | 2026-12-25 |
| TGuiInterface.dll | TGUIInterface::AddSku | 0x10d80 | regalloc | `mov    ebx,dword ptr [esp+0x20]` / `mov    ebp,dword ptr [esp+0x20]` | 2026-12-25 |
| SimJP.exe | AUnitHelicopter::AddPassenger | 0xd06b0 | regalloc | `mov    ebx,dword ptr [esp+0x20]` / `mov    esi,dword ptr [esp+0x20]` | 2026-12-25 |
| SimJP.exe | ARoadPoint::AddIntersectionIfNeeded | 0x21aa60 | regalloc | `mov    esi,ecx` / `mov    ebx,ecx` | 2026-12-25 |
| TKernelInterface.dll | TWStringPool::Dump | 0x22cf0 | regalloc | `mov    dword ptr [esp+0x18],eax` / `mov    dword ptr [esp+0x1c],ecx` | 2026-12-25 |
| TTerrainInterface.dll | TTerrainSection::SectionFrustumCheck | 0x7020 | regalloc | `push   ebx` / `push   ebp` | 2026-12-25 |
| TTerrainInterface.dll | TTerrainSection::CreateDecalSection | 0x71e0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-25 |
| SimJP.exe | AUnitHelicopterCommon::Deserialise | 0xd1ed0 | regalloc | `mov    ebp,ecx` / `mov    ebx,ecx` | 2026-12-25 |
| SimJP.exe | AModel::dtor | 0x69ef0 | regalloc | `lea    edx,[ebx+0x24]` / `lea    eax,[ebx+0x24]` | 2026-12-25 |
| SimJP.exe | AVisRideComponent::GetGUIBuildingStatus | 0xfba10 | regalloc | `push   esi` / `push   ebp` | 2026-12-25 |
| SimJP.exe | AModelRepos::UnloadModel | 0x258360 | regalloc | `mov    ebx,ecx` / `mov    edi,ecx` | 2026-12-25 |
| TRenderD3DInterface.dll | TRenderD3DInterface::Create | 0x8670 | regalloc | `push   ebp` / `push   edi` | 2026-12-25 |
| SimJP.exe | AModelRepos::LoadModel | 0x258140 | regalloc | `mov    ecx,dword ptr [esi+0x28]` / `mov    edx,dword ptr [esi+0x28]` | 2026-12-25 |
| SimJP.exe | ATerrainSelection::dtor | 0x121ae0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-25 |
| SimJP.exe | AActiveUnit::IsFacingOppositeTargetsFacing | 0xadfe0 | regalloc | `push   ebp` / `push   edi` | 2026-12-25 |
| SimJP.exe | AGatePlacementState::dtor | 0x13b7d0 | regalloc | `xor    edx,edx` / `xor    eax,eax` | 2026-12-25 |
| SimJP.exe | ADinoInfo::ctor | 0x1fd2b0 | regalloc | `push   esi` / `push   ebp` | 2026-12-25 |
| SimJP.exe | ASimJPTerrainPreview::AddBirds | 0x8cc20 | fp | `fld    dword ptr ds:0x2c` / `fld    dword ptr [esp]` | 2026-12-25 |
| SimJP.exe | ATacMapState::Get16BitColour | 0x1626d0 | regalloc | `push   esi` / `push   edi` | 2026-12-25 |
| SimJP.exe | AHeadOfficeGameEventDialog::SetupWinUIButtons | 0x1a85e0 | sched | `mov    ecx,dword ptr [edi+0x2c]` / `lea    ebx,[edi+0x80]` | 2026-12-25 |
| SimJP.exe | ATreeDistribution::GetVariable | 0x1d8340 | regalloc | `xor    edx,edx` / `xor    edi,edi` | 2026-12-25 |
| SimJP.exe | AModelRepos::UnloadAllModels | 0x2585a0 | regalloc | `mov    ebp,ecx` / `mov    edi,ecx` | 2026-12-25 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::SaveAsFullQuality | 0xa140 | regalloc | `mov    eax,0x1130` / `mov    eax,0x1140` | 2026-12-25 |
| TGuiInterface.dll | TGUIFrameComponent::CalculateDimensions | 0x29240 | regalloc | `movsx  edi,byte ptr [eax+0x10]` / `movsx  ebp,byte ptr [eax+0x10]` | 2026-12-25 |
| TKernelInterface.dll | TMemory::GetMemInfo | 0x1e070 | regalloc | `push   ebp` / `push   edi` | 2026-12-25 |
| TTerrainInterface.dll | TTerrainInterface::OnLostDevice | 0xbc80 | shrink-wrap | `sub    esp,0x10` / `push   ebx` | 2026-12-25 |
| TTerrainShaderD3D.dll | TTerrainShaderHAL::Create | 0x4760 | regalloc | `jmp    0x7c` / `jmp    0x79` | 2026-12-25 |
| SimJP.exe | AUnitBuilding::UnitExitBuilding | 0xc50b0 | sched | `movsx  edx,word ptr [eax+0x20]` / `mov    ecx,dword ptr [esi+0x10]` | 2026-12-26 |
| SimJP.exe | AVisSafariComponent::PurchaseJeep | 0xfceb0 | regalloc | `push   ebp` / `push   esi` | 2026-12-26 |
| SimJP.exe | ATurretComponent::Initialise | 0x106bc0 | regalloc | `push   esi` / `push   edi` | 2026-12-26 |
| SimJP.exe | ASky::dtor | 0x11f200 | regalloc | `push   ebx` / `push   ebp` | 2026-12-26 |
| SimJP.exe | AUnitDinosaurDialog::UpdateFields | 0x17cff0 | shrink-wrap | `push   ebx` / `sub    esp,0x14` | 2026-12-26 |
| TKernelInterface.dll | TQuaternion::SetFromEulerYX | 0x23fa0 | regalloc | `push   esi` / `push   ebp` | 2026-12-26 |
| Units.dll | AUnitBalloon::InsertOrders | 0xd780 | regalloc | `push   esi` / `push   edi` | 2026-12-26 |
| SimJP.exe | AEnvironmentManager::dtor | 0x1c5d30 | regalloc | `push   edi` / `push   esi` | 2026-12-26 |
| TSpriteShaderD3D.dll | TSpriteMaterialHAL::PreRender | 0x30a0 | regalloc | `mov    eax,dword ptr [ebp+0x30]` / `mov    ecx,dword ptr [edi+0x18]` | 2026-12-26 |
| TTerrainInterface.dll | TTerrainDecalSection::Invalidate | 0x3380 | regalloc | `mov    edx,dword ptr [ecx]` / `mov    eax,dword ptr [ecx]` | 2026-12-26 |
| Units.dll | AUnitWaypoint::OnCreate | 0x30580 | regalloc | `push   esi` / `push   ebp` | 2026-12-26 |
| SimJP.exe | AAvoidBeaconComponent::RefreshUnitCache | 0xed570 | regalloc | `mov    ebp,dword ptr ds:0x0` / `mov    esi,dword ptr ds:0x8c50ac` | 2026-12-26 |
| SimJP.exe | APhotoAlbum::HasTakenPhotoOfDinosaurType | 0x1bd2b0 | regalloc | `lea    ebx,[esi+0xc]` / `lea    ebp,[esi+0xc]` | 2026-12-26 |
| SimJP.exe | AParkEventSystem::RemoveEvent | 0x204f80 | regalloc | `lea    edx,[eax+0x14]` / `lea    edi,[eax+0x14]` | 2026-12-26 |
| SimJP.exe | ASafariNetwork::GetSafariPoint | 0x21d5a0 | regalloc | `push   esi` / `push   ebx` | 2026-12-26 |
| SimJP.exe | ASafariPoint::PlayLinkedAnimations | 0x21f160 | regalloc | `lea    eax,[ebx+0x20]` / `lea    edx,[ebx+0x20]` | 2026-12-26 |
| SimJP.exe | ANeuralNet::Compute | 0x2652c0 | shrink-wrap | `sub    esp,0x20` / `push   ebx` | 2026-12-26 |
| TGuiInterface.dll | TGUIWindow::SerialiseFocusMap | 0x23940 | regalloc | `mov    ebx,ecx` / `mov    edi,ecx` | 2026-12-26 |
| TGuiInterface.dll | TGUIWindow::serialise_stateslaves_callback | 0x23e60 | regalloc | `mov    ebp,dword ptr [eax+0x4]` / `mov    esi,dword ptr [eax+0x4]` | 2026-12-26 |
| TGuiInterface.dll | TGUITextureAnimationBlock::Save | 0x2d2f0 | sched | `mov    eax,dword ptr [ebx+0x30]` / `lea    ecx,[edi+0x4]` | 2026-12-26 |
| TKernelInterface.dll | TISOFileSystem::GetSubISOFile | 0x132a0 | regalloc | `xor    ebx,ebx` / `xor    ebp,ebp` | 2026-12-26 |
| TRenderD3DInterface.dll | TRenderContextD3D::ComputeOrthographicProjection | 0x6e80 | regalloc | `fld    dword ptr [ecx+0x20]` / `fld    dword ptr [ecx+0x38]` | 2026-12-26 |
| PGUICore.dll | PGUIMenuTree::FlushOldDialogs | 0x116b0 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| SimJP.exe | ASaveData::dtor | 0x7dbf0 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| SimJP.exe | ADirectivesList::dtor | 0x8f5c0 | regalloc | `lea    edx,[ebx+0x14]` / `lea    eax,[ebx+0x14]` | 2026-12-26 |
| SimJP.exe | AUIDMap::dtor | 0x99380 | shrink-wrap | `push   ebx` / `mov    ebp,ecx` | 2026-12-26 |
| SimJP.exe | AUnitFactory::dtor | 0x9c0a0 | shrink-wrap | `sub    esp,0xc` / `push   edi` | 2026-12-26 |
| SimJP.exe | AUnitHash::dtor | 0x9cb70 | regalloc | `mov    ebp,eax` / `mov    edi,eax` | 2026-12-26 |
| SimJP.exe | AUnitManager::dtor | 0x9f230 | shrink-wrap | `mov    ebp,ecx` / `push   ebx` | 2026-12-26 |
| SimJP.exe | AUnitManager::DestroyAllUnits | 0xa1390 | regalloc | `mov    ebx,ecx` / `mov    esi,ecx` | 2026-12-26 |
| SimJP.exe | AUnitTerritory::dtor | 0xa4a20 | regalloc | `push   ebx` / `push   ebp` | 2026-12-26 |
| SimJP.exe | ABuildingExit::dtor | 0xe2db0 | shrink-wrap | `sub    esp,0xc` / `push   esi` | 2026-12-26 |
| SimJP.exe | AVisBalloonComponent::dtor | 0xf5350 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| SimJP.exe | AMinimap::Refresh | 0x11cdc0 | regalloc | `mov    ebp,dword ptr [esp+0x4c]` / `mov    edx,dword ptr [esp+0x4c]` | 2026-12-26 |
| SimJP.exe | AMiniRgrAttackState::ProcessInput_UserDriveVehicle | 0x14e6b0 | regalloc | `test   ebx,ebx` / `test   ebp,ebp` | 2026-12-26 |
| SimJP.exe | APathLayingState::dtor | 0x1586b0 | regalloc | `mov    edx,dword ptr [ebx+0xc0]` / `mov    ecx,dword ptr [ebx+0xc0]` | 2026-12-26 |
| SimJP.exe | APhotoAlbum::dtor | 0x1bcef0 | regalloc | `push   ebx` / `push   ebp` | 2026-12-26 |
| SimJP.exe | AParkInfo::dtor | 0x1c7b70 | regalloc | `mov    edx,ebx` / `mov    eax,ebx` | 2026-12-26 |
| SimJP.exe | AParkEventSystem::dtor | 0x203c80 | shrink-wrap | `sub    esp,0x8` / `push   ebx` | 2026-12-26 |
| SimJP.exe | ARoadPoint::DestroyAllAddonModels | 0x21b6f0 | shrink-wrap | `sub    esp,0xc` / `push   ebx` | 2026-12-26 |
| SimJP.exe | ARoadSegment::dtor | 0x21ba00 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| SimJP.exe | ASafariNetwork::dtor | 0x21c310 | regalloc | `push   esi` / `push   edi` | 2026-12-26 |
| SimJP.exe | ABlockPath::dtor | 0x2260d0 | regalloc | `mov    ebx,ecx` / `mov    eax,ecx` | 2026-12-26 |
| SimJP.exe | ASafariPath::dtor | 0x228a00 | regalloc | `mov    edx,ecx` / `mov    eax,ecx` | 2026-12-26 |
| SimJP.exe | ASteerInteractionManager::dtor | 0x24a240 | regalloc | `push   ebx` / `push   ebp` | 2026-12-26 |
| SimJP.exe | AAnimatableObjectCreateData::dtor | 0x250c70 | regalloc | `lea    eax,[ebx+0x24]` / `lea    edx,[ebx+0x24]` | 2026-12-26 |
| SimJP.exe | AAnimatableObject::dtor | 0x250eb0 | regalloc | `lea    eax,[ebx+0x6c]` / `lea    edx,[ebx+0x6c]` | 2026-12-26 |
| SimJP.exe | AAnimationState::dtor | 0x255ea0 | sched | `mov    edx,ecx` / `mov    dword ptr [ecx],0xd440e0` | 2026-12-26 |
| SimJP.exe | AFSM::dtor | 0x25d6f0 | regalloc | `push   esi` / `push   edi` | 2026-12-26 |
| SimJP.exe | AFSMParser::ParseAction | 0x25e2c0 | regalloc | `mov    edx,dword ptr [ebx+0x2144]` / `mov    ecx,dword ptr [ebx+0x2144]` | 2026-12-26 |
| SimJP.exe | AMissionFSMTransition::dtor | 0x2a2340 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| SimJP.exe | AMissionFSM::dtor | 0x2a6530 | regalloc | `push   esi` / `push   edi` | 2026-12-26 |
| SimJP.exe | ATriggerManager::dtor | 0x2ad010 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| TGuiInterface.dll | TGUIStyleRootComponent::dtor | 0x6820 | shrink-wrap | `sub    esp,0xc` / `push   ebx` | 2026-12-26 |
| TGuiInterface.dll | TGUIFormattedText::dtor | 0xa820 | shrink-wrap | `sub    esp,0xc` / `push   ebx` | 2026-12-26 |
| TGuiInterface.dll | TGUIInterface::DeleteAllTopLevelInstances | 0x11050 | sched | `lea    edx,[ecx+0x30]` / `mov    edx,ecx` | 2026-12-26 |
| TGuiInterface.dll | TGUIWidget::dtor | 0x1cb00 | regalloc | `lea    ebx,[ebp+0x58]` / `lea    edx,[ebp+0x58]` | 2026-12-26 |
| TKernelInterface.dll | TMath::ApproxPow | 0xe5f0 | regalloc | `push   edi` / `push   esi` | 2026-12-26 |
| TKernelInterface.dll | TKernelInterface::dtor | 0x14b40 | regalloc | `push   ebx` / `push   esi` | 2026-12-26 |
| TKernelInterface.dll | TMath::PushPointOutOfCapsule2D | 0x19d00 | sched | `mov    edx,dword ptr [ebp+0x4]` / `mov    dword ptr [esp+0x4],eax` | 2026-12-26 |
| TRenderD3DInterface.dll | TOrderTable::dtor | 0x5d50 | regalloc | `push   esi` / `push   edi` | 2026-12-26 |
| TTerrainInterface.dll | THeightField::LockBuffer | 0x1870 | regalloc | `inc    ebx` / `inc    ebp` | 2026-12-26 |
| TTerrainInterface.dll | TTerrainDecalSection::NoTesselate | 0x4540 | sched | `shl    edi,0x4` / `movzx  esi,byte ptr [edx+0x33]` | 2026-12-26 |
| SimJP.exe | AWallLayingState::dtor | 0x16c480 | regalloc | `mov    eax,dword ptr [esi+0x11c]` / `mov    ecx,dword ptr [esi+0x11c]` | 2026-12-26 |
| SimJP.exe | AVisSafariComponent::SetInitialJeepOrientation | 0xfcbf0 | regalloc | `push   ebp` / `push   edi` | 2026-12-27 |
| SimJP.exe | AFossilHuntGround::AssignOptionalDinosaur | 0x193450 | sched | `lea    eax,[esi+0x44]` / `mov    ebx,dword ptr [esp+0x40]` | 2026-12-27 |
| SimJP.exe | AWeatherManager::GetWindMagAtPos | 0x1f4b90 | fp | `fld    dword ptr [esp+0x8]` / `fadd   st,st(0)` | 2026-12-27 |
| SimJP.exe | ADinoList::ExpandDinoMask | 0x1ff7d0 | regalloc | `test   edi,ebp` / `test   ebp,edi` | 2026-12-27 |
| SimJPTerrain.dll | ASimJPHeightField::MultipleBuffersGetData | 0x86d0 | regalloc | `mov    esi,ecx` / `mov    edi,ecx` | 2026-12-27 |
| SimJP.exe | AAttachmentObject::AttachObject | 0x8ed60 | regalloc | `push   esi` / `push   edi` | 2026-12-28 |
| SimJP.exe | AGUIMenu::ResolveUnits | 0x277420 | regalloc | `mov    ebx,dword ptr [esp+0x20]` / `mov    edx,dword ptr [esp+0x20]` | 2026-12-28 |
| SimJP.exe | AGUIMenu::RefreshHints | 0x277550 | regalloc | `mov    ebx,dword ptr [esp+0x18]` / `mov    edx,dword ptr [esp+0x18]` | 2026-12-28 |
| TTerrainInterface.dll | TTerrainDecal::ctor | 0x23b0 | fp | `fxch   st(3)` / `fld    st(3)` | 2026-12-28 |
| SimJP.exe | ACheatActivator::IsMatchCheatCode | 0x659f0 | shrink-wrap | `push   ebx` / `sub    esp,0x28` | 2026-12-29 |
| SimJP.exe | ATreeManager::GetNextType1PointInRegion | 0x1dae00 | regalloc | `mov    edx,dword ptr [esp+0x28]` / `mov    ecx,dword ptr [esp+0x28]` | 2026-12-29 |
| SimJP.exe | AVisitorAllTypes::LoadAttachmentDataSection | 0x2826a0 | regalloc | `mov    edi,dword ptr [esp+0x20]` / `mov    edx,dword ptr [esp+0x20]` | 2026-12-29 |
| PGUICore.dll | PGUIMenuDialog::UpdateMenu | 0xef40 | regalloc | `push   ebp` / `push   edi` | 2026-12-30 |
| PGUICore.dll | PGUIMenuTree::UpdateMenu | 0x105f0 | regalloc | `push   ebp` / `push   esi` | 2026-12-30 |
| PGUIRenderer.dll | PGUITRDisplayContext::Imp_DrawTextureSection | 0x3790 | sched | `mov    eax,dword ptr [ebx+0x20c]` / `mov    eax,dword ptr [edx]` | 2026-12-30 |
| SimJP.exe | ALoadSaveState::FillGameList | 0x13ed20 | sched | `xor    edx,edx` / `mov    eax,0x8b5cd0` | 2026-12-30 |
| SimJP.exe | ALoadSaveStateWin::DeleteGame | 0x140710 | regalloc | `push   esi` / `push   edi` | 2026-12-30 |
| SimJP.exe | ATacMapState::ctor | 0x15f110 | regalloc | `xor    al,al` / `xor    cl,cl` | 2026-12-30 |
| SimJP.exe | AWindowsControlsOptionsDialog::OnAcceptButtonAction | 0x17db70 | regalloc | `mov    ebp,dword ptr [esp+0x48]` / `mov    ebx,dword ptr [esp+0x48]` | 2026-12-30 |
| SimJP.exe | AParticleSystem::SetDetail | 0x2d1b40 | sched | `mov    dword ptr ds:0x38,ebp` / `mov    ds:0x8ae1bc,eax` | 2026-12-30 |
| TGuiInterface.dll | TGUIDeserialisable::Deserialise | 0x8c50 | regalloc | `mov    esi,ecx` / `mov    ebx,ecx` | 2026-12-30 |
| TKernelInterface.dll | TISOFileSystem::ctor | 0x12f20 | regalloc | `mov    eax,dword ptr [esp+0x30]` / `mov    edx,dword ptr [esp+0x30]` | 2026-12-30 |
| TKernelInterface.dll | TMemory::Free | 0x1dec0 | regalloc | `mov    ebp,dword ptr [esp+0x28]` / `mov    edi,dword ptr [esp+0x28]` | 2026-12-30 |
| TKernelInterface.dll | TMemory::MemRecurseR | 0x1e990 | regalloc | `mov    ebp,dword ptr [esp+0x38]` / `mov    edi,dword ptr [esp+0x38]` | 2026-12-30 |
| TRenderD3DInterface.dll | TRenderD3DInterface::IsCapableColourCorrection | 0x8dc0 | regalloc | `push   esi` / `push   ebp` | 2026-12-30 |
| TRenderInterface.dll | TSkeleton::GetBoneTransformLocal | 0x6460 | regalloc | `mov    eax,dword ptr [ebx+0x38]` / `mov    ecx,dword ptr [ebx+0x38]` | 2026-12-30 |
| TSpriteShaderD3D.dll | TSpriteShaderHAL::Render | 0x2a30 | regalloc | `mov    edi,ecx` / `mov    esi,ecx` | 2026-12-30 |
| TSysShaderD3D.dll | TSysShaderHAL::Render | 0x22d0 | sched | `mov    edx,dword ptr [ebp+0x0]` / `mov    eax,dword ptr [ebx+0x54]` | 2026-12-30 |
| TTerrainInterface.dll | TTerrainSection::ComputeLOD | 0x7470 | regalloc | `push   edi` / `push   esi` | 2026-12-30 |
| Units.dll | AUnitBalloon::ctor | 0xd980 | regalloc | `push   edi` / `push   ebp` | 2026-12-30 |
| Units.dll | AUnitVisitorDialog::RefreshDinoList | 0x2da60 | sched | `mov    eax,0xffffffff` / `mov    edx,dword ptr [esp+0x8]` | 2026-12-30 |
| PGUIRenderer.dll | PGUITRTextureFactory::InsertColour | 0x76b0 | sched | `add    ecx,0x4` / `inc    edx` | 2026-12-30 |
| PGUIRenderer.dll | TextureSet::Add | 0x7930 | sched | `movsx  eax,si` / `mov    edx,dword ptr [ebp+0x10]` | 2026-12-30 |
| TKernelInterface.dll | TLocale::Dump | 0x16e40 | regalloc | `mov    dword ptr [esp+0x30],ecx` / `mov    dword ptr [esp+0x34],edx` | 2026-12-30 |
| TKernelInterface.dll | TMath::GetAxisChangeLimit3D | 0x1a570 | sched | `push   edi` / `fld    dword ptr ds:0x10045bf8` | 2026-12-30 |
| TKernelInterface.dll | TQuaternion::Slerp | 0x23970 | regalloc | `push   esi` / `push   edi` | 2026-12-30 |
| Units.dll | AUnitTornado::ctor | 0x25df0 | sched | `mov    dword ptr [ebx+0x274],ecx` / `mov    edi,dword ptr ds:0x10033d7c` | 2026-12-30 |
| Units.dll | AUnitWaypoint::Imp_UpdateAesthetics | 0x305d0 | regalloc | `push   ebp` / `push   esi` | 2026-12-30 |
| TTerrainInterface.dll | TTerrainInterface::ctor | 0x7fc0 | regalloc | `lea    ecx,[ebp+0x7c]` / `lea    edi,[ebp+0x58]` | 2026-12-30 |
| SimJP.exe | AVisViewingComponent::Initialise | 0xffc40 | regalloc | `mov    ebp,dword ptr [esp+0x38]` / `mov    edi,dword ptr [esp+0x38]` | 2026-12-30 |
| SimJP.exe | AMiniSafariState::SetState_Shoot | 0x1558e0 | fp | `fmul   dword ptr ds:0x18` / `fdiv   dword ptr ds:0xd19810` | 2026-12-30 |
| SimJP.exe | AInteriorPath::GetPathEndPosition | 0x2234d0 | regalloc | `mov    ebp,ecx` / `mov    esi,ecx` | 2026-12-30 |
| TKernelInterface.dll | TQuaternion::SetVectorDirection | 0x23ce0 | sched | `mov    dword ptr [edi],edx` / `mov    dword ptr [edi+0x8],edx` | 2026-12-30 |
| SimJP.exe | AFrontEndNewGameState::ProcessCommand | 0x87ce0 | regalloc | `jmp    0x180` / `jmp    0x182` | 2026-12-30 |
| SimJP.exe | AFloatHudElement::dtor | 0x1abdd0 | regalloc | `push   edi` / `push   esi` | 2026-12-30 |
| SimJP.exe | ATreeDistribution::SwapType2Tree | 0x1d8a50 | regalloc | `push   edi` / `push   esi` | 2026-12-30 |
| SimJP.exe | AWallManager::RenderModel | 0x1edb80 | sched | `mov    edx,dword ptr [edi]` / `mov    eax,ds:0x850464` | 2026-12-30 |
| SimJP.exe | AMission::UnitSelected | 0x297310 | regalloc | `push   edi` / `push   esi` | 2026-12-30 |
| PGUIRenderer.dll | PGUITRDisplayContext::DrawLabel | 0x1c30 | regalloc | `movzx  ecx,word ptr [ebp+0x18]` / `movzx  edi,word ptr [ebp+0x18]` | 2026-12-30 |
| PGUIRenderer.dll | PGUITRDisplayContext::DrawLabel | 0x1ec0 | regalloc | `movzx  ecx,word ptr [esi+0x18]` / `movzx  edi,word ptr [esi+0x18]` | 2026-12-30 |
| SimJP.exe | AArtifactPlacementState::OnActivate | 0x129590 | regalloc | `push   ebx` / `push   esi` | 2026-12-30 |
| SimJP.exe | AResearchDialog::dtor | 0x1776e0 | sched | `lea    eax,[ebx+0xac]` / `mov    ecx,dword ptr [ebx+0xac]` | 2026-12-30 |
| SimJP.exe | ADNAManager::ctor | 0x2007a0 | sched | `mov    edi,dword ptr ds:0x0` / `mov    dword ptr [ebp+0xa70],eax` | 2026-12-30 |
| SimJP.exe | ARoadNetwork::ProcessUnknowns | 0x217f80 | regalloc | `mov    ebp,ecx` / `mov    ebx,ecx` | 2026-12-30 |
| SimJP.exe | AVisitorInterface::ChangeThought | 0x289c20 | sched | `test   ecx,ecx` / `mov    byte ptr [ebp+0x7c],bl` | 2026-12-30 |
| SimJP.exe | AParticleSystem::LoadTexture | 0x2d25e0 | sched | `movzx  ebx,word ptr [esp+0x1c]` / `mov    edx,dword ptr [esp+0x20]` | 2026-12-30 |
| PGUICore.dll | PGUIMenuBar::UpdateMenu | 0xd7d0 | regalloc | `lea    ecx,[ebx+0x48]` / `lea    edx,[ebx+0x48]` | 2026-12-30 |
| PGUICore.dll | PGUIMenuDialog::SetSelectedItem | 0xe9b0 | shrink-wrap | `push   ebx` / `sub    esp,0x8` | 2026-12-30 |
| SimJP.exe | AActualStaffController::CanJumpToStaff | 0xe7f40 | regalloc | `xor    edx,edx` / `xor    eax,eax` | 2026-12-30 |
| SimJP.exe | ADemolishState::DestroySelection | 0x1316e0 | regalloc | `mov    ebp,dword ptr ds:0x0` / `mov    edx,dword ptr ds:0x850030` | 2026-12-30 |
| SimJP.exe | APathLayingState::DestroyAllPathDecals | 0x158860 | regalloc | `mov    edx,dword ptr ds:0x0` / `mov    ecx,dword ptr ds:0x85006c` | 2026-12-30 |
| SimJP.exe | AWeatherManager::LoadAmbientAndDiffuse | 0x1f4610 | regalloc | `push   esi` / `push   edi` | 2026-12-30 |
| SimJP.exe | ABuildingSteer::PostDeserialiseLink | 0x22ebb0 | regalloc | `push   edi` / `push   esi` | 2026-12-30 |
| TGuiInterface.dll | TGUIWidget::FindCommonAncestor | 0x1ef10 | regalloc | `mov    ebx,dword ptr [esp+0x10]` / `mov    eax,dword ptr [esp+0x10]` | 2026-12-30 |
| SimJP.exe | AFlock::Serialise | 0x90c50 | regalloc | `mov    eax,dword ptr [esp]` / `mov    edx,dword ptr [esp]` | 2026-12-30 |
| SimJP.exe | AActiveUnit::CanNuzzleTarget | 0xb40e0 | regalloc | `push   esi` / `push   edi` | 2026-12-30 |
| SimJP.exe | AVisFoodData::dtor | 0xf9d80 | shrink-wrap | `push   ebx` / `mov    eax,ecx` | 2026-12-30 |
| SimJP.exe | AVisRideComponent::Deserialise | 0xfaae0 | shrink-wrap | `mov    dword ptr [esp],0x0` / `push   esi` | 2026-12-30 |
| SimJP.exe | AVisSafariComponent::IsPathAllowed | 0xfc810 | regalloc | `push   esi` / `push   edi` | 2026-12-30 |
| SimJP.exe | AVisViewingComponent::RemoveUserFromList | 0x1005c0 | regalloc | `mov    esi,ecx` / `mov    edi,ecx` | 2026-12-30 |
| SimJP.exe | AMiniRgrAttackState::GetNextMode | 0x151540 | sched | `mov    edi,dword ptr [ecx+0x790]` / `xor    edi,edi` | 2026-12-30 |
| SimJP.exe | AEnvironmentManager::ctor | 0x1c5cb0 | regalloc | `push   ebx` / `push   edi` | 2026-12-30 |
| SimJP.exe | ARoadNetwork::GetRoadPoint | 0x216890 | regalloc | `mov    esi,ecx` / `mov    ebx,ecx` | 2026-12-30 |
| SimJP.exe | AInteriorPath::RotateVectorForBuildingFacing | 0x223b80 | regalloc | `push   ebp` / `push   ebx` | 2026-12-30 |
| SimJP.exe | AMission::IsSpeciesInSet | 0x29e880 | sched | `call   dword ptr ds:0x0` / `xor    esi,esi` | 2026-12-30 |
| TGuiInterface.dll | TGUIWidgetInfo::GetStateExpression | 0x1b1b0 | regalloc | `test   ebx,ebp` / `test   ebp,ebx` | 2026-12-30 |
| TGuiInterface.dll | TGUIWidget::OrderChildSetPosition | 0x1e2a0 | regalloc | `push   esi` / `push   ebp` | 2026-12-30 |
| Units.dll | AUnitHatcheryDialog::UpdateFields | 0x18ec0 | sched | `add    esp,0xfffffff8` / `mov    eax,dword ptr [eax]` | 2026-12-30 |
| SimJP.exe | ATreeManager::RemoveTrees | 0x1db470 | regalloc | `mov    esi,dword ptr [esp+0x28]` / `mov    ecx,dword ptr [esp+0x4]` | 2026-12-30 |
| SimJP.exe | AMiniGameController::CreateMiniGame | 0x2912c0 | regalloc | `mov    esi,ecx` / `mov    ebp,ecx` | 2026-12-30 |
| TGuiInterface.dll | TGUIFont::AddGlyph | 0xc410 | regalloc | `push   esi` / `push   ebp` | 2026-12-30 |
| TGuiInterface.dll | TGUIFont::BreakStringEuropean | 0xccf0 | sched | `mov    edi,dword ptr [ecx+0x48]` / `xor    ebx,ebx` | 2026-12-30 |
| TGuiInterface.dll | TGUIFont::IsCharacterDefined | 0xe130 | regalloc | `push   esi` / `push   ebp` | 2026-12-30 |
| TGuiInterface.dll | TGUIFont::GetGlyph | 0xe180 | sched | `mov    eax,ecx` / `movzx  ebp,word ptr [esp+0x10]` | 2026-12-30 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::CreateEntireIsland | 0xa820 | regalloc | `push   edi` / `push   ebx` | 2026-12-30 |
| SimJPTerrain.dll | ASimJPHeightFieldGeneration::AverageWithoutEdgeCase | 0xd2b0 | regalloc | `mov    eax,0x0` / `mov    esi,0x100244d0` | 2026-12-30 |
| TTerrainInterface.dll | TTerrainDecalSection::Tesselate | 0x3fb0 | sched | `shl    ebp,0x4` / `movzx  ebx,byte ptr [edi+0x33]` | 2026-12-30 |
| SimJP.exe | AMiniGameState::dtor | 0x1447d0 | regalloc | `mov    edi,ecx` / `mov    ebx,ecx` | 2026-12-30 |
| SimJP.exe | AMiniGameState::AddValidTargetsToRadar | 0x145ec0 | sched | `mov    eax,dword ptr [esi+0x28]` / `lea    ecx,[ebx+0x3ac]` | 2026-12-30 |
| SimJP.exe | ADinoBehaviourLOD::UpdateDefecate | 0x25d190 | regalloc | `push   esi` / `push   edi` | 2026-12-31 |
| SimJP.exe | ADinoBehaviourLOD::UpdateExhaustion | 0x25d1e0 | fp | `fmul   dword ptr ds:0x4c` / `fld    dword ptr ds:0xd45918` | 2026-12-31 |
