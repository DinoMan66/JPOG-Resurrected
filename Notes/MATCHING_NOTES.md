# JPOG / Toshi matching notes

## Target
- Installed game files (NOT the `Setup\` folder - that is an older, Jan-14-2003 build set).
- 18 code files link-dated 2003-02-07 (engine DLLs + `SimJP.exe`); third-party: binkw32, fmod, libmmd.
- Source paths live inside each DLL's compiler banner (see `JPOG_source_files_installed.txt`), e.g.
  `Z:\Toshi\Source\TApplication\TApplication.cpp`, `Z:\Toshi\Projects\<Name>\Win\Final\<Name>.pdb`.

## Toolchain (verified: TApplication.dll 20/20 matching)
- Intel C++ 5.0.1 build 010525Z (game was built with 020125Z - no visible difference so far) + Visual C++ 6.0.
- Flags: `-Qvc6 -nologo -Gz -MD -W3 -vmg -vmm -Zi -O2 -D TOSHI_SKU_WINDOWS -D WIN32 -D _WINDOWS
  -D _UNICODE -D TOSHI_FINAL -D NDEBUG -D USER_JPBUILD` (per-DLL differences are listed in the build notes).
- Workflow: write C++ on the PC -> `tools\build.bat` in the XP VM -> copy `results\*.txt` back ->
  `py tools\compare.py original\X.dll results\X.txt --map notes\X.map --tracker notes\function_tracker.csv`.

## Compiler habits learned
1. **Exported classes are `__declspec(dllexport)`.** Evidence: the DLL exports the vtable (`??_7...`) and every
   member. Effect on codegen: the compiler emits the *vector deleting destructor* (`??_E`) in vtable slot 0.
   Without it you get the scalar one (`??_G`), which will not match. The array operators / array new alone do not
   trigger it.
2. **`-Gz` => free functions are `__stdcall`** (`YG` in decorated names). `operator new/delete` stay `__cdecl`.
3. **Toshi-DLL imports are `dllimport`** (`call dword ptr [__imp_...]`). Declare imported members with
   `__declspec(dllimport)` (macro `TOSHI_API`), either per member or per class.
4. **Boolean tests are written `x == true`** (`cmp al,1` in the binary), and "return" shapes follow
   `if (!x) return false; return true;`.
5. **By-value class parameters are destroyed by the callee** (`ret 8` + destructor call inside the function).
6. **Inlined smart-pointer code re-checks null after storing** (extra `je` right after the store). Reproduced by
   `if (m_p) m_p->m_refCount++;` inside the "if (o.m_p)" branch.
7. **Replacement `operator new/delete` are defined per DLL** (non-exported): `tmalloc(size, 0, -1)` / `tfree(p)`.
   Define them before first use so the constructor and Create() inline the call.
8. Loops and branch targets are 16-byte aligned with multi-byte NOPs (`lea esi,[esi+0]`) - automatic.

## Tooling pitfalls we hit
- A stray `X.h` next to `X.cpp` silently overrides `include\X.h` (quoted includes search the .cpp's folder first).
- `dumpbin /disasm` shows no symbol for calls inside the same object -> `compare.py` detects `E8` calls by opcode.
- Copying a folder into a folder with the same name creates `Tools\tools\...`; keep the layout flat.

## More habits (TInputInterface / TInputDXInterface, Oct 2026)
9. **Small virtuals are inline in the class body** (e.g. `Flush() { return true; }`,
   `IsForceFeedbackDevice() { return false; }`, `SetVibration(...) {}`). Evidence: a derived class in
   ANOTHER DLL has its own local (non-exported) copy in its vtable instead of an import thunk.
10. **Hidden loads through `const int&`**: `TMath::Max/Min` take and return `const T&`; with a named
    static const the binary compares against memory (`cmp eax,[STICK_DEADZONE]`) while plain
    arithmetic with the same constant is folded. Static consts must be DEFINED before use in the .cpp.
11. **Real 4-byte float stack temporaries**: binding a call result to `const float&` gives `fstp dword`;
    plain `float x = f();` gives an 8-byte spill (`fstp qword`). Stack slots follow declaration order.
12. **switch statements**: case bodies come out in REVERSE source order (ascending source -> descending code).
    `tools/switchgen.py DLL RVA --order value` rebuilds `case K: return C;` switches from the jump table.
13. **Loop tests through inline bool helpers** (e.g. `DeviceList::IsValid(d)`) produce `setne/test` pre-tests;
    the same comparison written inline does not.
14. Ternaries matter: `return (f < -0.5f) ? -1 : ((f > 0.5f) ? 1 : 0);` differs from if/return chains;
    `(x == true) ? 0 : 1` gives `cmp al,1 / je` where `(x != true)` gives `setne`.
15. Out-of-range "if" bodies: ICC lays out `if (FAILED) {...}` vs `if (SUCCEEDED) {...}` differently; when
    the success path is the fall-through, write it first.
16. Unresolved (register allocation): TArray iterator loops (StartRepeat/StopRepeat/Latch/Unlatch/IsLatched,
    ProcessRepeats, SetCapacity) keep the iterator in memory with write-through in the original. Many
    variants tried (operator forms, copy ctors, named returns) without success - revisit later.

## Build automation (current)
- `Src\<Dll>\*.cpp` per DLL, shared `Src\include`. Results are `Results\<Dll>.<file>.txt/.rel` plus one
  bundle `Results\ALL.txt` (`tools/unbundle.py` splits it). `compare.py` reads exact relocations from `.rel`.
- One-shot experiments: `Src\<Dll>\VarX_<file>.cpp` = `#define VAR_X` + `#include "<file>.cpp"`; deleted by
  the build after compiling. Score them with `tools/varcmp.py DLL MAP "res/*.txt" names...`.
- `Tools\queue\cmd.bat` (optional) is run once inside the VM before compiling; output in `Results\cmd.txt`.

## PPropertyParser findings (rounds 13-18, 2026-10-17)
17. **Exported static pointer members are declared `static const T* X;` (no second const)**. ICC then mangles
    them `2PBV...@B` exactly like the original and loads them from memory at each use. With `const T* const`
    it mangles `2QBV...@B` and constant-folds the address (`push offset`), which never matches.
18. **Pooled-string copy constructors clear first**: `m_p = 0; if (o.m_p) { m_p = o.m_p; if (m_p) ++count; }`
    (the if/else form gives a different block order).
19. **Intrusive reference counts of TObject-derived classes live in a second base class** (`TRefCountBase`,
    ctor stores 0 before the vtable), like TInputInterface's +4 base. Members declared before an embedded
    list must be set in the mem-initializer list to be stored before the list's own constructor runs.
20. Ternary vs `if` inside tiny inline accessors (GetCString) made no difference - the block order there
    comes from somewhere else (still open).

21. **Toshi's pooled/localised string destructors and assignments are NOT inline functions.** The
    original calls a local out-of-line copy of ~TPCString in every translation unit (0x1bf0 in
    PProperties, 0x3190 in PPropertyName, 0x5820 in PPropertyReader, 0x76f0 in PPropertyValue), plus
    local copies of TPCString/TPWString/TLString operator= and the TPWString/TLString destructors in
    the PPropertyName, PPropertyReader and PPropertyValue units. Nothing made ICC stop inlining an
    `inline` function (tried: explicit/qualified dtor calls, late definitions after the callers,
    dllimport class, `__inline`, different body shapes). Defining the function out-of-class WITHOUT
    `inline` does it (round 25: Error/Warning/SkipBlock/ParseError dtor matched at once, 136 -> 167
    after round 26). The assignments are inlined in the PProperties/PPropertyBlock units (SetName,
    SetComment...) but not in the other three, so those three .cpp files define
    TOSHI_STRING_ASSIGN_NOT_INLINED before their includes. Caveat: plain definitions in a header
    would collide when linking several objects; a linkable build needs per-file copies (to do).
22. Token types (TFileLexer::TokenType) come from TFileLexerUTF16::tostring and PPropertyWriter::PutToken:
    0 EOF, 1 ';', 2 ':', 3 ',', 4 '.', 5 '*', 6 '$', 7 '[', 8 ']', 9 '{', 10 '}', 11 '(', 12 ')',
    13 '<', 14 '>', 15 '=', 0x10 IDENT, 0x11 STRING, 0x12 INTEGER, 0x13 UINTEGER, 0x14 FLOAT, 0x15 COMMENT.

## Infrastructure notes
- The device file bridge can serve a CACHED copy of a file that keeps the same name/size: always write a
  build request from a uniquely named local file (`queue/req_<round>.txt`) and judge Results by mtime,
  not by DONE.txt's content.
- Ghidra exports for every DLL are in the PC's `decompiled\` folder (Tools\export_all.bat).

## #23 Compiler build and original source layout (2026-10-17, round 39)
- Every shipped (`*_inst.dll`, 2003-02-07) DLL embeds the Intel compiler's per-object comment record:
  `Intel(R) C++ Compiler for 32-bit applications, Version 5.0.1 Build 020125Z : Z:\Toshi\Source\TRender\TAnimation.cpp : -Qvc6 -Qlocation,link,... -Qvc6 -Qlocation,link,... -nologo -Gz -MD -W3 -vmg -vmm -Zi -O2 -I Z:\Toshi -I Z:\Toshi\Include -D TOSHI_FINAL -D NDEBUG -D TOSHI_SKU_WINDOWS -D WIN32 -D _WINDOWS -D _UNICODE -D USER_JPBUILD -FoFinal/ -FdFinal/ -c`
  (PPropertyParser adds `-I Z:\Toshi\Plugins\Include -FD`).
- Our VM compiler is **5.0.1 Build 010525Z** (C:\ICC501). The game used **Build 020125Z**: same version, a later update. Flags are identical.
- Inlining differs (original never inlines one non-inline function into another: ~TKeyframeLibraryInstance->Destroy,
  TAnimation::GetSequencePtr->TSkeleton::GetSequence(int), TResource::IsValid->IsCreated, TResource::SetName->GetUId).
  No switch reproduces it (tried -Ob0/-Ob1, -Qip-, -Qip_no_inlining, -Qip_no_inlining -Ob1, #pragma auto_inline(off),
  header-inline definitions, -O1, -Os, -G5/-G6/-G7). -G6 = our default. Most likely a heuristic change between the builds.
- The non-`_inst` copies of some DLLs (e.g. TRenderInterface.dll, 2003-01-14) are a different build: `-D TOSHI_RELEASE
  -D USER_AHATT -D TOSHI_SKU_WINDOWSMFC` (ReleaseMFC). Always match against `_inst`.
- The records list the original source files. TRenderInterface (Z:\Toshi\Source\TRender\): TAnimation, TCameraObject, TDBase,
  TDImp, TDebugText, TEnvironment, TGFXFileInstanceObject, TGFXFileObject, TIndexFactoryResourceInterface,
  TIndexPoolResourceInterface, TJPShadowFudgeNode, TLightingNode, TMaterialLibrary, TModel, TRenderAdapter, TRenderCapture,
  TRenderContext, TRenderInterface, TResource, TResourceNameMap, TScene, TSceneObject, TSceneSysMesh, TShader, TTerrainObject,
  TTextureFactory, TTextureResource, TTransformObject, TVertexFactoryResourceInterface, TVertexPoolResourceInterface, TViewport (.cpp).
  Our Src\<Dll> files should use exactly these names.

## #24 TRenderInterface rules (rounds 33-38)
- Implicit copies: TVector*/TQuaternion/TMatrix44 have no user copy operators. Two adjacent 16-bit fields that the original
  copies as one dword are a union with a 32-bit member.
- TObject: class-level dllimport (the inline copy ctor reads TObject's vtable through the import table) and a private,
  undefined operator= (no TObject-derived class exports one).
- TNodeTree/TNodeList node constructors store the links first and the owner pointer last. TNodeTree::Insert writes
  `node->m_pPrev->m_pNext = node` (it reuses the value just stored).
- TResource::Parent: `tree = m_pTree; parent = m_pParent; if (parent == 0 || parent == tree->GetRoot()) parent = 0; return parent;`
- TQList::InsertTail links through the node, like InsertHead: `p->m_pPrev = m_oHead.m_pPrev; p->m_pPrev->m_pNext = p;`
  (the original keeps the old tail in a register; matched PutProperty x2 and PutPropertyUnique, round 85).
- PProperties::PutPropertyUnique(name, value, comment) is a full copy of PutProperty's body, not a call to it - so the
  TPCString overload calls it instead of PutProperty (that was the one wrong-target match).
- ICC's layout of `if (!p) return x;` vs `p ? a : b` does not follow the spelling: swapping/rewording did not change
  GetRequiredProperty, operator==(const char*) or TPCString::GetCString (round 85). "Condition inverted" here is
  most likely the compiler build (see #23) - don't spend attempts on swapping if/else bodies.
- Experiment chains (`#if defined(VAR_A)`, TML_POS, TKF_FORM) were resolved to their active branch on 2026-10-28;
  resolve any new chain with Tools\bake.py in the same session. Still open: TQLIST_FORM - TAnimation compiles
  TQList.h with form 3, PPropertyParser with form 0; one real header has one form.
- Iterators (TNodeList / TQList): operator== / operator!= take the iterator BY VALUE - with `const Iterator&` ICC
  keeps the temporaries in memory (an 8-byte frame the original does not have). Some loops also cache
  `Iterator end = list.End();` before the loop (GetMaterial, PProperties::GetProperty); the others build End()
  per comparison. Fixed 4 functions in round 88 with no regressions in the 9 files that use these lists.

## TKernelInterface (rounds 089-092, 2026-10-28)
- Src\TKernelInterface\flags.txt is EMPTY: the kernel is built without `-Qsfalign` (with it every function starts with
  `push ebx / mov ebx,esp / and esp,-16`). Round 089 was lost to this; its attempt counts were discarded, not committed.
- Kernel build uses the shared headers: each .cpp starts with `#define TOSHI_KERNEL_BUILD` and
  `#define TOSHI_API __declspec(dllexport)`. TOSHI_EXPORT (TVector.h) is `dllexport` only in that build, so a class
  marked with it also emits its inline members (TPlane, TAABox); in all other modules it is empty.
- TAABox is centre (+0x00) and half-extents (+0x0C), not min/max. TPlane::PlaneComparison returns -1 / 0 / 1
  (enumerator names are invented).
- Inline members that the original calls out-of-line (TVector3::Set(x,y,z) called by the (x,y,z) constructor) cannot be
  written in the .cpp while TVector.h defines them inline for the other DLLs; they are skipped for now.
- Float compares against a constant in memory (`fld dword [0x100441e4]`, value 0.0f or 1.0f) are not the literal: a
  literal 0.0f becomes fldz / a double constant. TAABox::ComparePlane, TVector3::Divide(float) and Normalise need that
  global float identified first.

## TKernelInterface (rounds 093-122)
- Kernel classes are `__declspec(dllexport)`; .cpp files define TOSHI_API (and often TOSHI_KERNEL_BUILD) before including
  headers. Mangling encodes access and calling convention, so header declarations must match exactly.
  Kernel-internal headers: TKernelMisc.h (TMath/TSystem/TBitArray/TRandom), TKernelContainers.h, TGenericLists.h,
  TKernelFiles.h, TKernelClass.h, TKernelSystem.h.
- Float constants: write the literal (`1.0f / s`, `== 0.0f`); it matches the original's memory-constant load.
  An exported constant (TMath::PI) must be defined in its own .cpp (TMathData.cpp) or the compiler folds it.
  Read other constants from the PE (section reader on Original\DLLS\TKernelInterface_inst.dll, base 0x10000000).
- Layouts: TFile vtable +0, filesystem +4 (TNullFile count +0xC; TMemFile buffer +8, cursor +0xC, size +0x10;
  TISOFile start +8, size +0xC, pos +0x10). TClass 0x28 bytes (name, create, createInPlace, init, deinit, parent +0x14,
  version +0x20, static-initialised +0x24). TCString/TWString: buffer +0, 24-bit length / 8-bit excess at +4.
- Oddity to review: TMath::LineVsLine2D(..., TVector2& hit) only matched as `bool found = LineVsLine2D(a,b,c,d,t);
  if (found == true) {...}`. Not a fakematch (no dummy values), but the `== true` is unusual.
- Tooling lesson: the first device commit after an edit sometimes wrote stale content; always compare sizes with a
  directory listing and recommit.
- Filed after 2/2 (regalloc/shrink-wrap/sched): TCString/TWString Copy, AllocBuffer, Format, Concat, FindReverse;
  TMatrix44 RotateX/Y/Z, TransformVector, RotateVector; TMath PointVsPlane2D/2DF/3D, LineVsLine2D(float&),
  ClosestPointOnLine2D; TVector2 operator/(float). Still DIFF at 2/2: TCString/TWString Truncate, TVector3::IsNormalised.
- Unwritten categories are listed in CLAUDE.md "Current state".

## TKernelInterface (rounds 123-178, second long session)
scoreall: 537 matched at session start, 849 at round 178 (594 not written yet, 117 open differences).
- TU-split rule: ICC inlines small same-TU callees. Where the original calls an out-of-line function, put the
  caller in a different .cpp from the callee. Splits: TCStringCtors.cpp, TMalloc.cpp, TMemoryProcess.cpp,
  TNodeListCalls.cpp, TNodeListIsEmpty.cpp. Not strictly order-dependent (DeleteAll still calls IsEmpty).
  Side effect: splitting the TCString ctors made TCString::operator+ (x3) filed at 2/2 and TCString::Mid HUMAN (4/2,
  frame 0x14 vs 0xc).
- Opposite case (TDList.cpp): the original has TNode unlink fully inlined; open-coding it in the member
  (TGenericPriList::RemoveTail/RemoveHead) matched. Same tried for TGenericDList::RemoveAll in round 178 (not reported MATCH).
- Stale commits: always restage and compare `wc -c` after a device commit; recommit on mismatch.
- Default TCString ctors must assign m_pBuffer=m_aNull; m_iStrLen=0; m_iExcess=0 explicitly (a Reset() call stays out of line).
  IsAllLowerCase/IsAllUpperCase return true for empty strings.
- TMemory::SetProcess: slotBits=(block->m_pSlot - GetMemManager().m_aSlots)<<27 first, then `| size | 1 | m_uGlobalFlags`.
  Deinitialise uses `if (m_bInitialised == true)`, a file-static s_pMutex (0x10043040) declared before s_pMemManager (0x10043044).
- TRandom layout: seed +0, count +4, results[16] +8, memory[16] +0x48, accumulator +0x88, last result +0x8c, counter +0x90 (0x94).
  REVIEW FLAG: Isaac/RandInit use ISAAC_IND/ISAAC_STEP/ISAAC_MIX statement macros; check against the readability rule on macros.
- TDebug::MSGLEVEL enum names are invented (default level 2). TDebug_Message(level,...) is DIFF 1/2 (original loads level first).
- TPile sizeof(int) quirk, TObject/TClass internals, libm precision-control-word wall, inline-asm FPU helpers (unwritable),
  Yield macro, friend-class list linking, virtual ~TFile: see earlier sections and COMPILER_LIMITED.md.
- Filed after 2/2: TFreeList ctor, MapSizeToFreeList, GetInt(int)/GetInt(min,max), Copy(TWString/TWChar*, int),
  UnmountFileSystem, DeleteHead/DeleteTail. DIFF 2/2: TUser::Deregister, Isaac. DIFF 1/2: IsIndexValid, TISOFile::Seek, TDebug_Message.
- Unwritable: compiler-generated copy ctors/assignments, header-inline TVector/TQuaternion/TPlane/TSphere, TNodeTree/TDList template
  users, TTask/TScheduler/TLocale/TPCString pools, libm wrappers, TThread ctor, TMemory ctor/dtor/Free, TFileLexer, TProfiler.
- Anti-cheat after round 178 failed on inline `__asm` in TMath.cpp and the ISAAC statement macros in TRandom.cpp. Round 179 removed the
  asm functions (FloatToInt, RoundToInt, Round, Set/GetFPUControlWord stay unwritten) and replaced the macros with static functions
  IsaacIndex/IsaacStep/IsaacMix. Isaac DIFF 3/2, RandInit DIFF 1/2. Never write `__asm` or statement macros, even to match.

## TKernelInterface (rounds 180-188, 45-minute session)
scoreall: 843 at round 179 -> 876 at round 188 (569 not written yet, 115 open, 1 HUMAN: TCString::Mid).
- Inline destructor rule: `~TGenericDList() { RemoveAll(); }` is defined in the header. The original's containing destructors
  (TThreadManager, TGenericEmitter, TFileManager) call RemoveAll directly, so they must not call it again by hand.
- Out-of-line constructors that call a base/member constructor or a sibling function go in their own .cpp (TDListLifetime.cpp,
  TRandomInit.cpp, TISOFileCtor.cpp): the TU-split rule again.
- Mangled access letters are evidence: TISOFile::Close is 'I' (protected). TDebug::OpenDebugFile calls
  GetDateFormatA(LOCALE_SYSTEM_DEFAULT, LOCALE_NOUSEROVERRIDE) into an unused 1000-byte buffer.
- TNode::Remove(int) (TGenericNTree) matched only with the unlink open-coded; TGenericDList::RemoveAll matched open-coded too.
- Stale device commits happened again several times: always restage and compare sizes.

## TGuiInterface (rounds 192-208, 100-minute session, written from scratch)
scoreall: 22 at round 192 -> 219 at round 207 (903 not written yet). One header per class in Src\include, bodies in Src\TGuiInterface.
- TArray(grow, capacity) stores count, then grow, then capacity; the TArray.h change is shared. SETCAP 6 gives the AddEmpty variant that
  uses Max(m_capacity + m_grow, m_count + 1) (TGUIComponentInfo.cpp defines it before including the header).
- Overloaded virtuals get vtable slots in REVERSE declaration order (TGUIDisplayContext::PushRotation): declare the 3-argument overload first.
- `new T(*this)` in Clone calls the implicit or declared copy constructor; `delete p` after `if (p)` gives a double null test.
- A class that derives from a polymorphic T through TNodeList<T>::TNode (TGUIComponent) puts the node at +4, and casts back to T* adjust the pointer.
- Class boilerplate (GetClass, CreateObject, CreateObjectInPlace, InitialiseStatic, DeinitialiseStatic, TClass m_sClass) is written out by hand in
  every class; do not stamp it with a macro. Abstract classes return 0 from both factory functions.
- ICC inlines a constructor into CreateObject/CreateObjectInPlace when it is defined earlier in the same file (TGUIEffectManager): put it after them.
- A member that the original constructor does not initialise (TGUIElement's TLString label, constructed by hand in ChangeType) has to be raw
  storage, or the implicit constructor initialises it. Give such a class a real out-of-line constructor, destructor and operator=, otherwise the
  components that embed it inline the constructor and the callers diverge (all five TGUI*Component classes).
- Components allocate from the GUI memory pile: TGUIComponent has operator new (TGUINew) and operator delete (TGUIDelete) plus a placement new
  (name hiding would otherwise hide the global one in CreateObjectInPlace).
- Bridge caching: committing a file under a staged path that was committed before can write the OLD content (TGUIFrameComponent.h). After a
  commit that does not seem to take effect compare sizes with device_list_dir and recommit from a new staged path.
- TU-split rule (rounds 209-210): a default constructor defined in the same file as CreateObject/CreateObjectInPlace gets inlined into them. Put it in a
  file of its own (TGUIComponentConstructors.cpp) and the factories call it, as the original does.
- Every class that has operator new/delete of its own (TGUIComponent, TGUIWidget, TGUIStyle) also exports the inline operator new[]/delete[]
  (??_U / ??_V); the symbols show up in the tracker as UTGUIxxx / VTGUIxxx.
- TGUIWidget (rounds 212-220): the exported name of the state setter is SetState(unsigned int, unsigned int); the SetSelected/SetEnabled family calls it
  with `on == true ? mask : 0` (the original compares the bool with 1, `if (on)` gives test al,al). A pure virtual slot missing from the header shifts
  every later vtable offset by 4 (Clone was slot 13): when a call through [edx+0xNN] is off by 4, count the slots again.
- A function that forwards to its parent returns 0, not its argument, when there is no parent (TGUIWidget::AllowsFocus): read the `xor eax,eax` at the end.
- TGUITextureSection: bitfields in an unsigned char container (rotation:2 at +0x20; wrap, mirrorX, mirrorY at +0x24) give exactly the original
  read-modify-write code for the setters and the `and/test/setne` idiom for the bool getters.
- Placement new: files with a CreateObjectInPlace for a class without operator new of its own must include TNewDelete.h.
- TGUIWindow::NotifyParentChange calls TObject::IsA on the parent and ignores the result; not written (it would need an empty if body).

## Mismatch clean-up (round 226)
- Wrong-target matches fixed: TCString/TWString operator+ used `TCString result; result.Copy(*this)`, which emits a call at the same
  place but to the default constructor. The original inlines the copy constructor (`Reset()` call + `Copy`) and the destructor
  (`FreeBuffer()` call). Every function that returns a string by value (member and free operator+, Mid) now lives in TCStringCtors.cpp
  with the copy/convert constructors and both destructors, written plainly as `TCString result(*this); result.Concat(s, -1); return result;`
  (operator+(const char*/TWChar*) converts the operand: `result.Concat(TCString(s), -1)`) and `return part;` in Mid.
  TCString.cpp keeps the default/sized constructors (now also TWString's). Round 226: 886 -> 900 matched, no regressions.
- TCString::Mid / TWString::Mid now have the original call set and frame; only the `start + len > total` compare comes out with its
  operands swapped (cmp eax,edx/jge vs cmp edx,eax/jle). TWString::Mid filed.
- Round 227: TCString::Mid MATCH. The `int total = m_iStrLen;` local (assigned in both branches, a Ghidra-style merge) was the cause:
  comparing against the member directly (`start >= m_iStrLen`, `start + len > m_iStrLen`, `len = m_iStrLen - start`) gives the
  original operand order. ICC keeps source operand order against a member, but puts a computed sum second against a local.

## Header inlines and call-site evidence (rounds 228-240)
- The original's exported copies of header inlines sit together in "inline clusters" (e.g. TKernelInterface 0x7280-0x7ad0:
  every TGenericDList/TGenericPriList member, TThreadManager ctor, TRefCounted; TGuiInterface 0x6e10-0x7400: TGUIComponentInfo
  accessors and the whole TGUIFunction family). A function there that the original never calls out of line is an in-class inline.
- Method: take every REL32 call target in our Results\*.rel files and keep the exports the original never calls (count the
  `call 0x...` targets in an objdump of the original). Every hit so
  far was a missing inline: TFile/TNativeFile/TISOFile::GetFileSystem, TGenericDList ctor (+ TNode ctor defined after the class),
  TGenericPriList::TNode::Remove, TQuaternion::SetInverse/SetConjugate, MemBlockSlot, TGUIColour(EEEE)/operator=,
  TGUIDeserialisable copy ctor, TGUIPropertySpec::GetSourceClass, TGUIStyleState::AddComponent, TAnimation/TSkeletonInstance
  ctors, ~TRenderCapture. (Ignore hits that come only from SECREL/debug relocations.)
- An exported inline copy does not inline a callee defined later (TGenericDList() calls TNode() out of line because TNode() is
  defined after the class; Clone calls the implicit copy constructor out of line). Same rule as the TMatrix44 ctor16 -> Set case.
- Our compiler also inlines a same-file constructor into CreateObject even when the constructor is defined later in the file
  (TGUIEffectManager): keep the factories in a second translation unit (TGUIEffectManagerCreate.cpp).
- TMemory is two TNodeList<MemBlockSlot> (used +0x00, free +0x10) and 32 slots; MemBlockSlot derives from TNodeList<>::TNode.
- ISO9660Directory is 0x38 bytes (name[0x24] at +0x14), ISO9660File 0x34; TISOFileSystem has the directory array at +0x104 and its
  count at +0x108 (sizes from the original operator= copies and the imul 0x38 in the constructor).
- TGUIWidget::AllowsFocus returns 0 (not `from`) when there is no parent - a plain source bug found from the size difference.
- Tried and rejected: -Qpc32 and -Op on TMath.cpp (neither produces the fnstcw/fldcw 0x27f bracket around the libm calls; -Op
  breaks 18 other TMath functions). TArray::AddEmpty `m_count++; return m_data[m_count - 1];` matches TSumOfMinterms::operator+
  but breaks TResourceNameMap::AddItem, so the shared header keeps `return m_data[m_count++];`.
- Ternary arm order: our build lays `c ? A : B` out as `test; j!c ->B; A; jmp; B:`. When the original has the other arm
  falling through, invert the condition (`(value == 0) ? TYPE_UNDEF : &value->GetClass()` matched PPropertyValue(TObject*)).
  Swapping an if/else does NOT move blocks the same way (TQuaternion::Lerp, TSphere::ComparePlane unchanged), and our build
  merges identical tails / `return false` epilogues that the original keeps separate (TGUIElement::IsDefined, PutToken).
- `if (Can...()) { ...; return true; } return false;` instead of an early `if (!Can...()) return false;` put the failure
  block at the end like the original (PPropertyValueArray::GetTVector3 / GetTQuaternion).
- Formatting rule (anti-cheat 2026-10-29 21:55): one statement per line. The ISAAC mix in TRandom::RandInit was first written
  with three statements per line, as in the reference code, and was flagged as "packed"; it is now one statement per line.

## GUI property sets and bool spelling (rounds 247-251)
- A bool built with branches in the original (`test; jne; mov bl,1; jmp; xor bl,bl`) is spelled `cond ? true : false`; a plain
  `bool b = a == c;` gives setcc in our build (PPropertyReader::LoadPropertyBlock x2). TNodeList::TNode::IsLinked is
  `(m_pList != 0) ? true : false` for the same reason (TGUILayoutInfo/TGUIWidgetInfo destructors; no TRender regressions).
  The reverse also exists: a bool the original keeps in a register with setcc (TGenericFifo::Push/Pop `signalled`).
- TSortedArray<T, Comparator> (include/TSortedArray.h) derives from TArray<T>; GetPropertyInfoOrderedSet (vtable slot 12,
  was vf12) returns the protected static ms_oPropertySetOrdered. The ms_oPropertySet statics are protected (mangled `1`).
- TGUIPropertySpec has a vtable (+0), virtual destructor, five constructors and operator=. operator= tests the TARGET's kind and
  the copy constructor skips the sort hint - both as in the original.
- `if (p != 0) delete[] p;` when the original shows two `je` (one from the if, one from delete[]'s own null test);
  plain `delete[] p;` when it shows one.
- DeinitialiseStatic: the original keeps the TArray iterator in memory (frame 0xc); our build keeps it in registers
  whatever the spelling - compiler-limited (TGUIStyle/TGUILayoutManager/TGUIWidget/TGUIWindow).

## Inlined null tests and accessor spelling (rounds 252-253)
- `if (!p) return empty; return p->x;` and `p ? p->x : empty` lay out the same once inlined: our ICC puts the null
  block after the function body, the original's falls through after `test; jne`. Spelling does not move it
  (PPropertyValue::operator==, PPropertyWriter::Put(TPCString), IsEmpty's TLString branch): code generation.
- TLString has no GetWString: the kernel exports operator*, operator->, operator const TWString* and
  GetLocalisedString, all null-first on both levels (TLString.h now has them).
- Splitting `if (a || b) return true;` into two ifs duplicates the return block (string_needs_quotes): keep the `||`.

## Re-examination after the Zoo Tycoon findings (rounds 254-257, 2026-11-03)
- A base-class pointer conversion (`TGenericDList::TNode* node = derived;`) costs a null test when the base is not at
  offset 0; the original has none, so it converted through a reference (`TNode& node = *derived;`). Matched
  TFileManager::UnmountFileSystem and TThreadManager::RemoveThread, both filed as "regalloc" before.
- Static helpers meant to replace a macro must be `static inline`; plain `static` ones stay calls (TRandom::Isaac now has
  the original's length and call set; register choice left).
- TGUIIconComponent's default constructor joins TGUIComponentConstructors.cpp (CreateObject/CreateObjectInPlace match).
- About 25 open functions show the original calling a small non-inline function of the same file that our compiler
  inlines (#23). They are listed in NOT_MATCHING.md; only a translation-unit split would hide the body from our compiler.
- TRandom::GetInt(int, int): the original's ebp frame, every value in a stack slot and `mul dword ptr [local]` are
  what this compiler emits for a function containing inline assembly. Left as a mismatch (no `__asm`, user decision).

## Kernel files, tasks and lexer (rounds 361-382, 2026-11-13)
- `<windows.h>` defines `CreateFile` as `CreateFileA`, which renamed the exported `...::CreateFile` methods in every file that
  includes it. `#undef CreateFile` right after the include in TKernelThreads.h / TKernelDLL.h; Win32 calls use `CreateFileA`.
- `new T(this)` in the CreateFile functions is the kernel's inline operator new (tmalloc + null test); placement new on
  tmalloc memory gives a different branch layout. Include TNewDelete.h, write `new T(this)` and `delete file` on failure
  (a virtual scalar-deleting-destructor call, so the virtual destructor is the last slot).
- Constructors of the file classes live in their own TUs (TNativeFileCtor.cpp, TNullFileCtor.cpp, TMemFileCtor.cpp,
  TISOFileCtor.cpp), otherwise ICC inlines them into CreateFile. TISOFile's empty destructor is out of line next to its ctor.
- Buffered Read (TNativeFile / TISOFile): the original ends `if (total != size) { if (!LoadBuffer(block)) return total; ...copy }
  return total;`. The reversed form `if (total == size) return total;` lets ICC reuse the loaded register and shortens the code by
  4 bytes. Same fix matched both functions.
- `min(a, b)` over two address-taken locals forces both into stack slots: the shared `Min(const T&, const T&)` template in
  TKernelMisc.h reproduces the original's `lea edx,[esp+4]` selection.
- Float members are zeroed with `= 0.0f` (immediate store); an int zero would be CSE'd into `xor reg` (TTimer +0x40).
- `return (flags & 4) != 0;` and `if (flags & 4) return true; return false;` generate different code: TTask flag accessors
  use the if/return form.
- Uploaded Src copies in the session container go stale: stage the device copy of a file before editing it, or earlier edits
  are dropped (round 369 lost ISO9660PVD and ~TRandom that way).
- Open: TScheduler::SetDebugSlowTime keeps 0.01f / 1.0f in a register and stores once (`mov eax,imm / jmp / store`); the plain
  `slow ? 0.01f : 1.0f` and an if/else both store the immediate in each branch. A named temporary matches but is an added
  construct, so it is not committed (the original probably went through a helper).


## PGUICore start, accessor-only classes (rounds 388-400, 2026-11-13)
- Accessor-only classes compile fine with offset-named placeholder bytes (`unsigned char m_unk00[0x10]`) for the unknown prefix; no vtable is needed when only non-virtual accessors are written. Derived layout classes only need the base header (TGUILayoutManager).
- A TNodeList<T> member needs T complete where the implicit destructor is instantiated: include the header of T in the class header (TGUIFont.h includes TGUITextureSection.h) or the TU fails with 'pointer to incomplete class'.
- Headers in Src\TKernelInterface (TKernelEmitter.h, TKernelThreads.h) are not on the include path of other DLL folders; only Src\include is shared.
- A commit of sources and request.txt in the same device_commit_files call can build the old files (r393/394 saw the stale TGUIWidgetAction header): commit the sources first, the request in a later call.
- An implicit dtor/ctor/operator= in a new exported class shows up as a DIFF in scoreall (TGUIFont ctor/dtor, PGUIDiscLayout dtor): the originals are user-written; do not chase them without the body.


## PGUICore, widget lists and menu classes (rounds 401-462, 2026-11-13)
- TNode/TNodeList offsets: for PGUIItemData/RowData/TGUIWidget the TNode sits at +4 (m_pList +4, next +8, prev +0xC); a list member at +X has its end sentinel at +X-4, head at +X+4, tail at +X+8, count at +X+0xC (`End()` is root-4 as a T*).
- Iterator construction order decides registers: declare begin first, then end, then the other iterator (`it(Begin); end(End); [other]`). Dual-list scans (FindItemWidget/FindWidgetItem) are `for (; a != aEnd && b != bEnd; ++a, ++b)`.
- Walking N siblings: a `for (i < n) ++it;` with the null-guarded Iterator matches (MenuTree::InvokeMenu); FindChildItem needs `while (index > 0 && it != end)`, the `for` form is a shrink-wrap DIFF.
- Style properties whose setter calls an out-of-line `SetListItemStyle(TGUIStyle*)` go into their own TU (PGUIListBoxStyles.cpp), otherwise ICC inlines the setter; Get_ uses `PPropertyValue(m_pStyle ? m_pStyle->GetName() : TPCString())`.
- Factory statics are decorated by access: the original `CreateObject` of an abstract PGUI class is `private static` (mangled `C`); `public` gives `S`, `protected` `K` and the symbol is not matched.
- Adding a TNodeList member to a class whose ctor/dtor are not written makes ICC emit implicit ctor/dtor that are then scored and FILED (MenuBar, MenuDialog dtors). Expect those open diffs; do not chase them.
- Header inline `SetState(mask, value)` is what the original inlined into PropagateState: moving it into PGUIItemData.h kept every other match.
- InsertTail inline: the original hoists both `lea` instructions before the first store (ListBox/TableBox AddItemImpl, MenuTreeItem::AddItem, DiscardButton, DiscardDialog): sched wall, same family.
- TGUIWidget vtable: slot 33 (+0x84) = Pack, slot 34 (+0x88) = Layout(-1,-1); TGUIWidget.h lacks slots 34+, so Layout/Paint/UpdateSelection-style functions are not written yet. A copy ctor + Clone needs TGUI_API TGUINew (dllimport).
- Growing a base member list shifts the placeholders of derived classes: re-check every derived m_unkXX offset comment after changing TGUIWidget.h.
- Tooling: commit sources first, then request.txt in a separate call, and always use a new staged file name per commit (the bridge can serve a cached same-named file).
- Overloaded virtuals take their vtable slots in REVERSE declaration order in ICC (TTextureResource::Create(const char*,...) = +0x3c, Create(void*,...) = +0x38 only when the const char* overload is declared first); check the vtable offset in the original caller before ordering overloads.
- Original `if (p) { if (p) p->Release(); p = 0; }` (second null test kept by ICC) = the DirectX sample SAFE_RELEASE macro followed by `p = 0`: TRenderD3DInterface::DestroyDisplay and both block DestroyHAL functions. Statement macro in d3d8min.h with an `// original macro:` comment.
- A small private or class-accessor function defined in the same TU is inlined by our ICC build even when the original calls it out of line (TMSWindow::Destroy -> GetHWND/Disable, CreateAcceleratorTableA -> DestroyAcceleratorTable); reordering the definitions did not change that. Family of open diffs, not a source error.
- Header inline accessor with `if (flags & X) return true; return false;` (TModel::IsLoaded) must be defined in the class body: the original inlines it into TModelD3D::Load (mov al,1 / xor al,al then cmp al,1).
- Friend access: TTextureResource lists TTextureFactory as friend; TTextureFactoryHAL needs its own `friend class` to call the protected Create(const char*, flags) (friendship is not inherited).

## Session 2026-12-16 (mismatch session, rounds 826-828)
- **SimJP.exe is compiled with `-Op`** on top of `-Qsfalign-`; none of the 18 DLLs is. Evidence from the original: 769 `fistp dword`
  float-to-int conversions and 2,359 `fstp [esp+n]; fld [esp+n]` pairs in SimJP.exe, zero of both in every DLL; `x / 180.0f` stays an
  `fdiv`. Round 827 compiled the same expressions with each option: -Op gives all four shapes, -Qprec only the conversion and the reload,
  -Qprec_div only the fdiv, -Qfp_port only the `fild` store. Src\SimJP\flags.txt has it since round 828. Still different with it:
  `x * 2.0f` (original `fmul`, ours `fadd st(0)`).
- TU-split rule: our ICC inlines a small function whose body it has already seen, so a caller whose original calls it out of line must not
  see the body. Put that caller in `<File>Calls.cpp`. Used for about 60 files in round 826/827; -Ob0/-Ob1 do not give the same code.
- CreateObject / CreateObjectInPlace groups: fixed by declaring the constructor, giving the class its real size and using
  TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE. (digest wrong for CreateObjectInPlace: it blamed registers)
- TPCString/TPWString have two accessor shapes: GetCString/GetWString test null first (ternary whose second arm is the inline
  GetVolatileCString), operator*, operator-> and the conversion put the null case last. The caller's block order tells which one it used:
  operator+(TCString, TPCString), PPropertyName, TClass::Find(name->GetString(0)) callers use the operators.
- `return p == 0 ? empty : p->X();` puts the null block first; `if (!p) return empty;` puts it at the end of the function.
- `return a > b;` gives a setcc-like sequence, `a > b ? true : false` gives branches; `if (x) return true; return false;` and
  `if (!x) return false; return true;` differ in block order.
- An early `return;` guard duplicates the epilogue right after the test; `if (x) { ... }` jumps to the shared one.
- Functions whose name contains "err", "exit" or "fault" are treated as cold by ICC: the call goes to the far end of the caller.
- `p[x + z * n]`, `&p[...]` and `p + x + z * n` add the terms in different orders: try all three for an index mismatch.
- `float` members initialised with 0.0f store an immediate 0 of their own; int members share a zeroed register.
- A parameter clamp through an inline Clamp(value, min, max) taking const references creates the original's stack temporaries.
- AParam returns: `return AParam(X); ... return AParam(false);` creates its stack temporaries in source order. When the original gives the success
  value the lower slot, the success return comes first: `if (m_pAnimatableObject) { return AParam(...); } return AParam(false);`.
- `g_x->Method(params.GetParam(0).GetFloat())`: when the original loads g_x before the argument is evaluated, the object is in a local first.
- With -Op a named float local is stored and reloaded (`float ratio = a / b; return ratio;`), a returned expression is not.
- AActiveUnit.h: new virtual functions of AVisibleUnit (slots 108-128) and AActiveUnit (129-165) are declared in the order of the exported vtable.
- A class method defined outside the class body but in the same file (AUnitHelicopter::GetCopterSteer) is not inlined at its callers;
  defined inside the class body it is.
- Two separate `xor eax, eax; ret` blocks in the original (round 830 experiment, 17 shapes): the last test is a ternary,
  `if (!x) return false; return y ? true : false;`. With `if (y) return true; return false;` ICC merges both blocks into one.
- InsertTail (open): the same experiment got both `lea` before the first store, as in the original, only when the end pointer is a local taken
  first (`N* end = End(); node->list = &list; node->next = end;`). The store order still differs; TNodeList.h was not changed.

## Session 2026-12-16 (second mismatch session, rounds 832-836)
- CORRECTION to "-Op" above: the anti-cheat does not allow the flag, so it was removed in round 832 (Src\SimJP\flags.txt is `-Qsfalign-`). That cost
  53 SimJP matches (functions with float locals or `x / constant`). The evidence that the original used it still stands; those functions are
  listed in NOT_MATCHING.md and must not be worked on while the flag is not allowed. Do not look for another flag that does the same.
- Boolean functions are one expression: where the original has `xor eax, eax; ret` directly after a failed test, write
  `return a && (b || c);`, not `if (!a) return false; if (b) return true; return c;`. ICC puts the failure blocks next to their tests only for the
  expression form. 23 `Val_*_property` functions of PGUICore had this; TGUIWidget::Val_placemode_property was the matched model.
- `T().Format(...)` on a temporary passes the returned reference on (`return Get(TCString().Format("%d", i));`): the original pushes eax of the
  Format call. A named local is pushed by address.
- A callee that destroys a PPropertyName member by member shows two TPCString destructor calls; one call means the destructor was not inlined.
- TManagedPtr / TLString: copy assignment re-reads `other.m_pObject` after the release, and the copy constructor clears the pointer first and then
  assigns. Forwarding to operator=(T*) loads the pointer once.
- Virtual tables: compare the class declaration with the exported vtable before looking at a `call [eax + n]` difference. A placeholder slot
  (`virtual void vf31()`) in a base class silently pushes every override of a derived class to the end of the table: AUnit had 23 of them and
  moved all AActiveUnit slots by 13. Fixed for AUnit, AUnitBuilding (129-150) and AAnimationSystem (base TTask, slots 5-54).
- operator new: `call [imp](size)` with one argument in CreateObject means the class derives from TGUIWidget (its own operator new).
- InitialiseStatic of the classes with dialogs properties: `table.Initialise(&baseTable)` then `table.AddAccessor(name, get, set, canModify, modify)`
  (inline, allocates an AAccessor). Names, strings and functions were read from the original; AVisitorInterface and ACommonBuildingComponent are left.
- Functions with `push ebp; mov ebp, esp; [ebp - n]` in a DLL are inline assembly in the original (list in NOT_MATCHING.md).
- TKernelThread.h needs its `#undef Yield` (winbase.h defines `Yield()` as nothing). Removing it broke TThread.cpp in round 835; restored in 836.
- AUnitHelicopter::Cmd*: the originals cast m_pSteer in place; GetCopterSteer() is an out-of-line function that only larger functions call.

## Session 2026-12-16/17 (mismatch sessions, rounds 837-851)
- **Early return kept in place**: ICC treats a pointer compared with null (and `== constant`) as unlikely and moves that block to the end. Behind
  an inline function that returns bool the block stays next to its test. `if (!m_oTargetedUnit.IsValid()) return AParam(false);` fixed six
  AActiveUnit script functions at once (round 846); DoesHaveUmbrella() / IsRaining() follow the same rule.
- Lists: End() is a plain T*; a few loops need `it != TNodeList<X>::Iterator(list.End())`. TArray::Begin returns index -1 early for an empty array;
  loops test IsValid(). RemoveHead is `if (!IsEmpty()) return Remove(...)`, IsEmpty ends in `? true : false`.
- When the original reads `m_pNext` again between IsEmpty and Remove, IsEmpty reads the member and RemoveHead goes through the node's accessor
  (`m_oRoot.Next()`), in TNodeList and TQList (round 850: GetFreeMesh, TKeySequence::DeleteData, TSkeleton / TSkinMesh::DeleteResources). The
  other way round (round 849) lost 22 matches.
- TArray::Begin, empty array: an Iterator constructor with one argument that assigns in its body (`m_array = array; m_index = -1;`) gives the
  original's code in these loops. Fixed the DeinitialiseStatic group (29 functions in PGUICore, TGuiInterface, SimJP; round 851, found with test shapes
  VarN18). PPropertyWriter::Save and
  TInputDevice::IsLatched need a loop over `Iterator it(array)` instead of `= array.Begin()` (round 856, shapes VarN20 Iv02). The constructor's
  body returns early for the empty array; the same body as if / else or with ?: does not match (VarN22 Iw). The constructor is a guess.
- **Use the class's small getters.** `lea [a+b]` with swapped registers, swapped loads before an index, or `test a, b` with swapped operands can
  mean a direct member read where the original calls an inline getter. Exported getters prove that they exist. Round 856: ProcessDNAItem
  (GetDinoIndex, GetCRP), GetHeightElems (GetFieldSizeX), GetExperienceModifiersForType (GetTypeInfo), both Get_state_property (IsState).
- `if (m_pChild) return m_pChild->GetCurrent(); return *this;` matches ARootState::GetCurrent; the inverted test does not (round 856).
- TTimer::OnUpdate is a `switch` on the mode, not an if chain (round 851). A destructor declared and defined empty in the .cpp: ~TGUIFont.
- Translation units: a caller that calls a small function out of line did not see its body (AUnitHelicopterCommon::InitialiseStatic and
  ~PGUIMenuTreeItem match in a file of their own, round 851).
- TArray: AddEmpty is `m_count++; return m_data[m_count - 1];`. TResourceNameMap::AddItem alone needs `&m_data[m_count++]` (AppendSlot).
- The diff view hides constants. Compare immediates when a diff looks equal: `x * (1.0f / 255.0f)`, n = 1.003f in CalculateScatteringConstants,
  TYPE_INT in Val_default_focus.
- x87: `x * c` gives `[c] * x`. Reading the original's stores symbolically shows the operand order faster than trying spellings.
- Vector classes: the union with `float m_afElements[]` (TMatrix44: `m_aafRows`) keeps the repeated loads. TMatrix44::Add / Subtract match with
  `m_aafRows[i][j]`; with operator() they do not (round 847).
- A copy loop over a member array: a local `const TPlane* source = m_aViewPlanes;` fixed GetViewPlanes / GetGuardPlanes (round 846).
- Clamping an int through TMath::Clip(T&, const T&, const T&) (APlayerInfo::ModifyEntryFee); the float overload is exported, the template is ours.
- `delete p` on a class whose destructor body is not visible becomes `push 1; call ??_G`. If the original shows `call ~X; push p; call tfree`, the
  destructor is written inline in the header (TGUIComponentInfo, TDBase::TKeyFrame). An empty destructor
  defined in the .cpp of its own class gives the same call form (AMoveAnimationSet, round 850).
- Switch with out-of-line cases: the order of the `case` labels decides the order of the tests (GetFireRoundSound: case 5 first).
- PGUI widgets: TListenerList (owner, callback, TDList of nodes that hold a TListener) is the member at PGUIMenuDialog +0xE4 and PGUIMenuBar +0xAC;
  PGUISliderBar +0x8C is an emitter. ABaseAccessor is not a TObject: its vtable starts with the destructor.
- TTask and TScheduler: both are TObject + TRefCounted; TTask is a node of TNodeTree<TTask>, the scheduler's tree is at +0x0C (export GetTree).
- A dllimport class: functions the original calls out of line (TGUIWidgetInfo::SetConcrete, SetProperties) must not have their body in the header.
- Local-model digests: five checked against solved functions (TWString::Print, AVisitorInterface / TGUIFormattedText / PGUIMenuBar destructors,
  StartMissionTimer), none named the cause.
- **StaticGetOrders / GetOrders** (round 861, shapes VarN24 / VarN26): `if (!ms_poUnitOrders) { const AUnitOrders* o = AUnit::StaticGetOrders();
  ms_poUnitOrders = new AUnitOrders(*o); InsertOrders(); } return ms_poUnitOrders;`. An early return gives other registers. StaticGetOrders is
  inline + dllexport, and the pair is in a file of its own (<class>Orders.cpp). AUnitFood still differs.
- The getter rule again (round 861): Connect(x->GetParseErrorEmitter(), ...) and GetOptionLoadEmitter() fixed PPropertyReader::Open (both) and
  AMissionController::OnCreate.
- When the original reads a TVector3 source again after a copy, the copy is an assignment, not an initialisation (SetAmbientColour, SetSunColour).
- `m_pEnd = m_pCursor + m_iBlockSize` (TPile::Reset): build on the member that was just stored. `break` instead of `return` after RemoveFast
  (TInputDevice::Unlatch). `return !A() && B();` for IsRainingAndNeedUmbrella. ContextCommandInfo is not a TObject (destructor in slot 0).

## Session 2026-12-17 (cloud mismatch session, rounds 862-863)
- Round 862 (+12): TTerrainShaderD3D has unexported intermediate classes with their own TClass and out-of-line ctors/dtors (TTerrainMaterial,
  TTerrainMesh, TGrassMesh, TWaterMaterial, TWaterMesh, TWaterShader); the HAL ctors/dtors call them directly. Writing them fixed 5 ctors and 3 dtors.
- A class whose implicit copy constructor is exported is a class-level `__declspec(dllexport)`; with no declared destructor the implicit one has no
  vptr store of its own (TLineShaderHAL ctor+dtor, AGeomIntersectResult). AUserData::Serialise matches again (was filed limited).
- Round 863 test: material HAL dtors in four shader DLLs read TRegMaterial+0x10 directly, so TRegMaterial::GetOrderTable is inline in its header.
- Round 863 (+3): TGrassMaterial base class and the deregister dtor shape fixed TGrassMaterialHAL ctor/dtor and ~TTerrainMaterialHAL. The inline
  GetOrderTable kept TRenderD3DInterface at 243 matched. ShowTrees matched with the hide branch first (`if (!show) ResetTrees(); else ...`).
- The `jcc L; jmp ret; L:` layout (a jump over a jump to the shared return) appears in 961 SimJP.exe functions and in none of the 18 DLLs, and
  no function matched without -Op has it (scan of Original\ with function_tracker sizes, 2026-12-17). It is a property of the SimJP build (-Op,
  DEFERRED_DECISIONS.md B), not of the source: UpdateControl, GetVisitorDriveThresholded, AWorldCamera::InputRotateUp, RenderLightning,
  SetDefaultFuelTankSize, SetFuelTankSize, ASteer::SetSpeedModifier, AAxon::SetWeight and EatUnit show it.
- Round 864 (sent, unscored): source fixes for TSkinShaderHAL::SetTextureStages (it stores the packed stages at +0x30, now m_uiTextureStages), TLineMeshHAL's copy constructor (TLineMesh is a class-level export, so its implicit copy is inlined with TMesh's member copies) and ~TGUIFormattedText (Segment is 0x20 bytes with a TPWString at +0x18, so the list deletes it through its deleting destructor). Variants: QuickExp x5, Imp_GetScreenName x3, GetToggleParkEmergencyState x3, ARootStateController ctor x3, TGUIInterface::InitialiseStatic x2, TGUIPropertySpec copy ctor as a switch. The six TResource-name copy constructors are now named in COMPILER_LIMITED.md in a form the scorer reads.
- Round 864 result: +4 (SetTextureStages, TLineMeshHAL copy ctor, ~TGUIFormattedText, ShowTrees folded in); 10 filed limited from the two new COMPILER_LIMITED.md sections; no regressions. Variants that matched and are now in the source: QuickExp as `1.0f / (1.0f + x * x * 0.5f + x)`, Imp_GetScreenName as an empty TLString assigned from GetTypeInfo()->m_oScreenName. Near misses: TGUIInterface::InitialiseStatic with `!= true` (8 bytes), GetToggleParkEmergencyState (14), ARootStateController ctor (18), TGUIPropertySpec copy ctor as a switch (38).
- Round 865 (cloud): wrote the 16 default constructors that had no source: 14 PGUI widgets in PGUICore/PGUIConstructors.cpp (each ends by setting m_pWidgetInfo to its own ms_widget_info; MenuDialog and MenuBar build their button listener list with their private OnButtonAction callbacks at 0xf3f0 / 0xdc20) and TGUILayoutManager / TGUITextureSection in TGuiInterface/TGUIConstructors.cpp, each in its own file so CreateObject does not inline it. Filed limited with dump evidence: TGUIInterface::InitialiseStatic (duplicated early-return epilogue), GetToggleParkEmergencyState and 10 more SimJP functions whose only difference is the `jcc; jmp` signature, and 3 SimJP functions with the -Op float forms (fchs; fadd, stack store-reload).
- Round 865 result: +11 (8 PGUI ctors, TGUILayoutManager ctor, QuickExp, Imp_GetScreenName); 11 SimJP functions moved to limited from the new rows; no regressions. HorizontalSplit / VerticalSplit / OwnerDraw / MenuBar / MenuDialog ctors differ only because our PGUIPanel / PGUIDialog ctor (same file) and the header-inline TGUIWindow ctor are inlined where the original calls them.
- Round 866 (cloud): PGUIPanel / PGUIDialog default ctors moved to PGUICore/PGUIBaseConstructors.cpp and the TGUIWindow ctor moved out of TGUIWindow.h into TGUIWindow.cpp, so the derived PGUI ctors call them out of line as the original does. Contact (APrimIntersectResult.h) is now two TVector3s and a float, because TArray<Contact>'s new[] / delete[] show a non-POD element (0x521660). TNewDelete.h included in 18 TGuiInterface TUs so TArray<TPCString> / TArray<TGUIStateVarInfo>::operator= inline tmalloc. TGUITextureSection ctor stores m_sTexture before m_oName. Throw-away variants: ATarget ctor (3 shapes), TVector2 / TVector3 ::Normalise (Set(...) and early return). Filed limited: 7 AActiveUnit param functions (-Op) and the ARootStateController ctor (sched, 4 shapes tried).
- Round 866 result: +8 (PGUIDialog, HorizontalSplit, VerticalSplit, OwnerDraw, MenuBar, MenuDialog ctors, ~AGeomIntersectResult, TGUITextureSection ctor); PGUIDialog ctor row removed from COMPILER_LIMITED.md; 8 filed limited from the new rows; no regressions. Variants without a match: ATarget ctor (all 32 bytes off, as the source), Normalise Set(...) (5 bytes, register choice as before).
- Round 867 (cloud): AUnitFood::StaticGetOrders no longer calls the empty InsertOrders (the original at 0xcf510 stores the new orders and returns them with no call). Throw-away variants: IncreaseVertexCacheTStamp (old stamp in a local / wrap test on the static / two returns), SafeGetHeightPositionSet (in-range test first), PGUIPanel::Pack (size locals / style flag local), TGUI -Qsfalign- for TGUIComponentCalls.cpp and TGUIInterface.cpp (TArray operator= frame and pushes), UpdateVirtualButtons (stick arrays), EnsureVisibleImpl x2 (end iterator first), TNativeFile::Write (bytesWritten declared late), ASimJPSingleTendril::GetNext (visited test inside the range block).
- Round 867 result: +2 (AUnitFood::StaticGetOrders, GetOrders); no regressions. Variants without a match: IncreaseVertexCacheTStamp x3 (same 7 bytes as the source), SafeGetHeightPositionSet (181, same), PGUIPanel::Pack x2 (10, same), EnsureVisibleImpl (ListBox 30 vs 25, TableBox 12 vs 7), UpdateVirtualButtons (751 vs 10), TNativeFile::Write (112, same), GetNext (27, same); -Qsfalign- on TGUIComponentCalls.cpp / TGUIInterface.cpp changed no byte (TArray operator= still calls operator new out of line).
- Round 868 (cloud): exported inline destructors for AUnitTimer, ACameraMove::HermiteKey, AGeomRayIntersectResult (was declared, never defined) and ADummyTask (the original's are out of line and nothing calls them, so the deleting dtors inline them); ARangerControllerList::CreateObject written (was missing). Throw-away variants: TTextureFactory::Dump (list Iterator with the null-checked ++, unsigned / int list index: the original has jb and a null test), TISOFile::LoadBuffer (no file / target locals, two seek shapes), TGUIPropertySpec copy ctor (switch / class-name test first).
- Round 868 result: +1 (ARangerControllerList::CreateObject); no regressions. The four exported inline dtors now compile but store the vptr first (mov [ecx], vtbl) where the originals only call ~TObject (ADummyTask also runs the member dtor); round 869 tries a class-level dllexport with implicit dtors, the shape that matched ~AGeomIntersectResult. VarSpecCopy1 (switch on m_iKind) 38 bytes off vs 221 for the source; VarLoadBuffer2 102 vs 143; VarDump1/2 256, worse than 241.
- Round 869 (cloud): AUnitTimer, ACameraMove::HermiteKey, AGeomRayIntersectResult and ADummyTask now use class-level dllexport with implicit destructors (the pattern that matched ~AGeomIntersectResult); TGUIPropertySpecSimple written from the original (11 functions, size 0x40, setter/getter/validator member-function pointers at +0x28/+0x30/+0x38); TGUIPropertySpec copy ctor switched to the switch form (Var 868: 38 bytes vs 221). Variants: both TGUIPropertySpec loop ctors under 6 flag sets, LoadBuffer x3, DeleteResourceAtomic x3, TNativeFile::Write x3 (local order), FindThread x3, GetUIFlags x3, IsInRegion x2.
- Round 869 result: +16 (the four exported dtors with class-level dllexport, AGeomRayIntersectResult ctor, all 11 TGUIPropertySpecSimple functions); no regressions. Variants without a match: TGUIPropertySpec loop ctors under 5 flag sets (no byte change), IsInRegion x2 (worse), GetUIFlags x3, FindThread x3, TNativeFile::Write x3, DeleteResourceAtomic x3 (all equal); TISOFile::LoadBuffer without locals 102 vs 143.
- Round 870 (cloud): mismatch-only round. ACameraMove::HermiteKey declared with TNodeList<HermiteKey>::TNode as its first base and TObject second (the original's implicit ctors build the node first and copy +0x4..+0xC before the vptr store) for the open copy and default ctors. Variants: PutPropertyBlock x2 (one failure test per branch), AParams::SetNumParams x3, AUnitIcons::CreateIcons x2, Tendril GetNext x3 (visited test inside the range block), EnumObjectCallback (named TPWString local), mouse ProcessEvents x2 (case order), TQuaternion::Lerp (negate as an inline then-block), LoadSpriteMaterial and LoadSkinMaterial (block order), TDImpMaterial::FileRead (block type as a switch).
- Round 870 result: +2 (HermiteKey copy and default ctors with the list node as first base); no regressions. VarPutBlock2 (end iterator taken once, one || failure test per branch) matches PPropertyWriter::PutPropertyBlock and went into the source; TDImpMaterial::FileRead as a switch is 233 bytes off against 428 and went into the source. No match: CreateIcons x2 (32, equal), SetNumParams x3 (103-104, equal), GetNext x3 (27, equal; return-this form 106), mouse ProcessEvents x2 (586 and 639 against 610), Lerp with an inline negate (146 against 108), LoadSkinMaterial / LoadSpriteMaterial (equal); VarEnumObj1 did not compile (TLString does not convert to TPWString).
- Round 871 (cloud): mismatch-only round. Source: PutPropertyBlock from VarPutBlock2; TDImpMaterial::FileRead block type as a switch; mouse ProcessEvents with the button cases in BUTTON2/1/0 order (586 against 610); TVector2/3/4::Normalise with the non-zero length branch first; TGenericFifo::Create semaphore (0, count, count, 0); CalcPercentageLand compare as seaLevel < height; EnableScratchPad without the early return; SetLightColours with default-constructed grass colours assigned (as SetAmbientColour / SetSunColour); ChangeToManaged sets the flag and blend speed before the sequence lookup; GetBoneTransformCurrent with the auto-bone branch first; TScene::Update reads the first child before the time update; SphereIntersection offset scale in a local (the original divides before the call setup); SphereIntersectionPlanar x*x+z*z with penetration declared before the test (as SphereIntersection); RaySegmentVsLine2D numerator terms swapped. Variants: SphereIntersectionPlanar (penetration inside the test), RaySegmentVsLine2D (numerator local), EnumObjectCallback (named TLString local).
- Round 871 result: +3 (PPropertyWriter::PutPropertyBlock from the round 870 variant, TMath::SphereIntersection with the offset scale in a local, TTerrainInterface::SetLightColours with default-constructed grass colours assigned); no regressions. verdict.py filed EnableScratchPad, ChangeToManaged, RaySegmentVsLine2D and SphereIntersectionPlanar; evidence in COMPILER_LIMITED.md (SphereIntersectionPlanar is not a proven wall: penetration declared first, as in the matched SphereIntersection, is untried). The round 871 shapes of EnableScratchPad (if-block) and ChangeToManaged (lookup after the stores) were worse than round 870 and go back. Normalise x3, TGenericFifo::Create and GetBoneTransformCurrent compiled to the same bytes as before (no attempt counted). Still open at attempt 2: CalcPercentageLand, mouse ProcessEvents, TScene::Update, TDImpMaterial::FileRead. Variants: VarSpherePlanar1 134 bytes (source 153), VarRayLine2 101 (source 111), VarEnumObj2 compiles now but 108 against 55.
- Round 872 (cloud): mismatch-only round. Source: real InitialiseStatic bodies for TGUIStyle, TGUIWidget and TGUIWindow (decoded from the originals: property specs added to both arrays, state vars, widget info setup, pool name statics; the name statics are file statics because the binary exports none); TGUIStateVarInfo gets its (name, bits) ctor and a Comparator ordering by state bits (FindSorted at 0x10021170); TGUIWidget gets the exported ms_paSizeModeNames/ms_paPlaceModeNames; SphereIntersectionPlanar takes penetration first; ChangeToManaged back to the round 870 shape; the round 871 HeightFieldGeneration and TScene changes reverted. Vars: SceneUpdate1-3, MouseIf1, SpherePlanar4, Token1/2, CopyRegion1/2, VirtButtons1/2, NormSet1/2, EnsureList1/2, EnsureTable1/2, UnitType1/2, Grass1/2, Coast1, ArrayNew1, SafeHeight1-3 (3 at -O1), Smooth1/2, Split1, LocalMatrix1/2 (2 at -O1), WidgetInit1, TStamp1-3. Shared headers changed: run regress.py --who TGUIStateVarInfo.h TGUIWidget.h.
- Round 872 result: +1 (TMath::SphereIntersectionPlanar with penetration declared first); no regressions, including the 90 files that include TGUIStateVarInfo.h / TGUIWidget.h. Test matches: Token2Value (VarToken1/2, switch on the token type), AUnitFactory::GetUnitType (VarUnitType1/2, if (!type) type = Load). Closer: Split 15 (from 235), HeightBasedSmooth 396 (from 453), IsGrass 92 (from 114), GetLocalMatrix at -O1 216 (from 322). The three TGUI InitialiseStatic bodies missed on the member pointer size (4-byte form because TGUIDeserialisable was complete) and the TArray(4, 0) ctor; verdict.py's limited filings for them are not walls. CalcPercentageLand and TScene::Update filed sched with evidence.
- Round 873 (cloud): mismatch-only round. Source: TGUIStyle/TGUIWidget/TGUIWindow InitialiseStatic include TGUIPropertySpecSimple.h before the class headers (8-byte Setter/Getter member pointers, as TGUIPropertySpecSimple.cpp) and TGUIStyle/TGUIWidget build ms_oPropertySet with TArray(4, 0) (out-of-line ctor at 0x19fe0); Token2Value as a switch on the token type (VarToken1); AUnitFactory::GetUnitType (AUnitManager.h) as if (!type) type = LoadUnitType(name) (VarUnitType1/2); ASimJPRiverGeneration::Split with a double scale and the bounds clamps as conditional expressions; HeightBasedSmooth loops break on the window edge (VarSmooth1, 396 from 453); IsGrass tests the upper half first and returns true on not water (VarGrass2, 92 from 114). Tests: VarSplit2/3, VarTStamp4-6 (IncreaseVertexCacheTStamp wrap test), VarVirtButtons3 (local names), VarCoast2 (IsLand inline: the original IsCoast inlines it and IsLand at 0x1c100 has no direct callers), VarUIFlags1/2 (GetUIFlags bounds test shape), VarPack1/2 (PGUIPanel::Pack size widen at the call).
- Round 873 result: +2 (PPropertyReader::Token2Value as a switch, AUnitFactory::GetUnitType with if (!type) in AUnitManager.h); no regressions, including the 28 files that include AUnitManager.h. The three TGUI InitialiseStatic bodies now copy the 8-byte member pointers as the original does, and are left on ICC's inliner (Push / Insert / TArray(int, int) / SetCapacity out of line at some sites, inline at others; evidence in COMPILER_LIMITED.md, round 873 section). verdict.py filed HeightBasedSmooth (not a proven wall: window start and constant order, tested in round 874). Closer: IsCoast with IsLand inline 145 (from 168). No change: Split2/3, TStamp4-6, VirtButtons3, UIFlags1, Pack2.
- Round 874 (cloud): mismatch-only round. Source: AParams::SetNumParams with the body inside if (m_iNumParams != numParams) (the original jumps past it to a shared exit); TQuaternion::Lerp tests dot >= 0 so the copy of 'to' is the fall-through branch; ASimJPSingleTendril::GetNext returns 0 from the visited test first. Throw-away variants: PGUIListBox / PGUITableBox EnsureVisibleImpl (End() compared in the loop, end declared first, while loop), TVector2/3/4 Normalise (constructed zero vector, chained zero stores, y stored first), FindThread (continue, while loop), DeleteResourceAtomic (early return, delete branch first), GetNext (break to a final return), ABuildingSteer::Serialise (GetBuilding()), CreateIcons (TManagedPtr Get()), OnBeginRenderEvent (size * 0.5f, projection stores reversed), TTerrainObject::Render (pos and forward from the matrix elements), TNativeFile::Write (one count, counts at the top), IsCoast (one || expression), ATarget ctor (initialiser list), ARangerControllerList::Deserialise (upgradeCount first, one loop counter), HeightBasedSmooth (startX in the y loop, sum/count before weight).
- Round 874 result: no new match, no regressions. The source branch reshapes (SetNumParams `if !=` block, Lerp `>=` branch first, GetNext visited test first) compiled to the same bytes. Test wins: VarRangerList2 matches (ARangerControllerList::Deserialise with one loop index for both loops), VarBeginRender1 14 from 26 (OnBeginRenderEvent chained projection store), VarBSteerSer1 29 from 30. No change: TableVis/ListVis, FindThread1/2, DelRes1/2, GetNext2, Icons1, Target1/2, NativeWrite2. Worse: Norm2a/2b/3a/3b/4a, TerrainRender1, Coast3, Smooth3-5 (Smooth3 363 from 396 but the others worse).
- Round 875 (cloud): mismatch-only round. Source: ARangerControllerList::Deserialise with one loop index for both loops (VarRangerList2 matched); OnBeginRenderEvent stores the projection as one chained assignment (VarBeginRender1, 14 from 26). Throw-away variants: OnBeginRenderEvent projection type as a switch and as a nested not-perspective test, UpdateVirtualButtons with the stick axes as two float arrays (x first, y first), TNativeFile::Write (unbuffered count in its own block, both counts at the top), FindThread (node walk with a cast, return inside the loop), TTerrainObject::Render (position and forward assigned after declaration), CreateSystemResources (shader parent read first), ASimJPTerrain::IsGrass through the header UI-field helpers.
- Round 875 result: +1 (ARangerControllerList::Deserialise), no regressions. Test wins: VarNativeWrite3 (unbuffered path in an else block with its own count) and VarBeginRender3 (projection type as a switch) match and go into the source; VarSysRes1 matches only with a redundant re-read of the shader parent, not applied. Closer: VarIsGrass1 17 from 92 (header helpers read the shifts from memory). No change: TerrainRender2 (27). Worse: FindThread3/4 (49/113), VirtButtons4/5 (751).
- Round 876 (cloud): mismatch-only round. Source: TNativeFile::Write with the unbuffered path in an else block that declares its own count (VarNativeWrite3 matched); OnBeginRenderEvent with the projection type as a switch (VarBeginRender3 matched). Throw-away variants: IsGrass through the header helpers with the z test written as z < 8 first (water test three ways), IsInRegion with the z tests as localZ < 8 first and/or the local position computed before GetSectionFlags, CreateSystemResources with the shader parent from GetSystemResource (defined before and after the function).
- Round 876 result: +2 (TNativeFile::Write, OnBeginRenderEvent), no regressions. Closer: VarIsGrass2 15 from 92 (z test as z < 8 first, through the helpers), VarInRegion2 20 from 214 (same z order, local position before GetSectionFlags); both go into the source. Worse: IsGrass3/4 (43/36: water test as return !water / if water return false), InRegion1 (214, z order alone), SysRes2/3 (269, parent from GetSystemResource).
- Round 877 (cloud): mismatch-only round. Source: ASimJPTerrain::IsGrass through the header UI-field helpers with the z test as z < 8 first (VarIsGrass2, 15 from 92); IsInRegion with the same z order and the local position computed before GetSectionFlags (VarInRegion2, 20 from 214). Throw-away variants: IsGrass return-value shapes x4 (one && expression, one || test, true only when clear, water test nested), IsInRegion with sectionZ (and localZ) taken in the z loop.
- Round 877 result: no new match (12,511 / 53 / 257), no regressions. VarInRegion4 MATCHED (IsInRegion with sectionZ taken at the top of the z loop, outside the x loop); it goes into the source in round 878, replacing the version the scoring tool had filed as limited. IsGrass stays 15 (source and VarIsGrass6); VarIsGrass5/7/8 worse (53/65/65); VarInRegion5 24.
- Round 878 (cloud): mismatch-only round, a test for as many open functions as possible. Source: IsInRegion from VarInRegion4. Throw-away variants (39 on 22 functions): IsGrass x3 (return !water, early returns), GetUIFlags x2 (lookup inside the bounds test), IsCoast x3 (land test kept in a bool), GetNext, ATarget ctor x2 (initialiser list), SetNumParams x2 (early return when unchanged), Normalise x5 (Set, zero case first), Lerp x2 (negated case first), FindThread x3 (while loop with static_cast, continue, result after the loop), TGenericFifo::Create x2, DeleteResourceAtomic (early return), FindResource x3 (if/else start, for loops), GetBoneTransformCurrent x2, Load Skin/Sprite Material, ListBox/TableBox EnsureVisibleImpl x2 each (iterator declaration order), PGUIPanel::Pack, IncreaseVertexCacheTStamp.
- Round 878 result: IsInRegion matched from VarInRegion4 (12,512 / 53 / 256), no regressions. None of the 39 throw-away variants improved on its function.
- Round 879 (cloud): mismatch-only round, variants only, no source changes. Throw-away variants (48 on 24 functions): ListBox/TableBox EnsureVisibleImpl x3 each (first-row test order, for loop to end, copy-initialised iterators), SobelDualEdgeMask x3 (row indices, inline max), SetEdgesZero x2 (half sizes first, loops on the end values), Split x3 (scale type and declaration order), Tendrils ctor x3 (direction computed before the allocation), CopyRegion x2 (width/height locals), GetNext x2 (if/else visited test, counter in the for), EnumerateDeviceCallback x2 (keyboard case first, if/else on the type byte), EnumObjectCallback x2 (key name through a local/reference), ProcessRepeats x2 (while with continue, for counting the timer down), FindThread x2 (found after entering the section, while loop), Invert (source read into locals), CreateTask (root through GetRoot), Push x2 and GetLocalMatrix x2 (switch on the mode), TLightingNode Render (old ambient colour saved first), Load Skin/Sprite Material x2 each (store in the then-branch, work inside if (material)), TDImpMaterial FileRead x2 (size locals declared first), GetBoneTransformCurrent x2 (count test reversed, skeleton local), SafeGetHeightPositionSet x2 (clamp nesting), IncreaseVertexCacheTStamp x2 (increment then zero test).
- Round 879 result: no new match (12,512 / 53 / 256), no regressions. VarTend1 MATCHED (Tendrils ctor with the direction computed before the allocation). Closer: Sobel 222 (inline max), CopyRegion 432 (size locals), EnumerateDeviceCallback 611 (keyboard case first), ProcessRepeats 181 (while with continue), SafeGetHeightPositionSet 150 (separate ifs), ListBox / TableBox EnsureVisibleImpl 24 / 6 (end != it). TLightingNode::Render with the ambient colour saved first counts fewer bytes but has the wrong order, so it stays as it was.
- Round 880 (cloud): source changes from round 879's best variants: Tendrils ctor (match), SobelDualEdgeMask, CopyRegion, EnumerateDeviceCallback, ProcessRepeats, SafeGetHeightPositionSet, ListBox / TableBox EnsureVisibleImpl. Throw-away variants (9 on 6 functions): ProcessRepeats x2 (entry by reference, timer through the array), SafeGetHeightPositionSet (if / else if per axis), ListBox / TableBox EnsureVisibleImpl (end declared first), GetNext (return this after marking visited), Split x3 (operand order of the random offset).
- Round 880 result: +1 (Tendrils ctor); 12,513 matched / 48 open / 260 limited, no regressions. VarSplit4 MATCHED (m_fRoughness * scale * GetFloat2() on both axes) and goes into the source in round 881. verdict.py filed ListBox / TableBox EnsureVisibleImpl, CopyRegion and EnumerateDeviceCallback (register choice). Worse than the source: Repeats3/4, SafeHeight3, ListVis6, TableVis6, GetNext3.
- Round 881 (cloud): source: ASimJPRiverGeneration::Split from VarSplit4. Throw-away variants (10 on 8 functions): IsCoast through !IsLand(...) (VarCoast4) and with IsLand defined in the same file before it (VarCoast5: the original's neighbour tests read GetHeight through [ecx+0x28] and materialise the bool, as IsLand does), Push / GetLocalMatrix with the quaternion mode tested apart from the Euler modes (x2 each), GetNext leaving the loop with break, GetUIFlags with two separate bounds returns, IsGrass falling through to the final return false when the block is water (the original's water exit is the function's last block), Lerp with dot < 0 tested first (AsVector4 defined in the file so it inlines, unlike round 878).
- Round 881 result: +1 (ASimJPRiverGeneration::Split); 12,514 / 47 / 260, no regressions. IsCoast: the original inlines IsLand for the centre and each neighbour (heightfield GetHeight through [ecx+0x28], the bool materialised, then movzx / test); with IsLand defined before IsCoast but not inline it is still called (VarCoast4/5 168 bytes, as the source). Lerp with dot < 0 first: same bytes as the source. Push / GetLocalMatrix with the quaternion mode apart: 374 / 322 as the source. GetNext with break: 27 (source 24). VarIsGrass12 / VarUIFlags6 copied no flag constants, so they read them from memory and were not valid tests.
- Round 882 (cloud): variants only. IsCoast with IsLand as an inline definition before it (VarCoast6); IsGrass12 and UIFlags6 again with the flag constants defined (VarIsGrass13, VarUIFlags7), plus round 869's UIFlags1 / UIFlags2 shapes with the constants (VarUIFlags8/9; the 869 copies had none either); ListBox / TableBox EnsureVisibleImpl with the first-row test through the Iterator operator== (VarListVis7, VarTableVis7).
- Round 882 result: no change; 12,514 / 47 / 260, no regressions. IsCoast with IsLand inline before it (VarCoast6): 145 bytes against the original's 168; IsLand now inlines, but the original has one shared return-false block and one shared return-true block that the neighbour tests jump into. IsGrass13 29 and UIFlags7 134, both worse than the source; UIFlags8/9 19, ListVis7 24, TableVis7 6, the same as the source. The user chose to keep testing the open functions rather than file the register-only ones as limited.
- Round 883 (cloud): variants only. IsCoast with inline IsLand in five shapes: one if around an or-chain (VarCoast7), one return expression (VarCoast8), the round 882 shape and the or-chain with IsLand defined after IsCoast, where the original DLL places it (VarCoast9/10), and a bool flag set by an else-if chain (VarCoast11). GetUIFlags with the two bounds tests as one negated condition (VarUIFlags10) and through a bool (VarUIFlags11). SetNumParams with an early return and the new array as a conditional expression (VarNumParams4), and through a local pointer (VarNumParams5). Then the source of 27 open functions unchanged under -O1 and -O3 (.cpp.flags), to test whether another optimisation level gives the original's registers or order: TStamp10/11, Norm33/34, Invert2/3, CreateTask2/3, LoadBuffer4/5, FindThread8/9, Fifo3/4, Dump3/4, FindRes4/5, BoneCur5/6, DelAtomic4/5, TargetCtor4/5, PanelPack3/4, Sobel4/5, EdgesZero1/2, TendrilNext4/5, IsGrass14/15, UIFlags12/13, Repeats5/6, VirtualButtons2/3, MouseEvents3/4, Lerp4/5, Push5/6, LocalMatrix3 (-O3), LightRender1/2, SafeHeight4 (-O3), NumParams6/7, CreateIcons1/2.
- Round 883 result: no score change (12,514 / 47 / 260), no regressions. IsCoast MATCHES with IsLand `inline` and IsCoast as one if around the neighbour or-chain (VarCoast7, IsLand before; VarCoast10, IsLand after; the exported IsLand still matches); Coast8 152, Coast9 145, Coast11 251. UIFlags10 19 (as source), UIFlags11 118. SetNumParams through a local pointer 90, ternary 110 (source 111). -O3 gave the same bytes as -O2 for all 25 valid flag tests; -O1 was worse for most and smaller but never matching for Sobel, SetEdgesZero, LoadBuffer, GetBoneTransformCurrent (rep movsd for the matrix copy where the original copies by hand), Push, TLightingNode::Render, SetNumParams. VarInvert2/3 built the no-argument Invert, VarFindRes4/5 did not compile (tokenizer class is file-local).
- Round 884 (cloud): source: ASimJPTerrain::IsCoast through IsLand, which is now `inline` at its place in ASimJPTerrain.cpp (no header change). Throw-away variants: the unchanged source of 30 open functions under -G5 and -G7 (CPU scheduling other than the default -G6), plus -Qunroll0 on 14 with loops, plus -O1 redos of FindResource and Invert(const TMatrix44&); FindResource with the sibling step read through the TNode base (VarFindRes10: the original null-tests the resource before reading the next link, as a conversion to the base at +4 does), as a do-while (VarFindRes11) and as a for loop (VarFindRes12); SetNumParams with the operands swapped (VarNumParams10/11) and early return with if / else stores (VarNumParams12).
- Round 884 result: +1 (ASimJPTerrain::IsCoast with IsLand inline). -G5/-G7 matched nothing and were worse for nearly all 30; -Qunroll0 gave the source's bytes for 13 of 14 loop functions (SetEdgesZero 739 -> 492, but the original does unroll its loops, so not a lead). FindResource 80/83/86 with the do-while/for/TNode shapes, SetNumParams 111/112.
- Round 885 (cloud): no throw-away variants. Source: inline global operator new[] in TNewDelete.h. Evidence: the round 872 test VarArrayNew1 matched TArray<TGUIStateVarInfo>::operator= exactly and cut TArray<TPCString>::operator= from 93 to 50 differing bytes (the original's `new T[n]` for a class with a destructor calls tmalloc(size, 0, -1) directly; without a declared operator new[] ours calls the out-of-line global operator new). Run regress.py --who TNewDelete.h.
- Embedded compiler records (checked again 2026-12-18): all 270 object records in the 18 _inst DLLs read build 020125Z with -O2 and no -G option, the same flags as ours, so a flag sweep cannot reproduce the remaining register/order/layout differences.
- Round 885 result: +1 (TArray<TGUIStateVarInfo>::operator= through the inline operator new[]); TArray<TPCString>::operator= 105 -> 62 bytes off (what is left is where the null case of the inline TPCString assignment is placed in the copy loop); no regressions, only PPropertyParser and TGuiInterface objects changed. The user chose to file the register / order-only functions: 18 rows in COMPILER_LIMITED.md ("Compiler build wall"); the long TGUIPropertySpec ctor stays open because a row for it would also file the copy ctor. Counting check: the variant history defines many more forms than the first evidence table counted (VarBSteerSer1, VarIcons1/2, VarLight1, VarTerrainRender1 and others), and CreateIcons is order-only once unrelocated displacements are ignored (the only real difference: the original reloads the managed pointer from the stack before Delete).
- Round 886 (cloud): 5 throw-away variants, no source change. VarTerrObjA2 (TTerrainObject::Render fills pos / forward with Set: the original interleaves each component's load and store), VarBldSerA1/A2 (ABuildingSteer::Serialise with the building read into a local at the top / a reference before the subsection), VarBldDesA1 (Deserialise with the building local declared first), VarIconsA1 (CreateIcons with the managed interface pointer as a named local in a block). Note: TVector.h always defines TVECTOR_IMPLICIT_COPY, so vector copies are already the compiler's own copies.
- Round 886 result: no change; none of the 5 variants came closer (VarBldSerA1 90 bytes against the source's 30, VarBldSerA2 32, VarBldDesA1 45 against 8, VarIconsA1 the same 32 as the source, VarTerrObjA2 34 against 27). The user asked for bigger rounds.
- Round 887 (cloud): TGUIScreen::TGUIScreen written (0x13510, never in Src before): the list node is a base of its own (TNodeList<TGUIScreen>::TNode, its links point at the screen itself), TGUIInputManager is a plain interface, the ctor takes TGUIScreen::ms_widget_info (exported static) and ends with SetEnabled / SetVisible (TGUIScreen.h is shared: regress). 21 throw-away variants: IsGrass as one returned chain / one result local (A1/A2), SobelDualEdgeMask in the original's load order with pointers / row indices / a running index (A1-A3), SetEdgesZero with the edge from the smaller closeness and the closeness written as 1 - dist / half (A1/A2), TGUIPropertySpec copy ctor with source / destination pointers and the array made before the count (A1/A2), enum ctor with a named pooled string and the enumCount bound (A1/A2), SafeGetHeightPositionSet with else-if clamps (A1/A2), TQuaternion::Lerp with a TVector4 target / a member copy (A1/A2), LoadSpriteMaterial failing after the loop / one index local (A1/A2), ProcessRepeats removing through a TArray iterator (A1/A2: the original writes the moved repeat through the slot pointer and has an 8 byte bigger frame), TTextureFactory::Dump with a named line string / the count raised after the line (A1/A2: the original puts the loop's string in its own stack slot).
- Round 887 result: no new match, no regressions (PGUICore, SimJP and TGuiInterface rebuilt for TGUIScreen.h). TGUIScreen::TGUIScreen lines up except that the original inlines TArray<TGUIWidget*>::SetCapacity (tmalloc, the Min copy loop, the zero-capacity tfree) inside m_oFocusGrabWidgets.Add(0) and we call it; the scoring tool filed it on its second miss, it stays on the work list. Variants, none matched: SetEdgesZero smaller-closeness 698 (source 739), Dump count-after 237 (241), ProcessRepeats iterator 180 (181); the rest the same or worse (Lerp 147/150 vs 108, SafeGetHeight else-if 181 vs 150, IsGrass 53/86 vs 15, PropertySpec copy 218/238 vs 38).
- Round 888 (cloud): 17 throw-away variants. VarScreenCtorA1 (the TGUIScreen ctor alone in its file: does the rest of the file decide the SetCapacity inlining?); VarEdgesZeroA3/A4 (decoded from the original: the distance as a fraction of the half size worked out per column, 1 - fraction in the row loop, the smaller closeness kept on closenessY > closenessX); VarIsGrassA3/A4 (return !water / the water test as its own return false: the original's water false is a separate block after return true); VarMouseEvA1/A2 (button cases in the order the original compares them, 0 then 1 then 2); VarInvertA1/A2 (Invert(source) reads the 3x3 into locals before writing: the original keeps the source values and spills doubles instead of reloading after its stores); VarLerpA3/A4 (1 - t first, TQuaternion / TVector4 target); VarFileReadA1/A2 (byte counts declared at the top / codebook size by if-else); VarFindResA1/A2 (name test in the sibling loop condition); VarDumpA3 (count after the line and the list end read once); VarSpriteMatA3 (address mode set through the material slot).
- Round 888 result: no change, no regressions. The TGUIScreen ctor alone in its file gives the same 314 bytes: our compiler keeps TArray<TGUIWidget*>::SetCapacity out of line whatever the file holds (the original inlines it). Closer: mouse cases in order 0, 1, 2 (610, source 639), SetEdgesZero per-column fraction 699 (739), Dump list end once 237 (241); FindResource / FileRead-if-else / SpriteMat slot the same as the source; Invert locals, Lerp 1 - t first, IsGrass return shapes, FileRead counts at top worse. A scan of every built variant since round 862 found older source forms closer than the current source that were never adopted.
- Round 889 (cloud): the closest readable forms found so far go into Src (all from built variants, none uses flags): mouse ProcessEvents with if / else bodies in case order 0, 1, 2 and a default (VarMouseEvents2, round 870: 586 against 639), TISOFile::LoadBuffer reading the ISO file through the file system each time (VarLoadBuffer2, round 868: 102 against 143), FindResource with the sibling search as a do-while under if (list) (VarFindRes11, round 884: 80 against 86), TTextureFactory::Dump with the count raised after the line (VarDumpA2: 237 against 241), SetEdgesZero with the smaller closeness by a plain comparison (VarEdgesZeroA1: 698 against 739). Variants on top: VarMouseEvB1 (button = -1 before the switch, no default), VarFindResB1 (the do-while guarded by the resource). The flag variants that came closer (-O1 for SetEdgesZero, Sobel, TLightingNode::Render, CreateTask, Invert, TStamp) are not usable: the flags are already the original's.
- Round 889 result: no new match, no regressions; the five adopted forms built as expected (mouse 586, LoadBuffer 102, FindResource 80, SetEdgesZero 698, Dump 237); VarMouseEvB1 / VarFindResB1 the same as the new source. Evidence review for all 28 open functions in after889\EVIDENCE_REVIEW.md.
- Round 890 (cloud): the user filed group A of the review (14 functions, COMPILER_LIMITED.md "Compiler build wall, second set"). Groups B (the TPCString assignment null path: TArray<TPCString> copy and both TGUIPropertySpec constructors) and C stay on test. Variants: VarSpriteMatC1 (texture set up in the branch where the read succeeds, return false in the else), VarInvertC1 (cofactor operands in the original's load order), VarIsGrassC1 (water test as an if / else returning from both branches). Header test for group B (the user asked for it): TPCString::operator= in TPString.h now takes the new pointer from its local (`m_pPooled = p; if (p) p->m_iRefCount++;`) instead of re-reading o.m_pPooled, to see whether the null-path block moves in the TPCString copy loops; if matched functions move, it is reverted and the three are shelved.
- Round 890 result: group A filed (12 of 14; the two template SetCapacity copies cannot be matched by a row). The TPString.h test made group B worse (TGUIPropertySpec copy ctor 38 -> 149, enum ctor 55 -> 116, TArray<TPCString> copy 50 -> 106) and lost 25 matches (the out-of-line TPCString::operator=, PProperty / TGUI*Info / TLocaleInfo assignments, the SetName family), so the original's inline re-reads o.m_pPooled. VarInvertC1 296 (source 315); VarIsGrassC1 36, VarSpriteMatC1 204 (worse).
- Round 891 (cloud): TPString.h back to the round 889 form (regress); the five rows the scorer auto-filed on the round 890 test build are taken out with it. Invert(source) takes the cofactor operand order of VarInvertC1 (296 against 315). VarInvertC2: all nine cofactors worked out before the determinant test.
- Round 891 result: all 25 matches back with TPString.h restored, no other change (12,516 / 12 / 292). Invert(source) built at 296 (the scorer filed it on the changed attempt; it stays on the work list). VarInvertC2 366. Group B shelved (COMPILER_LIMITED.md section).
- Round 892 (cloud): proposal Tools\proposed\limited_template_rows (verdict.py: a row can name a template member by its mangled name; only the two SetCapacity copies and the TPCString array copy change, to limited; their mangled names are now in COMPILER_LIMITED.md). Variants: VarSobelC1 / C2 (running row index, above += 21, a column index counted beside x, as the original indexes the source; C1 with an element index per row), VarFindResC1 (the do-while form with the sibling step through the TNode base).
- Round 892 result: no change. VarSobelC1 226 / C2 245 (source 222), VarFindResC1 98 (80). A row only moves a function that is open or matched, so the limited_template_rows proposal changes only the two SetCapacity copies (PROPOSAL.md corrected).
- Round 893 (cloud): the user asked to exhaust the untried ideas on group C, then file what is left. Variants: VarIsGrassD1 (building, road and water each their own return false), VarIsGrassD2 (early returns for off-field and no-grass), VarSafeHeightD1 (TMath::Max / Min clamp), VarSafeHeightD2 (both upper limits worked out first), VarSpriteMatD1 / D2 (texture counter unsigned int / unsigned short), VarFindResD1 (match kept in its own variable, loop ends back at the first sibling), VarFileReadD1 (codebook size stored first in every image case).
- Round 893 result: no new match. VarSafeHeightD2 147 (source 150), VarIsGrassD2 16 (15); the other D variants the same or worse (IsGrassD1 66, SafeHeightD1 162, SpriteMatD1 200 / D2 213, FindResD1 210, FileReadD1 237). With the accepted limited_template_rows scorer the two SetCapacity copies are limited. The user's rule: group C exhausted, so its 9 functions are filed (COMPILER_LIMITED.md "Compiler build wall, group C"). What stays open: CeilToInt / FloorToInt (deferred by the user).

## Session 2026-12-23 (Opus sessions, rounds 907-918)
- **Unit attributes.** The 16 `const char*` overloads of `AUnitFactoryUnitType::GetUnitAttribute` have no callers in the original: they
  are inline. A component reads its values with `AUnitFactoryUnitType::GetUnitAttribute(m_x, "Name", properties)`, in a file that defines
  TOSHI_STRING_ASSIGN_NOT_INLINED (the string destructors are called out of line there).
- **Save functions name members.** `data.PutValue("Name", member)` gives type and name; tag it `// name: string "Name"`. Round 916/917: 144
  members. Several enum values go through one shared `int value;` in Deserialise. The return value of the base call is often kept
  (`bool saved = Base::Serialise(data); ... return saved;`).
- **Getters without callers.** An exported getter that no other function calls is inline in the class (`__declspec(dllexport)`). When one of
  our matched files still calls it, use `#ifdef <MODULE>_EXPORTS` declaration / `#else` inline.
- **Singleton before arguments.** The original loads the object of a call before the arguments; ours does the same unless the argument is
  worked out into a local first.
- **switch bodies** are emitted in reverse source order (write the cases ascending); an if / else-if chain keeps its test order.
- **Overloaded virtuals** are laid out in reverse declaration order (ASteer::Imp_Create, r918). Compare the slot index of one call.
- `TPCString x = pool->Get(..)` builds in place, `TPCString x(pool->Get(..))` makes a temporary and a copy.
- `name->Method()` (TPCString operator->) puts the empty-string path out of line at the end; `GetCString()` tests it first.
- `unit == 0 ? 0 : unit->x` with the null path first is the inline `AUnit::GetUnitFromProxy(proxy)`. Loops over proxy arrays use it.
- A leftover store of the end iterator in a list loop: compare with `Toshi::TNodeList<X>::Iterator(list.End())`.
- `x == y` and `!x` are predicted unlikely; `cond ? true : false` gives branches with separate returns, a bare comparison gives `setcc`.
- `delete p` calls ~X and tfree only when the destructor is visible; otherwise it goes through the vtable.
- Pointers to members of classes with several bases are 8 bytes; temporaries get their stack slots in source order.
- `AQualities::GetValueCapped` = `TMath::Min(GetValue(type), 1.0f)`, inline. By-value `GetPosition()` is steer slot 0x38, by-value
  `GetFacingDir()` slot 0x40; the by-reference overloads are 0x34 / 0x3C.
- **Check every offset comment after a member changes size.** Turning ACamera's `int` at 0x10C into `float[3]` without removing the two
  members it covers moved every camera class by 8 bytes and lost 47 matches in round 917.
- **`-Op` signs** (deferred, do not attempt): `fistp dword` (NOT `fistp qword` with fnstcw / fldcw, which is a plain
  `static_cast<unsigned int>(aFloat)`), `fstp [x]` + `fld [x]`, `fstp xw[esp..]` + `fld xw[esp..]` (80-bit spill),
  `jcc +2; jmp`. About 1,300 of the unwritten SimJP functions have one.
- Open: the TManagedPtr temporary of `GetGUIInterface()` (84 callers). The original reloads the pointer and keeps `mov [esp],0`; twelve
  shapes (rounds 914 and 915) did not reproduce it. The same extra store appears when a local TManagedPtr is set to 0 (AFlock and
  ADiseaseManager Deserialise).

## Session 2026-12-23, rounds 920-925
- **Look for `COMPILE ERRORS` in every scoreall output, and `compilation aborted` in ALL.txt.** A function whose file did not compile
  drops out of the total but keeps its old tracker row and is not listed as lost. Round 922 broke AGUISystem.cpp unnoticed for four rounds; a file that stops at a
  missing header (AApplicationMisc.cpp) is not listed by scoreall at all.
- **New `-Op` sign: `fchs` followed by `fadd` / `faddp`** (x - y worked out as x + -y). No function without another -Op sign matches with
  it (33 are unwritten), so AWeatherManager GetMonth / InitLightRain / InitHeatwave / UpdateLightRain and AUnitVehicle::Imp_UpdateAesthetics are
  deferred too, not open. `test r,r; jcc +2; jmp` without any
  floating point: 0 matched, 55 unwritten, 23 open. No source form found yet, cause not proven; leave those for last.
- A leftover `mov [esp],end` in a list loop: `Toshi::TNodeList<X>::Iterator(list.End())` in the comparison. No such store: plain `End()`,
  or both iterators made before a `while`.
- `delete node` with `push 1; call ??_G` needs a user-declared destructor on the node type; `call ~X; tfree` needs a visible body.
- `je +n; ...; ret` against our `jne far`: turn the condition round and put the short case first (AAnimatableObject, ATurretComponent,
  AVisitorInterface, round 922). Shared `return 0` at the end: put the body inside the `if`.
- `return (flags & X) != 0;` and `if (flags & X) return true; return false;` differ in every function that inlines them: a function that
  tests the flag itself may need the other form than its inline callers.
- Proxy to unit: `proxy.Get() == 0 ? 0 : proxy.Get()->m_pUnit` gives `test; jne; xor; jmp` (null first), `p ? p->m_pUnit : 0` does not.
- An object expression through an inline getter (`GetAnimatableObject()->PlayAnimExplicit(..)`) is loaded before the arguments, a direct
  member after them.
- A callee in the same file is inlined even when it stands below its caller (DeleteTargetFromList): use another file (lesson 6).
- ASteer slots: GetPosition by value 0x38, by reference 0x34; GetFacingDir 0x40 / 0x3C. The `Command_x` functions are inline and call
  `Imp_Command_x`.
- Lists whose type has the node as a second base test `IsEmpty` with a null check (`test; je; lea +n; cmp`): AMiniGameState::Target, APhoto.
- `cond ? 500.0f : 200.0f` as an argument: ours moves it through a general register, the original loads it with `fld dword`; with a
  double constant ours uses `fld qword`. Open (ShotTarget, AAnimatableObject::PlayAnim twice).
- Open: `TManagedPtr = const TManagedPtr&` reads the source before the target in the original (4 AMiniGameState functions); ours the
  target first. One change in TManagedPtr.h, to be tested with regress.py.

## Session 2026-12-23, evening (rounds 928-935)
- **if / else-if chain or switch (open).** VarShapes in round 932, the same bodies written five ways. A chain (`if (x == 0) {..}
  else if (x == 1) {..}`) gives `je; je; je; ret` with every body far; a `switch` mixes bodies between the compares (`cmp 1; jne; body;
  cmp 2; jne`), with or without `default: break;`. AAmbientSoundManager Update2DSound / Init2DSounds / TurnOff2DSounds have the
  compares of a chain, and TurnOff2DSounds matches as a chain (round 933); in the other two our body of
  case 0 comes second, the original's last. Source form of that order unknown.
- **Base order of list nodes.** next / prev / list set before the TObject constructor: `class X : public TNodeList<X>::TNode, public
  Toshi::TObject` (AFlock, ATrigger, ARoadPoint, ASafariPoint, ASafariAnimationLink, AMusterDinoType); after it: the other way round.
- `push 0xNN` against `push 0xMM` at a `new`: our class has the wrong size (AMessagePopupState 0x58 -> 0x78).
- A vtable with one slot and no GetClass is not a TObject (AOptions, AActionPoint, ASimJPTerrainPreview, ADNAItem).
- `TPCString` / `TLString` `operator=` and destructor called out of line: `#define TOSHI_STRING_ASSIGN_NOT_INLINED` before the includes.
  Their comparison is `!(a == b)` on the pointers; `a != b` goes through the characters.
- TMap = a TSortedArray of TMap_TPair; a lookup makes a temporary pair whose constructor assigns the key.
- A type getter the original writes out (`GetTypeInfo(m_ucType)` then `test byte [eax+4],1`) is the inline IsMale, not a call of the
  owner's own getter.
- A polymorphic class whose list node sits at +4 is `struct X : public TNode { virtual ~X(); }`: the compiler puts the vptr first.
- ALL.txt over 400 MB cannot be staged. 281 MB of it were .rel listings of inline exports repeated in about 1,100 files.
- C runtime calls with a `fstp qword` argument (0x730f70, 0x730f7c): fabs and atan2 on doubles, the result cast back to float.

## Session 2026-12-24 (rounds 936-943)
- **A "regalloc" difference at the first instruction is normally a call or an inline that differs.** 14 spellings of
  AUnitInfoState::OnActivate in one Var file all gave the original's register; ours differed because it called GetLocation(), which is
  inline there. Order of work: compare the set of called functions, then diff with the registers renamed. Of about 425 open functions
  with the same callees only 21 differ in nothing but registers.
- `delete p` expands to `~X(); tfree(p)` when the class is exported as a whole (`class __declspec(dllexport) X`), and calls the
  `??_G` / `??_E` helper when it is not. An exported destructor in the tracker means the class-level export.
- SimJP always calls the TLString destructor out of line: `#define TOSHI_LSTRING_DTOR_NOT_INLINED` before the includes.
- An early return stays next to its test behind an inline function that returns bool (IsValid, IsDinosaur); after `== constant` or `!p`
  it moves to the end of the function.
- SimJP reads members of the DLL classes directly: PGUITableBox / PGUIListBox::GetItemData, PGUIMenuTree::IsInvoked,
  TGUIWidgetAction::SetEnabled, PGUISliderBar::SetMaximumValue. They are inline in the header for importers only.
- An exported array and an exported pointer have the same decorated name (`...2PAEA`). `mov reg, [import]` followed by an immediate use
  of reg as the data means an array (TSystem::ms_aScratchMem, ACheatActivator::m_aAllCheats).
- `GetUnitAttribute(out, a, b)`: the original makes the string of `a` first, and the section ("Traits", "Animations") is the last one.
- A list whose end pointer lies 4 bytes before the list belongs to a type with a virtual table before its node: include the header of the
  type in the file that holds the constructor, or ICC takes the node as the start of the object.
- **Size of ALL.txt.** Every inline export of an included header is compiled, dumped and listed again in each file: about 3.9 KB each.
  Count them with `clang -E` (the word `dllexport`) before a round; about 108,000 for SimJP is the limit for staging. Remove includes a
  header does not need (a forward declaration often does), put small functions into an existing file of the class.
- A clang pass whose known errors are filtered by a word (TTask, AFSM) also hides new errors that contain it: two files of 941 failed
  that way. Compare the error list with that of the last round instead.
- A small inline that one file calls and another inlines (AVisitorTypeInfo::GetFlagConstant) needs a `*_NOT_INLINED` macro in the file
  that holds the exported callers.
- **Each `? :` keeps its own `return false`; `if` blocks share one** (19 spellings, VarScript round 942). `if (!dead) { return n > 0 ? (flag ?
  true : false) : false; } return false;` gives three separate `xor eax,eax; ret`, the same with `if (n > 0) { return flag ? true : false; }
  return false;` only two. `a && b` in a return gives one for the first test and one for the rest. Three `if (!x()) { return false; }` in a row
  keep each return next to its test. This is the form of AUnitDinosaur::IsOrderAllowed_Subdue / Analyse / Heal / Retire.
- ICC instantiates `~TNodeList<X>` where clang does not: a file that uses such a list as a member needs the header of X.

## Session 2026-12-24, second (rounds 944-951)
- **Steer positions are returned by value.** A virtual call at slot 0x38 of ASteer is `TVector3 GetPosition()`, 0x40 `TVector3 GetFacingDir()`; the
  overloads with an out parameter are 0x34 / 0x3C. `Toshi::TVector3 position = steer.GetPosition();`.
- **TPCString to TCString:** `name.GetCString()` gives `jne; mov empty; jmp`, `*name` and `name->` give `je far; add reg,4` with the empty string at the
  end of the function (34 against 14 of our matched functions). `name.IsEmpty()` gives `jne; mov eax,1; jmp`.
- **ICC emits the bodies of a `switch` in reverse order of the cases.** A jump table whose entries run downwards is a switch written upwards (AWallBlockPath::GetExits).
- **Destructors.** The vptr stored first: a written-out `virtual ~X()`. No vptr store: the implicit one. `test; je` before the delete: plain `delete p;`.
  A doubled `je; je`: `if (p) { delete p; }`. The base class's destructor called out of line: the two destructors are in different .cpp files;
  an indirect call through the import in ours means that the base destructor is not declared.
- **List nodes deleted with `push 1; call ??_G`** have a written-out empty destructor (`~Node() { }`).
- A class-level `__declspec(dllexport)` and one on a member exclude each other; the member loses its own.
- A member of ours named like one of the list node (`m_pNext`) hides the node's and changes the list functions (ABlockPathNode).
- Filling a text in place: `[data + 0xC] + 4` without a test for an empty string is TLString::GetVolatileString (name: guess), not GetLocalisedString.
- The sizes in function_tracker.csv run to the next export and include unexported helpers behind a function: many "large" functions are short.
- Identical code with other registers comes from another source form, not from the place in the file: of 314 groups of functions that agree with the
  instructions in SimJP.exe, 304 have the same registers in every member.
- `cmp al,1` on a bool: the source compares with `== true` / `!= true`, or calls an inline function that does.
- **Base order of list nodes.** Node links written before the call of TObject's constructor mean `class X : public TNodeList<X>::TNode, public TObject`
  (AFlock, ARoadPoint, ASafariAnimationLink); links written after it mean TObject first. The layout is the same both ways (evidence: APhotoObjective, round 950).
- **Exported and inlined.** A member that is inlined at its only call and also exported needs `__declspec(dllexport)` on its declaration; with a bare
  `inline` definition no file emits it, and the tracker keeps the old "matched" (ADinoList::GetNumExistingPopulationDinoTypes, missing in rounds 940-950).
  scoreall.py does not report such a loss: compare the names in ALL.txt with the matched rows after removing or changing an inline.

## Session 2026-12-24, third (rounds 952-958)
- **"regalloc" with a structural distance of 0 is a source spelling.** The same instructions get another callee-saved register when the source is written
  another way. Forms that gave the exact registers: one boolean return (`return a && b && c;`, last term `(!dead ? true : false)`; the assignment of a local
  inside the condition: `(c = Get()) == 3 || c == 2`), `if (p == 0 && (n > 2 || force)) { }` instead of an early return, `else if` instead of `return;`,
  a local for a float argument before the call, `if (a == 0 || b == 0) { continue; }`, a getter called twice instead of a local.
- `x == c ? 0 : y` gives `jne; xor eax,eax` in line. `Mode m = a; if (m == 1) m = b;` gives `jne` over the load in place. A ternary or `if (x == c) return`
  moves the body to the end of the function; a `switch` keeps the compare of its case in line.
- `while (!list.IsEmpty()) delete list.RemoveHead();` reads the head again after the test.
- **Exported as a whole.** `??4`, `??_F`, an implicit copy constructor or implicit destructor in the export table: the class has a class-level
  `__declspec(dllexport)`. `??_F` needs a constructor whose arguments all have defaults.
- **String code called out of line**: defines before the includes of a .cpp: TOSHI_STRING_ASSIGN_NOT_INLINED (TPCString / TLString assignment and dtor),
  TOSHI_LSTRING_DTOR_NOT_INLINED (TLString dtor only). `mov [x],0; lea; push; call` for a map key: `TPair pair; pair.key = key;`.
- **Class facts.** TTask = TObject + TRefCountBase + TNodeTree<TTask>::TNode + 8 bytes (0x24). TGenericEmitter is int-aligned (a char[12] made it 0x22).
  AUnitOrder / AUnitOrders are a TNodeList node and list. ASteerTraits::operator= is an inline MemCopy of the object. AParamNamedTypeArray holds two
  TSortedArrays and is no TObject. AParkManager 0x38 and AScriptMoveManager 0x04 are TArrays of pointers.
- TU split: the AFadeDist::SetFadeData overloads live in different files; AGameController::Serialise must not see GetParkManager's body.
- **Large repetitive functions** (command maps, behaviours, dialog fields, options, sounds, drives): read the strings and constants with a script and
  write the calls from that table; one round gave about 30 functions of 500 to 7,000 bytes.
- Save files: `ASaveData::GetValue(name, value, default)` is the inline with the label test; versions come from GetClassVersionMajor / Minor(m_sClass).
- **Written but "not written yet"**: compare the decorated names our objects contain with the todo names that share class and function name. A wrong access
  level, `struct` for `class` or a missing `virtual` hides a finished function from the scorer (round 958: 14 access levels).
- `virtual const ACamera& operator=(const ACamera&)` is a virtual of ACamera (slot 51) that every camera class overrides.
- A member renamed in a header of a DLL needs a search through every folder of Src, not only SimJP.
- **TManagedPtr solved in a Var file (round 958, forms H and T of 20).** The reload of the pointer before Delete appears when the count is decremented through the
  TRefCountBase part of the object: `TRefCountBase& count = *m_pObject; if (--count.m_iRefCount == 0) m_pObject->Delete();` gives the original's
  `mov edx,[esp]; test; je; je; mov eax,[edx+4]; dec; mov [edx+4],eax; jne; mov ecx,[esp]` exactly. The natural source is a small inline member of TRefCountBase
  that decrements and returns the count. A pointer to the base (instead of a reference) adds a null test and is wrong.
  Cause: ICC knows that a 4-byte local cannot overlap [pointer + 4], but not that it cannot overlap the count of an object it only sees as TRefCountBase.

## Session 2026-12-24, fourth (rounds 959-965)
- `switch`: the tests come out in the order of the cases, the bodies in the reverse order. An extra `jmp` after the tests is an explicit empty `case N: break;`.
- `push &ret; call [vt+0x38]` is GetPosition() by value, not GetPosition(TVector3&). Same for GetFacingDir (0x40) and GetVelocity (0x48).
- A call evaluated before the float of `GetX()->m_f = expr`: an inline setter.
- `lea edi,[this+listener]` before FindNamedChild: the ConnectButton helper.
- TNodeList loops: `mov [esp],end` stores mean `it != Iterator(list.End())`; no store means `it != list.End()`. `mov esi,ebx; test; je; mov esi,[ebx+4]` before a
  removal means `Iterator next = it; ++next; ...; it = next;`.
- A self-assignment check inside an inlined struct copy means a hand-written operator=.
- AInputHandler is not exported but has its own static m_sClass (0x8b0180). Without the declaration a reference binds to TTask::m_sClass.
- `mov [esp],fn; call 0x730fc0` for a function that is only `ret`: a static object with an empty inline constructor and an empty
  destructor, probably ADebugProfile. Ours calls its constructor, so that one has to go into the class (CreateInteriorNetworks, ProcessTemptations, GetHighestTemptations, ProcessUnknowns).
- A static TMatrix44 filled by 16 immediate stores: TMatrix44::Set is inline there. The .cpp defines TOSHI_MATRIX_SET_INLINED. In the same way TOSHI_LSTRING_ASSIGN_NOT_INLINED keeps the
  TLString assignment out of line.
- Weighted random choice = `ARandVector<int>` (type of the exported AInteriorPath::sm_oNextPathsRandVector); its Add has an if / else with two stores.
- ICC instantiates the destructor of a TNodeList member as soon as the class is used: the header needs the full node type, a forward declaration fails (AUnitBuilding.h, round 963).
- An exported function without any caller in the binary is an in-class inline (`callers.py` count 0): GetController / CreateNewStaff, AGeom::SetTransform, ASteer commands.
- `size` in function_tracker.csv runs to the next export. Unnamed functions in between make many "large" functions small.
- `-Op` signs, skip these: `fistp dword` (2026-12-30: not fnstcw / fldcw with `fistp qword`), `fstp [x]` + `fld [x]`, fstp xword, `jcc +2; jmp`.
- Evidence for compiler-limited: AUIDMap Exists / RetrieveTempPtr (12 spellings in VarBuckets.cpp), ADiseaseManager::Deserialise `proxy = 0` (6 spellings).
- Bugs of the original that were kept: BlendInOutTransition::Deserialise calls PutValue("Length"); AOptionLogic::GetCurrentOptionMax seems to call itself.

## Session 2026-12-25 (rounds 966-973)
- TArray::SetCapacity(0) calls Clear(); with that it is inlined into Add as in the original (rounds 969-970).
- TArray::Add is `T& slot = AddEmpty(); slot = value;` and TSortedArray::Add ends in `(*this)[position] = value;` (VarInit.cpp, rounds 971-972). Confirmed for all files in round 973 (10 functions, none lost).
- `#include "TNewDelete.h"` goes before TArray.h, or tmalloc / tfree become cdecl calls and the frame grows by 8.
- The same vector constant loaded twice from the import table: `#define TVECTOR_IMPLICIT_COPY` before the includes, vectors in the initialiser list (972: matched constructors).
- `mov [m],0` next to `xor reg,reg` stores: that member is a float.
- Temporaries at the other end of the frame in two blocks: `if / else` against early return. The first block of an if / else gets the higher addresses.
- An exported constructor or getter the callers fill in directly belongs in the class (ADebugProfile, TOrderTable::GetNumRendPackets).

## Session 2026-12-25, second (rounds 974-976)
- `jcc L; jmp L2; L:` is a likely sign of `-Op` in SimJP: matched functions 20 of 10,748, mismatches 146 of 556, limited 31 of 301, unwritten 793 of 1,069; almost none in the DLLs.
  Counts unmatched / matched of the others: `fld/fstp xword [esp+n]` 428 / 0, a float stored and loaded back from the same slot 815 / 2, `fistp dword` 255 / 2,
  `fst dword [esp+n]` 215 / 0. A correlation, not proof. The functions left alone for it: Notes\WAITING_FOR_OP.md.
- A non-template overload `TMath::Clip(int&, int, int)` next to the template takes over the calls that need the inline template. Writing `Clip<int>` was not enough
  for ModifyEntryFee (round 976 still calls the import).
- Making one overload inline changes every caller: FindLocaleInfo(const TPCString&) inline lost FindLocaleInfo(const char*), which calls it out of line in the original.
- A call to an unexported function or template instantiation does verify; it is no reason to skip a function.
- An exported SimJP function that moves into the class needs `__declspec(dllexport)` there, or the export disappears.
- `delete p` written out as `~T(); FreeList::Delete(p)` = the class-level export switch in that .cpp (TOSHI_EXPORT_LSTRING, TOSHI_EXPORT_PSTRING).
- A doubled `je` before `delete[]` = `if (p) delete[] p;`.
- An implicit copy constructor shows whether members are an array (copied through `lea`) or separate members.
- AUnitVehicle 0xB4 holds the four wheels (AVisibleUnit, made by LoadWheel), not particles.

## Session 2026-12-25, third (rounds 977-982)
- `TArray::Add` is `AddEmpty(); (*this)[m_count - 1] = value;`, through operator[]. It brought back 12 functions filed as limited (round 980) and about 20 others.
- `it != Iterator(list.End())` (a temporary per comparison) gives `mov [esp],end ... jmp L; mov [esp],reg`; plain `it != list.End()` does not.
- `TArray::FindUnsorted` compares with `Iterator(this)` in every step.
- A call through the SafeDisc stub `[0xd8cec0]` is no obstacle: symcheck calls it unverified and the function still matches.
- `fstp xword [esp+n]` (10-byte spill) is a sign of `-Op`: 461 unwritten SimJP functions have it, 1 matched one.
- An empty `~X() {}` in a list node struct makes `delete` go through the deleting helper; a class-level dllexport or no destructor gives `~X(); tfree`.
- Constructors that call TLString's / TPCString's operator= or destructor out of line go into a file of their own with TOSHI_LSTRING_ASSIGN_NOT_INLINED,
  TOSHI_LSTRING_DTOR_NOT_INLINED or TOSHI_STRING_ASSIGN_NOT_INLINED. There is no such switch for TPCString's destructor.
- A new constructor or inline that other functions of the same .cpp can see changes those functions (ARoadIntersection, round 980; ADinoMoveState::OnRemoval,
  round 981): put it in a file of its own when it is called out of line.
- `if (!a) { x } else { y }` instead of `if (a) { y } else { x }` does change which body falls through when both only store a constant.
- Dividing by an int global needs `static_cast<float>(g)`; `g * m_int` (that order) gives `fld g ... fmulp`.
- A function declared with the wrong access level stays "not written" in the tracker: compare names without the access letter.
- PGUICore InitialiseStatic: the original calls TPCString::operator= out of line; ms_widget_info is protected.
- precheck.py: "SLOTS original -" (jump table), "ours -" (virtual call on a member object) and calls "only the original" that sit inside an unexported callee are
  gaps of the tool. "only the original: X" together with a declared X is usually X with the wrong access level: a real mistake.
- A null test of a pointer: ICC lays the null case out last, whether it is written `if (!p) { A } B` or `if (p) { B } else { A }`; the same test of an int keeps A first
  (ADinoMoveState::OnActivate, rounds 980 / 981).
- Constructors: `m_x(a), ... , m_oEmitter(this)` in the initialiser list when the original stores the values before the member constructors run (ADissolveState).
- A constant map or array growth shows in the constructor as an immediate (ASaveData: 10, not the default 4).

## Session 2026-12-25, fourth (rounds 983-988)
- A null test of a pointer comes out null case first with `p == 0 ? 0 : p->x`, a bool accessor, an early return or a switch; `p ? p->x : 0` puts it last.
- A doubled `je` after a null test = `if (p) { delete p; }`; one `je` = plain `delete p;`. An array whose elements have a declared ctor or dtor gets its own null test
  from `delete[]`: write it without the `if` (ASoundManager::OnDestroy).
- Deleting a node whose class has no destructor calls tfree directly; declaring an empty destructor for it costs the match (AINSTANCENODEMODEL_NO_DTOR).
- `sete` for the empty test of a list = TQLIST_FORM 2. TPointerMap / THashMap nodes delete their successor in their destructor (recursive).
- `TNodeTree::Insert` sets `m_pChild` of the parent only in the else branch; InsertFirst is another function (TTerrainShaderHAL::Create, GetShaders).
- A TVector2 pushed as two dwords = TVECTOR_IMPLICIT_COPY. Both getters called before either result is stored = `v.Set(a, b)`, not `v = TVector2(a, b)`.
- AUnitFactoryUnitType::GetUnitAttribute has int&, unsigned&, float& and bool forms: "relocation target differs" on it means that our member has the wrong type.
- ASteer has a SetPosition(TVector3&) and one for const TVector3&: passing a local or a call's result picks the other slot.
- `switch`: the tests come in source order, the bodies of all but the last case in reverse order at the end.
- `for (...; x += b, i++)`: the increments are evaluated in the order written. `-a - b` and `-(a + b)` differ.
- An exported in-class inline does not inline callees defined later in the class. A class-level dllexport must not get new members we cannot find in the export table.
- Exported inline functions without a caller in the original belong in the class body as `__declspec(dllexport)`.
- Strings: Ghidra's label names write `_` for `/`, `.` and spaces. Take the text from the DLL (`strings -t x`, show.py) or spell the path out.

## Session 2026-12-26 (rounds 991-995)
- TNodeList: IsEmpty() and Begin() read the head in the same way (the original tests once and goes into the loop).
  Begin() through `m_oRoot.Next()` cost eight matches (round 993), DeleteAll() through it cost 92, nearly all destructors (round 994); round 995 has the
  header of round 992 again. AUnitManager::DestroyAllUnits, ASafariLayingState::DestroyDecals and TGUIInterface DeleteAllTopLevelInstances /
  DeleteAllScreenInstances match only with the changed forms, so their source differs in some other way. Test a list header form in a small Var file
  that also holds a destructor and an IsEmpty() + loop function, never in the shared header.
- A loop that steps with a null check is a `TNodeList::Iterator`; `setne; test` = one Begin() != End() comparison shared by two loops.
- `TPCString::operator*` / `->` and `GetCString()` give different code for the empty string.
- The receiver is loaded before the arguments: an inline accessor or a local was called first.
- A result copied from one stack slot to another = declared first and assigned later (`TVector3 v; v = a - b;`); an initialisation has no copy
  (TMath::SphereIntersectionDynamic).
- A string destroyed before the last message of a function lives in an inner block.
- Overloaded virtual functions lie in reverse order in the vtable: a call one slot off = the other overload (ASteer::GetFacingDir by value).
- The last lines `if (!X) return false; return true;` and `return X;` differ.
- A `static const` that shows as an immediate: the function is in the .cpp that defines the constant (ASimJPTerrain::s_uiWater); a load from memory: another .cpp.
- `TCString x = TFile::ConcatPath(a, b)` leaves no copy in our build, but AAttachmentObject::AttachObject, ARoadAddonType::LoadModelFile and
  AGUIRenderObject::InsertAnimatable copy the result into another string: the spelling is still open (round 995 tried `TCString x(...)`: see HISTORY.md).
- Ghidra names no string under five characters: an unnamed string address in SimJP's .rdata may be a short name ("Name", "Type"), not an encrypted one.
- `and cl,8; test cl,cl` = an inline `GetFlag(unsigned char flag)`, so the caller is in the same .cpp (ARoadPoint::BuildDecals).
- ICC 5 keeps a `for` variable in the enclosing scope; precheck does not notice two `for (int i ...)` in one scope.

## Session 2026-12-27 (round 996, cloud)
- An exported member that the original calls nowhere (Tools: no `call` to its address) is an in-class `__declspec(dllexport)` inline: every
  caller inlines it and the copy is emitted where it is used (AParkManager::IsPaused, AGUISystem::GetShader, AVisitorInterface::GetVisitorFlag).
  Count the direct calls of the original before you write a caller that reads the member.
- SimJP calls the PGUIRenderer functions through the import table (`call dword [imp]`): a SimJP file that calls one needs
  `#define PGUIRENDERER_API __declspec(dllimport)` before PGUIRenderer.h, and the function needs PGUIRENDERER_API in the header.
- PPropertyValue::GetTPCString: the element of an array loop is the non-const one (`PPropertyValue& value = (*names)[i]`), the single
  value from GetProperty / GetRequiredProperty the const one. ADinoList::LoadDinoList is the other way round (const array).
- A class whose `delete` the original expands into `~X(); tfree(p)` is exported as a whole (AKinematicsObstructionArray).
- Wrap tests like `if (x > x + 1)` / `if (counter > counter + 0x2000)` are folded away by our compiler and kept by the original's
  (AUnitHash::UpdateTimeStamp, TTerrainSection::TickLODCounter): no spelling found, likely the compiler build.
- AFSMState::Update: our compiler turns the self-call at the end into a loop, the original's keeps the call.
- next.py's -Op tests look at neighbouring instructions only; `fchs` ... `fadd` and `fstp [x]` ... `fld [x]` a few instructions apart are
  signs too (PitchTurret, EndLoadingProgress, PlaceDecal, GetCurrentThought's `jne; jmp`).
- `fdiv` by a constant in SimJP (`fdiv dword [const]`, e.g. `PI / 180.0f`, `PI / 16.0f`) is a sign of -Op too: without it our compiler
  multiplies by the reciprocal. Round 996 lost four functions to it (AUnitBuilding::Deserialise, AVisSafariComponent CreatePath / SpawnJeep,
  the AHelicopterSteer constructor); the cloud helper opscan.py checks it.
- The scorer reads a function as not written when its access level differs (decorated `QAE` public, `AAE` private, `SG` public static,
  `KG` protected static): AVisitorInterface::TryToFindRoad and TGUIScreen::GetStaticWidgetInfo in round 996.
- A loop whose end the original computes once before a `switch` (ActivateCheat: `add ebp,0x19070` before the jump table) needs a named
  end pointer before the switch; inside each case `it != units.End()` makes our compiler add the offset again in every case.

## Session 2026-12-30 (rounds 1001-1004)
Vector copies, inline boundaries and swapped overloads. How they were found: diffs of every near miss with the naming differences removed, and
automatic spellings of the near misses compiled as derived classes in Var files (1,142 in round 1002, 1,584 in round 1003).
- **`TVector2 u; u = b;` instead of `TVector2 u = b;`**: the original interleaves the loads and stores of the copy. Exact for ClosestPointOnLine2D,
  PointVsPlane3D, DistancePointToLineSq and GetCapsuleZone in a Var file (round 1002); matched functions with `T x = y;` exist too (PointVsPlane2D).
- **Overloaded virtuals get their slots in reverse order of declaration.** TSysMesh had its two Create functions the wrong way round: the call went through
  slot 11 instead of 12 in every caller. A diff that shows `call [edx+0x30]` against `call [edx+0x2c]` is a header error or the wrong overload, never
  scheduling: GetFacingDir() by value is slot 16 and GetFacingDir(TVector3&) slot 15, GetPosition() 14 and GetPosition(TVector3&) 13.
- Inline accessors are evaluated before the other arguments. A member loaded late (`add esi,0x28` after the arguments) was read inside an inline function:
  `AUnitManager::GetUnitManager()->GetUnitType("jeep")`, not `->GetUnitFactory()->GetUnitType(GetCStringPool()->Get("jeep"))`. A member loaded
  before a later call was passed through an accessor or stands in a named local.
- A list end kept in a stack slot during a loop: a reference local, `TNodeList<X>& states = object->m_oStates;` (4 TGUIStyle functions).
- `while (!list.IsEmpty()) list.RemoveHead();` reads the head twice, `list.RemoveAll();` once.
- PGUI Pack functions read m_sWidth and m_sHeight directly; the getters return int and change the widening.
- `if (IsValid() != true) return;` and `if (IsValid() == true) { ... }` give different code (TSysShaderHAL::Invalidate). `FAILED(result)` and `result < 0` too.
- Our constant is a qword (`fld q`) and the original's a dword: the variable is a float, or the constant lacks its `f`.
- `movsx ebx,ax` right after a call that returns a short: the local is an int.
- The temporaries of several `return AParam(...)` get their stack slots in source order, so the slot numbers show which return was written first.
- `xor edx,edx` followed by stores of edx into [eax] and [eax+0xc] behind a `new`: the constructor of the list node sets a member (OuterSection, UIMesh).
- A component constructor that calls Set needs Set in another .cpp. The original's ~TTerrainSection does not unlink its base node.
- Constant divisions stay `fdiv` and `x * 2.0f` stays `fmul` in functions built with -Op, and fabs / atan2 are real calls there (0x730f70, 0x730f7c): signs of -Op.
- **TArray::Begin** is `return Iterator(*this);` (the constructor that takes the array): exact for FindUserInList, IsUnitRescued and FindDoodad in test
  copies of round 1004; the old two-return form stores m_index and m_array the wrong way round. Not in the header yet: Notes\UNSENT_1005.txt.
- Block placement: where the original has `cmp; jne; <body>` for `if (x == constant)` our compiler often moves the body to the end of the function, in
  the DLLs too, so it is no sign of -Op. A few of them match with the guard turned round (GetMappedName tests the null case first); most do not.
- AUnitFactory's `GetUnitType(const char*)` in AUnitManager is for literals; AMission::UnitSelected does the pool lookup itself (round 1004 lost it).

## Session 2026-12-30, second (rounds 1006-1009)
- **Two array loops exist**: `TArray<T>::Iterator it(array)` (the constructor that takes the array) and `it = array.Begin()` (index and array set by hand).
  Changing Begin itself lost the 58 loops over the static property sets (round 1006); write the first form in the function instead.
- `if (reader.Load(name, properties) == false)` and not `if (!...)` or `bool failed = !...`: the original's `jne; mov bl,1; jmp; xor bl,bl` belongs to a
  compared result that lives while a temporary (the file name) is destroyed. Model: ACreditsState::Load, AFossilMarketDialog::OnFocusChange.
- An exported getter that is inline in its class (`target->GetAnimatableObject()`) and the member itself can place the blocks of a function
  differently: SetAutoLinkAnimOffTarget matches with the getter. Try it for a near miss that differs only in where a `return` stands, when the
  class exports the getter and the original never calls it.
- `it != Toshi::TNodeList<X>::Iterator(list.End())` keeps one more stack slot than `it != list.End()` (an extra `mov [esp+n],reg` before the compare). For
  PProperties: `it != properties.GetPropertySet().End()` instead of `properties.End()`, whose copy shows the same way.
- `TArray(10)` followed by `SetCount(70); SetCount(0);` leaves the store of the count only in the branch for a negative capacity.
- A trivial copy constructor or assignment that the original exports has to be written out: the class-level export does not emit it. A `??_F` needs the
  class-level export and a constructor whose arguments all have defaults.
- A function can look "not written" only because its access level differs in the decorated name.
- `call X` against `call dword [X]` for a constructor or destructor of another DLL's class: the declaration lacks the import macro.
- `jcc M; jmp L` in place of one inverted jcc: about 48 near misses with one attempt, all with a float parameter or float code: a sign of -Op, leave them.
- Possible sign of -Op: the address of the same imported constant is loaded twice for two copies next to each other (APrimBox, ABuildingExit).
- `xor al,al` behind a far `je` for a flag that is saved: `x == true ? true : false` (ADiseaseManager / AFlock Serialise; not built yet, round 1010).
- `state.TransferControl(new X(...))` destroys the constructor's temporaries after the call; `X* popup = new X(...); state.TransferControl(popup);` before it.
- A pointer that is loaded before a local gets its value was a named local declared before it.
- Members stored before a list member's constructor runs belong in the initialiser list (AEnvironmentManager).
- A `static const` array whose elements the original compares as constants has to be defined in the same .cpp (AMiniRgrAttackState::sm_ceModeOrder).
- ARendererRenderObjects.cpp calls the constructor and destructor of TPriList out of line (macro TOSHI_PRILIST_NOT_INLINED in TPriList.h).
- **Empty cases are real source.** Where the original has a jump table and ours a chain of compares, the original listed the other values too
  (`case 8: case 9: case 10: break;`): NumPossibleTargets and AUnitHelicopterCommon::Imp_UpdateControl match since then (round 1010). Read the table:
  entries that point to the end of the switch are the empty cases.
- The same without a table: `cmp a,1; je B1; cmp a,2; ...; B2; B1` comes from a third, empty case BEHIND the two (test shape v8, round 1010). `default: break;`
  and empty cases in front change nothing.
- Several compares that end in one `return x`: `AParam::operator!=` and `==` are a `switch`, not a chain of ifs.
- `if (x > x + 1)` on an unsigned counter (UpdateTimeStamp, NewVisitID, TickLODCounter): our compiler removes the test in all five spellings tried
  (round 1010: local copy, `x + 1 < x`, unsigned long, an inline helper with references, turned round). The original keeps it. Open: do not retry these spellings.
- A round without header changes is built incrementally: 32 files took under two minutes (round 1010). Put header changes in a round of their own.
- Test shapes of round 1011: two cases with bodies and three separate empty cases behind them give `je B1; je B2; <epilogue>; B2; B1`; one or two give
  `je B1; cmp; jne`. The original has the first form in CheckScreenCapture, UpdatePosition (PGUIDiscMenuDialog) and nearly in RequestTargetPosition.
  Which empty cases the source had is not known, and adding some only to move the blocks is not allowed: find the enum's values first.

## Session 2026-12-30, third (rounds 1013-1017)
- ICC 5.0.1 has the old scope of `for (int i ...)`: the variable lives on behind the loop. A second `for (int i ...)` in the same block does not
  compile, and precheck.py does not see it (five files of round 1013). Name the second variable differently.
- A list's `delete` tests for null only for class types, not for a list of char pointers.
- The original's class template THashMap<K, V, Hash, Equal> is also the glyph map of TGUIFont: its Insert is a template member that stands outside the
  class body, so it is called out of line. Before writing a nested class, look whether an exported static already names the template.
- "Never called out of line" has to be checked for every caller: AAttachedTransform::Transform is inline everywhere except in the conversion operator.
  A macro before the include (ATTACHEDTRANSFORM_TRANSFORM_NOT_INLINED) keeps both.
- Sizes in function_tracker.csv run to the next exported name: the copy constructor of TGUIFont is 326 bytes, not 1,840.
- A static function in the header that the original calls as `call dword [X]` needs its import macro; TFreeList uses TOSHI_KERNEL_BUILD in the kernel and
  TOSHI_PSTRING_FREELIST_API elsewhere.
- Before a new source file is sent, list the folder on the PC: a file with the same name may exist that is not staged (TTerrainShaderHALWater.cpp).
- An inline helper that takes the key BY VALUE and gives the bucket (`m_ppBuckets[GetBucket(key)]`) reads the bucket count before the bucket pointer;
  the same expression written out, with the key by reference, reads the pointer first (THashMap, three matches lost in round 1016).
- The int constant 1065353216.0 (0x3F800000) beside `fild` of a float's memory is a quick power: `bits * exponent + (1 - exponent) * 1065353216.0`,
  read back as a float (CreateIslandShape).
- To find what is really left, follow the code from the entry point and look for the signs of -Op in that range only: the size in the tracker runs into the
  neighbour and gives false signs (12 readable functions were found that way for round 1017).

## Session 2026-12-30, fourth (rounds 1018-1021)
- **A new file can replace an old one without a word.** AFossilHuntGroundLoad.cpp (round 1014), AParticleSystemMeshes.cpp (1018) and ALocaleTags.cpp (1020)
  existed on the PC; twelve matched functions were gone, and scoreall.py said "0 lost", because it only compares functions that the build has.
  List the folder on the PC for the exact name before a new .cpp is sent, and run `python3 -I Tools/lostdefs.py Results` after every scored round.
- A vtable pointer at offset 0 and a base's members from offset 4: the base has no virtuals and the derived class declares the first one
  (AMiniGameState::Target is a ProxUnit; three functions matched at once). A class invented for "vptr plus those members" hides that.
- When only one vtable is ever stored for an object, only one of its classes has virtuals.
- `mov ebp,eax` BEHIND the test of a call's result, and the same call again at the end of the loop: `while ((pos = text.Find(c, start)) != -1)`.
- A bound that is worked out inside the outer loop, behind other statements, is a `?:` in the inner loop's condition (CreateTerrain).
- `fcompp` against `fcomp [mem]`: the side that is written first in the comparison is loaded last. Turn `a < b` into `b > a` to swap them.
- `fsub qword [literal]` in ours, `fsub dword [static const]` in the original: a double (fabs) in the expression; cast it to float.
- Missing `#define SIMJPTERRAIN_EXPORTS` shows as `call dword [X]` for functions of the same DLL.
- `GetHeight(int, int)` is ambiguous for ICC between the (unsigned, unsigned) and (float, float) overloads; clang accepts it.
- `mov al,1; jmp; xor al,al; cmp al,1`: an inline bool function compared with `== true`.

## Session 2026-12-31 (rounds 1022-1029): the 39 functions without a sign of -Op
- **Test shapes cost no attempt and settle most walls.** Src\SimJP\Var_<File>.cpp with `#define private public` and up to 20 spellings
  (`namespace vN { struct Shape : AFoo { ... }; }`), an incremental round of about 3 minutes, then `Tools\shapecmp.py`. Do this after every first miss.
- A Var file gives one spelling per question only if its other lines equal the original already: fix the call set and the branches first.
- ICC branches: a `switch` compares its last two cases with `jne`, the earlier ones with `je far`; `if (x == c) ... else if` gives `je far` for each. So
  `cmp; jne else` around a large first block is a `switch` with one case and a default (AHatcheryComponent::UnitExitedPath).
- Separate `if (a == true) return true;` lines give one `je` each to a shared `return true`; a `||` chain ends in `jne`.
- `if (!m_oPtr.IsValid())` gives `jne over; return`; `if (!m_oPtr)` or `== 0` gives `je far`.
- Floats: `if (a <= b) A; else B;` gives `jbe`, `if (a > b)` gives `ja`.
- **TVECTOR_USER_COPY** (define before the includes): the vector types copy member by member. Needed when a TVector3 passed by value is pushed from three
  registers and the frame has one vector more than ours (AWallLayingState::ProcessCommand).
- `255.0f * x` against `x * 255.0f`: the constant first keeps `fld x; fmulp`, the other folds to `fmul [mem]` (TGUIColour's float constructor, inline in SimJP).
- A list pointer loaded last: work out the index in a local first (`unsigned int index = ...; m_pPostList[index]`).
- The order of `mov ecx,[global]` and the first `fld` follows the order of the locals: `ASimJPTerrain* terrain = GetTerrain();` before or after x and z.
- HUD hints: `Toshi::TLocale* locale = Toshi::TSystem::GetLocale(); GetHUDState().SetHintMessage(locale->Get(id), t);` gives `add this,0x10; add esp,-8`.
- A whole else-branch moved to an inline member gave the exact registers of AWallManager::DestroyPost: too many locals in one body are a sign of a helper.
- `it != Toshi::TNodeList<AUnit>::Iterator(units.End())` leaves dead stores of the end pointer.
- `GetUnitAttribute(out, name, section)`: the original's order is ("BuildCost", "Traits").
- A shape is exact only when the jump TARGETS agree too: the one jump in which AWallLayingState::ProcessCommand differs was overlooked in the shape listing and cost its
  last attempt. `shapecmp.py` compares them.
