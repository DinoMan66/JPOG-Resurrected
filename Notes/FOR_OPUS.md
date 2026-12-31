# For Opus - functions handed off by Sonnet sessions

Sonnet sessions write the functions that are too hard for a quick attempt here instead of spending their budget on
them (CLAUDE.md "Hand-off to Opus"). Opus sessions work this list top to bottom with the same rules and budgets,
and tick entries off. One line per function:

`- [ ] Class::method | address | Src file | why handed off | what is known / tried | best lead`

Tick with `- [x] ... -> MATCH (round N)` or `- [x] ... -> parked in OPEN_WALLS.md (why)`; keep ticked lines for a
week, then delete them.

## Open
- [ ] Left of the 39 SimJP functions without a sign of `-Op` (32 matched in rounds 1022-1029, one waits for -Op) | one attempt left for each except the first; two bodies are
  in `Notes\NEAR_SHAPES.md`; test further ideas as shapes first (`Tools\shapecmp.py`):
  AWallLayingState::ProcessCommand 0x16b050: both attempts used, ONE jump differs: the road test (+0x4f2) jumps to the `return true` of the building test, ours
  to an identical one further down. Not tried: both tests in one condition (`IsBuildingFlag(flags) || IsRoadFlag(flags) == true`). (Attempts are unlimited in mismatch sessions.)
  APathLayingState::ProcessCommand 0x157410: structure solved by `switch (m_usFlags & 0xA)`; left: the original keeps playerInfo in edi and spills camera and
  roadNetwork, ours keeps all three in registers. Tried without effect: declarations at the top, a helper for the "single piece" test, `== 0`, `== true`.
  AFloraPlacementState::PlaceFlora 0x136ec0: left: at the two Clip calls the original reads the field size before the address of the value, ours after it.
  Tried: size in a local (int and float), helpers on the vector, references.
  APlayerInfo::APlayerInfo 0x1d5d20: 4 instructions, the first `colour = g_8c5908` is copied strictly one member at a time. Tried: user-defined copy, Set, members, loop,
  helpers by value and by reference. In the permuter list.
  AMusicManager::LoadMusicConfig 0x28b6a0: `it->GetName().GetName() == musicName`, `reader.Load(...) == false`; left: TPCString destructors out of line, one xor.
  AUnitSelection::GenerateCallouts 0x126fc0: `!it->IsDying() && it->IsAesthetics() && (it->IsDinosaur() || it->IsVisitor())` with `Iterator(units.End())`; left: the
  order of the colour's fmul, the TLString destructor out of line, the direction of the last branch.
- [ ] AWallUnitNode::GetHealthRatio 0x1e2b50 | mismatch session | probably GetUnitAttribute's name and section are swapped in our call: the original's order is
  `GetUnitAttribute(health, AUnitTraits::GetTraitString(0), "Traits")`.
- [ ] The last functions of Stage 1 (rounds 1018-1021), written, both attempts used; share of the instructions that agree in brackets | leads for the mismatch sessions
  - TSkinShaderHAL::Flush 0x1b60 (0.98): only stack slots: the original has the low end's fogStart / fogEnd at the end of the frame (0x38), ours at the start.
  - TGrassShaderHAL::Flush 0x11f50 (0.97): the fog vector (its z and w are stored before the division), order of three reads of the fog colour.
  - AParticleSystem::DestroyMeshes 0x2d40c0 (0.97), CreateMeshes 0x2d2ad0 (0.88: other slots for the count of the kind) | AParticleSystemEffects.cpp
  - CalcBlendArea 0x6ac0 (0.96): ours works out &m_ausBlendXStart[i] once for the store and for the Max / Min reference, the original twice.
  - ~AMiniGameState 0x1447d0 (0.96): `delete[]` of the target pool is a loop in the original, ours calls the vector deleting destructor.
  - CreateMountain 0x4b80 (0.94), TGrassShaderHAL::Render 0x12d70 (0.91), RenderToTexture 0x5e30 (0.89), Tesselate 0x3fb0 (0.89), InitSkyMesh 0xcad0 (0.88),
    LevelSquareRegion 0x4020 (0.87), LevelCircleRegion 0x37b0 (0.86), IsSafeToLevelSquareRegion 0x192a0 (0.84), AddHills 0x13a70 (0.82),
    ComputeHeightStream 0x13f20 (0.80), CreateTerrain 0x5690 (0.72), AddDeepOcean 0x111a0 (0.72).
  - AUnitTornado::Imp_UpdateControl 0x264a0 (0.79): the list loops compare with `Iterator(list.End())` (leftover stores of the end pointer): not tried yet.
  - ALocale::FormatTags 0x11b890: block order: the `switch (numParts)` of round 1020 gives the order of the tag blocks, `while ((pos = ...) != -1)` of 1021 the loop; not built together.
    Besides, the original adds `values` from memory to `index * 8 - 0x188`, ours loads it first.
- [x] TGenericEmitter::TGenericEmitter(void*) 0xb2b0 (TKernelInterface) | Src\include\TObject.h | protected in the original (`IAE`), public in ours; the code is the same. Put an access label around it in the next round with header changes. -> MATCH (round 1023)
- [ ] What is left of Stage 1 without a sign of -Op (third session of 2026-12-30, disassembly read) | all files
  - ~AMiniGameState (0x1447d0): order seen in the disassembly: m_oTargets and m_oFreeTargets are emptied first, then the members. Missing in our header:
    the emitter and the listener at the end, a TManagedPtr at 0x748, a virtual destructor of the target class (8 bytes: vtable, TManagedPtr), m_pOwner (0x68)
    and m_pShootAim (0x1BC) as TManagedPtr<AUnitProxy>, a TLString at 0x88 (destructor 0x54bd80), and the inline destructors of the three hud elements at
    0x2F4, 0x364 and 0x384 that call the base one (0x5ae800).
  - AParticleSystem::CreateMeshes / DestroyMeshes: a switch over 24 particle classes. Sizes for the kinds 0-23: a4, fc, 90, 164, f0, b8, 114, b8, d0, e4, 58,
    ec, bc, 6c, 8c, 70, 24, 60, 7c, 78, ac, d4, d0, d8; materials 0,1,1,1,0,3,2,d,d,d,d,0,a,5,8,5,6,6,6,6,0,d,9,a. The classes have to be declared first.
  - AMiniGameState.h is used by more than 110 files: a round with ~AMiniGameState is a big one.
  - ATCString `char& operator[](int)` (TKernelInterface, 16 bytes): stores m_pBuffer into itself; the source is unknown.
  - TTerrainMaterialHAL::PreRender (0xe450): deferred by the user, see DEFERRED_DECISIONS.md D.
  - 21 DLL functions that were wrongly set aside for a sign of -Op (the DLLs were built without it):
    SimJPTerrain: ASimJPHeightField LevelCircleRegion 0x37b0, LevelSquareRegion 0x4020, CreateMountain 0x4b80, CreateTerrain 0x5690, CalcBlendArea 0x6ac0;
      ASimJPHeightFieldGeneration AddDeepOcean 0x111a0, CreateRivers 0x122f0, AddHills 0x13a70; ASimJPTerrain::IsSafeToLevelSquareRegion 0x192a0
    TTerrainInterface: TTerrainDecalSection::Tesselate 0x3fb0
    Units: AUnitBalloon::Imp_UpdateAesthetics 0xde60, AUnitTornado Imp_UpdateControl 0x264a0 and CheckForUnitsInRange 0x272f0
    TTerrainShaderD3D: TTerrainShaderHAL RenderToTexture 0x5e30, LoadVolumeTextures 0x8d30, InitSkyMesh 0xcad0; TGrassShaderHAL Flush 0x11f50 and
      Render 0x12d70; TGrassMeshHAL::ComputeHeightStream 0x13f20
    TSkinShaderD3D: TSkinShaderHAL Flush 0x1b60, Render 0x2570 (8,912 bytes; look for hand-written SSE before writing it)
- [ ] ARenderer::CheckScreenCapture: m_iScreenCaptureState has the values 0 to 4 (3 = ready, 4 = failed), so the empty cases are 0, 3 and 4.
- [ ] AParam::operator<, <=, >, >= | SimJP 0x260110, 0x2601b0, 0x2602c0, 0x2603d0 | SimJP/AParam.cpp | their two attempts are used up, three are filed limited
  - operator== and != match since rounds 1010 / 1011 as a `switch` on m_eType instead of a chain of ifs. The other four still have the chain: very likely the
    same fix. Ask the user for one more attempt each.
- [ ] Two-case switches with `je; je; <end>` | CheckScreenCapture, PGUIDiscMenuDialog::UpdatePosition, RequestTargetPosition, PGUISliderBar::PackComponents / UpdateKnob,
  ATriggerPlaceState::SetHUDMessage | one attempt left each | the original switch has more, empty cases (MATCHING_NOTES, rounds 1010-1011): find the enum's values.
- [ ] TProfiler's comparison (TKernelInterface 0x22300) | only the block of the own-time case stands elsewhere (6 instructions).
- [ ] Unsigned counters: `x > x + 1` is removed by our compiler, not by the original (UpdateTimeStamp 1 attempt left, NewVisitID, TickLODCounter); five spellings excluded.
- [ ] Leads from the rounds 1006-1009 (disassembly read, not written or parked) | all files
  - AUnitFactory::LoadCollisionGeom (0x9b6d0): an unused static "Geom_Max"; the helpers at 0x99b70 and 0x998e0 have no names yet.
  - ACreatureSteer::Imp_Create(ASteer&, int) (0x23d3c0): the members 0x58-0x9B are one struct of 0x44 bytes that is copied whole.
  - ACreatureSteer::GetFlockImpulses (0x23bfb0), ASafariSteer::CreateGarageColliders (0x241bf0): readable, but constants are added at run time (-Op?).
  - ~AMiniRgrAttackState: 8 elements of 0x14 bytes from 0x8C on (AModeHudElement, vtable 0xd190c0, base destructor 0x5ae800).
  - ~AWallManager (0x1e3f10): real members needed for 0x28-0x58 (three TCStrings at 0x3C), lists at 0x59C / 0x5AC / 0x5D8; the array elements have a destructor (0x5e2580).
  - AToshiAnimationSystem::UpdateAttachments (0x25b6c0): TransformExists and Transform inline in AAttachedTransform; TScheduler +0x30 is a frame counter.
  - ACommonBuildingData::Initialise calls ~PPropertyName out of line (0x4ef870): PPropertyName.h needs a NOT_INLINED macro like TLString.h.
  - ~ARenderer (0x77320) calls ~TPriList<AGUIRenderObject> out of line (0x479510): the same kind of macro in TPriList.h.
  - ADinoAnalyserComponent::IsDinosaurVisible (0x1bc3b0): a tree visitor (vtable 0xd2be40: planes, bool) given to a resource's RecurseTree-like slot 5.
  - AMiniSafariState::ProcessCommand: the original tests `state == 7` twice in case 0x18; no honest spelling found.
  - AVisBalloonComponent::Deserialise: m_pCurrentWaypoint is probably an Iterator. AResearchManager::OnCreate: one more GetRootTask() call after Load.
  - ADNAModificationDialog constructor (0x170ee0), AParticleSystem::GetMesh (0x2d21c0), ARootTask::LoadGameController, APhotoAlbum::Deserialise,
    AApplication::OnCreate, ASky::LoadTextures: readable, not started.
- [ ] Leads from the rounds 1001-1004 (disassembly read, not written) | all files
  - AUnitBehaviour: the members from 0x38 are one object (ForceBehaviour adds 0x38 first and 0x150 for the free list): a stack class with the 16
    calls, the used list (0x140) and the free list (0x150), whose inline Clear appends the one to the other. SetBehaviour, PushCall and PopCall use it too.
  - ARootStateController constructor stores its static pointer before the vtable: that store belongs to a base class (a singleton base).
  - AMiniRgrAttackState::SetMode (0x1512e0): only the order of the last `if` differs; SetStateWithCameraMove stands first (`position != m_eCameraPosition`).
  - TGUITextureAnimationBlock::Load (0x2c210): the original calls the token test at 0x2d7b0 out of line, ours has it inline everywhere.
  - Not written yet, no sign of -Op: ActivateTerrainSection (TTerrainInterface 0x9900), TSkinShaderHAL::Flush (0x1b60), TGrassShaderHAL Flush and
    CreateMeshType1, TSkeleton::Create (0x5930), AApplication::OnCreate (0x846c0, readable), ASky::LoadTextures (0x11fad0),
    AMiniRgrAttackState::OnInsertion, AFrontEndScenarioState::OnInsertion, DestroyAllModels.
  - About 60 near misses differ only in where the body of an `if (x == constant)` or an early `return` stands (`jne; body` in the original, a block
    at the end in ours), also in the DLLs. Guard and nested forms were compiled for most of them: probably the compiler build.
- [ ] 31 small unwritten functions hidden by wrong sizes | all files | round 996 wrote 17 of them (the shaders, GetStaticWidgetInfo, the particle
  libraries, AMoviePlayer, SetWidgetLabel, Deallocate, TTerrainMeshHAL::Render, RefreshHints, ActivateCheat, OnSlider, AttemptOptionSet moved
  to WAITING_FOR_OP). Left: the ??_F closures and copy constructors/operator= (compiler-generated), GetCurrentThought (-Op sign),
  UpdateExplodeState / Imp_UpdateTargets / InitUnitForFling (switches, larger than the size shows), the rest need unknown classes
  - The size in function_tracker.csv runs to the next exported name. These look large there (up to 375,632 bytes), so next.py puts them last or takes them
    for -Op. The number is their real size (code reached from the entry point), found on 2026-12-26:
    TSpriteShaderD3D.dll 0x39c0 3 bytes ?GetShader@TSpriteShaderOrderTable@Toshi@@QAEPAVTSpriteShaderHAL@2@XZ
    TSkinShaderD3D.dll 0x5f60 4 bytes ?GetRenderer@TSkinShaderHAL@Toshi@@QBEPAVTRenderD3DInterface@2@XZ
    TSysShaderD3D.dll 0x3340 4 bytes ?GetRenderer@TSysShaderHAL@Toshi@@QBEPAVTRenderD3DInterface@2@XZ
    TTerrainShaderD3D.dll 0x15a80 4 bytes ?GetRenderer@TGrassShaderHAL@Toshi@@QBEPAVTRenderD3DInterface@2@XZ
    TTerrainShaderD3D.dll 0x16c90 5 bytes ?CreateMaterial@TWaterShaderHAL@Toshi@@UAEPAVTWaterMaterial@2@PBD@Z
    TGuiInterface.dll 0xf9a0 6 bytes ?GetStaticWidgetInfo@TGUIScreen@Toshi@@SGPBVTGUIWidgetInfo@2@XZ
    SimJP.exe 0x2a2b30 12 bytes ??_FAMission@@QAEXXZ
    SimJP.exe 0xa3150 13 bytes ??0AUnitCreationEvent@AUnitManager@@QAE@ABV01@@Z
    SimJP.exe 0x8a2f0 14 bytes ??_FAFrontEndSplashState@@QAEXXZ
    SimJP.exe 0x2c35f0 16 bytes ??1AShellParticles@@UAE@XZ
    SimJP.exe 0x2a2600 19 bytes ??4AMissionFnPtrWrapper@@QAEAAU0@ABU0@@Z
    SimJP.exe 0x2cd4e0 19 bytes ??0AAnimParticleLibrary@@QAE@XZ
    SimJP.exe 0x2d74b0 31 bytes ??0AMoviePlayer@Toshi@@QAE@XZ
    TTerrainShaderD3D.dll 0x144b0 32 bytes ?Deallocate@TGrassMeshHAL@Toshi@@MAEXXZ
    SimJP.exe 0xd2be0 32 bytes ?GetCurrentThought@AUnitHelicopterCommon@@IBE?AW4Thought@1@XZ
    SimJP.exe 0x2c3080 38 bytes ??0ARopeParticles@@QAE@XZ
    SimJP.exe 0x8f1d0 41 bytes ??0ASteerInteractionNode@@QAE@ABV0@@Z
    SimJP.exe 0x150840 49 bytes ?Imp_UpdateTargets@AMiniRgrAttackState@@MAEXXZ
    SimJP.exe 0x65570 53 bytes ?ActivateCheat@ACheatActivator@@QAEXW4Cheats@1@@Z
    SimJP.exe 0xd81f0 62 bytes ?UpdateExplodeState@AUnitVehicle@@AAEXM@Z
    TGuiInterface.dll 0x20ea0 64 bytes ?SetWidgetLabel@TGUIWidgetInfo@Toshi@@QAEXABVTPCString@2@@Z
    SimJP.exe 0x73cc0 73 bytes ?AttemptOptionSet@AOptionLogic@@QAE_NAAUAOptionSetting@1@0@Z
    TTerrainShaderD3D.dll 0xf0c0 82 bytes ?Render@TTerrainMeshHAL@Toshi@@UAE_NXZ
    SimJP.exe 0x277550 90 bytes ?RefreshHints@AGUIMenu@@IAEXPAVAGUIMenuItem@@W4HintTypes@2@@Z
    PGUIRenderer.dll 0x67e0 139 bytes ??0PGUITRViewportHandler@@QAE@ABV0@@Z
    SimJP.exe 0x19bd10 163 bytes ?UpdatePage@ADinopediaDiseasesDialog@@UAEXXZ
    SimJP.exe 0x1ba360 164 bytes ??0AWeatherHudElement@@QAE@ABV0@@Z
    SimJP.exe 0x181920 178 bytes ?OnSlider@AWindowsVideoOptionsDialog@@IAE_NPAVPGUISliderBar@@PAVTGUIValueChangeEvent@Toshi@@@Z
    SimJP.exe 0x10e970 201 bytes ?GetBoneTransform@AttachmentTransition@ACameraMove@@IBEXMAAVTMatrix44@Toshi@@@Z
    SimJP.exe 0x1357d0 207 bytes ?CreateContextPages@ADinopediaState@@AAEXXZ
    Units.dll 0x27e20 250 bytes ?InitUnitForFling@AUnitTornado@@AAEXAAVAUnitNode@1@_N@Z
- [x] Findings of the anti-cheat run of 2026-12-25 23:24 | fixed in round 996 (LoadDinoList, WriteHeaderBlock, WrapBufferIndex, DestroyAllUnits)
  - Wrong target: AFossilHuntGround::LoadDinoList 0x594300 (PPropertyValue::GetTPCString is not the one the original imports) and ASaveData::WriteHeaderBlock
    0x47e720 (the original imports PPropertyValue::operator=(int), ours calls operator=(unsigned int)). VERIFIED_PROGRESS.md has the full names.
  - Fakematch warning: Src\SimJPTerrain\ASimJPHeightFieldBuffers.cpp, WrapBufferIndex: a loop inside an `if` with the same condition.
  - Filed by the header changes of rounds 993-994, not by a compiler limit: AUnitManager::DestroyAllUnits, ASafariLayingState::DestroyDecals,
    TGUIInterface::DeleteAllTopLevelInstances. They matched in round 993.
- [ ] Read in the session of 2026-12-26 (rounds 991-995) and not written yet; none has a sign of -Op | reason
  - TTerrainInterface dtor / Destroy / ctor / Create / BeginSceneCallback: members 0x3C, 0x7C, the lists 0xA0-0xB8 and the mesh cache 0xC0 are not known. GetLODHeightFromCache, ComputeLOD: x87.
  - ARopeParticles copy ctor / operator=: the class of vtable 0x914820 between AParticles and ARopeParticles is missing (three TArray at 0x1C / 0x2C / 0x3C, then 0x4C-0x58).
  - ~TProfilerStarter (stores 1 as a parent pointer, 64-bit arithmetic). TClass::RecurseTree, TCString::operator[](int), TMatrix44 copy ctor: no plain form found.
  - AFossilHuntDialog::OnActivate (an object of 0xFC bytes, TLString at 0x18, bool at 0x20). AFloatHudElement, ~AWallManager, ~AUnitFactoryUnitType: classes incomplete.
  - ASoundManager LoadSection / UnLoadSection: g_8422e0 is an array of 7 { name, volume, volume } that we know as separate floats; TFileSystem needs slots 4 (path), 5 (first file), 6 (next file).
  - Constants or names that SecuROM encrypts, so a check is not possible: ADemolishState::ProcessInput, AWorldCamera::ClipFocalPoint, AMiniSafariState::SetState_TakePhoto,
    AttachmentTransition::GetFrameData, AVisitorAllTypes LoadAttachments / LoadAttachmentDataSection, ANeuralNetFile::Read, AFoodDispComp::Initialise, ABuildingExit::Create.
  - Units headers lack the class: AUnitVisitorDialog::RefreshDinoList (ADinoList), AUnitInvisBeacon OnCreate / InitialLoadSteeringObject (slot 103), IsOrderAllowed_JumpToBalloonRideDepot (slot 139).
  - ADinoAnalyserComponent::IsDinosaurVisible (a functor with a vtable), AVisitorStateThoughtData::operator=, ARoadNetwork::ProcessUnknowns, AMusicManager::OpenStream.
  - ASimJPHeightFieldGeneration Average* / Add / CreateEntireIsland / CreateIslaNublar / CreateMountain, both ComputeShadowBuffer, ComputeStrataBuffer, ApplyOffsetToPos: long x87 code.
  - TGUIFont InitialiseStatic / BreakString*, PGUISliderBar::OnButtonPress, PGUITRDisplayContext::RenderTexture, PGUITRTextureFactory::ReadPPM, TRenderCaptureD3D::Request,
    BuildAdapterDatabase, ConnectDefaultViewportHandlers, TSkeletonInstance::AddAnimationFull, TMatrix44::InvertArbitrary, CreateWaterMesh: large, not started.
- [ ] AWindowsScreenResDialog::AWindowsScreenResDialog | 0x57e9f0 | Src/SimJP/AWindowsScreenResDialog.cpp | anti-cheat fakematch (2026-12-25): matched only with unused locals | round 989 took out the unused guiSystem / pool / locale locals, so it is a mismatch now; the original calls AGUISystem::GetGUISystem, TSystem::GetCStringPool and TSystem::GetLocale and ignores all three results | find the real use (a debug print or code compiled out in retail that still evaluates the calls; compare other dialog constructors with the same three calls)
- [ ] AOptionLogic::EnumerateModes | | Src/SimJP/AOptionLogicEnumerateModes.cpp | anti-cheat fakematch (2026-12-25): unused local 'depth' | round 989 took out the unused depth and refreshRate locals; the original asks the mode for 32 / 16 bit and the refresh rate and ignores the answers | same lead as above (a print of each mode that evaluates its arguments)
- [ ] AResearchManager::OnCreate | 0x60b0f0 | Src/SimJP/AResearchManagerOnCreate.cpp | written in round 990 without the second GetRootTask call: after Load("Data/Research.ini") the original calls ARootTask::GetRootTask once more and ignores the result | same lead as the two above
- [ ] Leads from the rounds 977-988 | all files
  - **First: score round 988** (Results\ALL.txt), then Notes\UNSENT_989.txt, a diff against the source of round 988 (written and prechecked, not built; `git apply` from
    the project folder): TGUIWidget / TGUIStyle / TGUIElement Serialise, TGUIElement::InitialiseStatic, ~TGUIInterface, OnReaderError.
  - Next in TGuiInterface (no sign of -Op in the DLLs): the Deserialise / Load / Save functions, ~TGUIWidget, the copy constructors of TGUIStyle, TGUIScreen, TGUIWidget.
    TGUIStyleParameterInfo's constructor, operator= and spec are written (round 990) and SetParameterCount with them; the TGUIStyle copy
    constructor 0x18780 is next (it copies the pair list at 0x28 and the root components).
  - ADNAInventoryDialog::OnDeactivate, ~AResearchDialog, ~AWindowsVideoOptionsDialog: the original loads the head of the listener list before the address of the list;
    the three spellings of the loop tried in round 987 (while with a test, End() != First(), assignment in the condition) all give the address first.
  - ~AMinimap 0x11ccc0, ASaveData::ReadHeaderBlock 0x7eb20, CreateDecalSection: close, see ONE_ATTEMPT_LEFT.txt.
  - **SimJP functions whose only "problem" is one call through the SafeDisc stub** (address, size): no reason to skip them, 960 matched functions
    have such a call. No sign of -Op, not written yet (123):
      0x2d6310 240, 0x74ce0 288
      0x23d3c0 288, 0x10e850 288, 0x1557b0 304, 
      0x2194d0 352, 0x28bac0 352, 0x134e70 368, 0x83f80 368, 0x183fd0 400, 0x1ee350 400, 
      0x167a90 400, 0x14d7a0 416, 0x2d6750 416, 0xfda80 416, 0x2a3490 432, 0x9a330 432, 0x8a2f0 448
      0xa6e00 448, 0x287af0 448, 0x23bfb0 464, 0x266fc0 464, 0x152c10 480, 0x177a50 480, 0x194f60 480
      0x1cf3e0 480, 0x29f570 480, 0x140710 496, 0x29d610 512, 0x211950 512, 
      0x1c3ef0 528, 0x130700 544, 0x2c3080 544, 0x12ae00 544, 0x11efd0 560, 0x255f80 560, 0x274b80 560, 0xe61c0 560, 0xc47a0 560, 
      0x92120 576, 0x11b030 576, 0xd0950 576, 0x24b0b0 592, 0x278b20 592, 
      0x75cd0 592, 0x181920 592, 0x20b0f0 608, 0x20dc60 608, 0x2821b0 608, 0x28e760 608, 0x29ba70 608, 0x93940 608
      0xe2600 608, 0x107340 608, 0x159200 608, 0x18b3d0 624, 0x28e4f0 624, 0x29e880 624
      0x2d25e0 624, 0x7ed80 624, 0xe54f0 624, 0x175310 640, 0xc3350 640, 0x2188b0 640, 0xfb350 640, 0x282410 656
      0xa65b0 656, 0x76050 672, 0x7a120 672, 0x182970 688, 0x20cc10 688, 0x2a3640 688, 0x265960 688, 0x16f420 704, 0x245720 704, 0x1f8db0 704, 0x154740 720
      0x17db70 720, 0x193450 720, 0x1adbf0 720, 0x89250 720, 0x16e790 736, 0x224d00 736, 0x102080 736, 0x11abe0 752, 0x178d50 752
      0x1903d0 752, 0x1ffbe0 752, 0x209dd0 752, 0x29f1f0 752, 0x20a5b0 752, 0x1b6c50 768, 0x207c70 768, 0x6e7d0 768, 0x1f4610 768, 0x12f9c0 784
      0x2826a0 784, 0x9f880 784, 0x11d3b0 800, 0x18ee70 800, 0x2227e0 800, 0x27b720 800, 0x8ed60 800, 0x2a2b30 816, 0x71e90 816, 0xc8440 816, 0x187c30 816
      0x106200 832, 0x148a40 832, 0x278d70 832, 0x13fea0 848, 0x8b5b0 848, 0x197dc0 848, 0xa3150 864, 0x191100 864, 0x115ab0 880, 0x15fcf0 880
      0x2d53a0 880, 0x1398c0 880, 0x16f0a0 896, 0x19e3a0 896, 0x1d7f70 896, 0x20f360 896
  - DLL functions without a sign of -Op, not written yet (131):
      TKernelInterface:0xa850 16, TKernelInterface:0x8750 32, TKernelInterface:0x8be0 32, TKernelInterface:0xeb70 32, TRenderInterface:0x8a50 32, TRenderInterface:0x8af0 32
      Units:0xeb00 32, SimJPTerrain:0x156c0 80, TRenderInterface:0x9450 80, SimJPTerrain:0x9580 112, TKernelInterface:0x1ce00 112, TKernelInterface:0x1d230 112
      TKernelInterface:0x1fff0 112, TRenderD3DInterface:0x8a30 112, TSkinShaderD3D:0x5010 112, TSkinShaderD3D:0x5080 112, TKernelInterface:0xe5f0 128
      TRenderInterface:0x8980 160, Units:0x1abf0 160, TRenderD3DInterface:0xc8a0 176, TSkinShaderD3D:0x50f0 176, TGuiInterface:0x1ca40 192
      Units:0x18dc0 192, TTerrainShaderD3D:0x9120 192, TKernelInterface:0x1e990 208, 
      TTerrainShaderD3D:0x7930 208, TKernelInterface:0x23630 208, TKernelInterface:0x23c00 224, TKernelInterface:0x24060 224, TKernelInterface:0x1aa30 240
      PGUIRenderer:0x67e0 256, TSkinShaderD3D:0x51d0 256, TTerrainInterface:0x1770 256, 
      TRenderD3DInterface:0x8b80 272, TRenderD3DInterface:0xc950 272, TTerrainShaderD3D:0x7590 272, Units:0x196a0 272, TKernelInterface:0x23970 272
      Units:0x261e0 288, Units:0x1acd0 304
      Units:0x27cf0 304, TTerrainInterface:0x4540 304, TKernelInterface:0x1a570 304, TKernelInterface:0x23e70 304, TSkinShaderD3D:0x4d90 320, TSkinShaderD3D:0x4ed0 320
      Units:0x26300 336, TTerrainShaderD3D:0xe2d0 336, TKernelInterface:0x22300 352, TGuiInterface:0x17df0 368
      TKernelInterface:0x20910 368, TRenderInterface:0x8150 368, TKernelInterface:0x280b0 368, 
      TTerrainShaderD3D:0x11240 384, Units:0x18080 400
      Units:0x25df0 400, Units:0xd980 400, TKernelInterface:0x272a0 400, TKernelInterface:0x23ce0 400, 
      TRenderD3DInterface:0x8800 416, TKernelInterface:0x11700 416, SimJPTerrain:0x86d0 416, TKernelInterface:0x1a890 416, 
      TSkinShaderD3D:0x2200 432, TTerrainShaderD3D:0x9590 432, PGUIRenderer:0x7380 448
      TGuiInterface:0x2bb50 448, TTerrainShaderD3D:0xc180 448, Units:0xe910 448
      TTerrainShaderD3D:0x7770 448, TKernelInterface:0x19240 448, TKernelInterface:0x132a0 464
      TTerrainShaderD3D:0xa9c0 464, Units:0x19360 464, TKernelInterface:0xdfd0 464, TKernelInterface:0x13b00 480
      TKernelInterface:0x25360 480, TSpriteShaderD3D:0x32a0 480, TTerrainInterface:0xba10 480, SimJPTerrain:0x1af10 480, TKernelInterface:0x20a80 496, Units:0x2da60 496
      SimJPTerrain:0x7fe0 496, SimJPTerrain:0x1aa50 496, TKernelInterface:0x16e40 512, TRenderD3DInterface:0x97f0 512, 
      TTerrainShaderD3D:0x54e0 512, SimJPTerrain:0x1b960 512, TTerrainInterface:0x1500 512, TKernelInterface:0x13860 528
      TKernelInterface:0xb880 528, TRenderInterface:0x45b0 528, TTerrainInterface:0x23b0 528, TGuiInterface:0xc6f0 544, TKernelInterface:0x14920 544
      TGuiInterface:0x1d120 544, TRenderD3DInterface:0x6f60 544, PGUIRenderer:0x1c30 544, TGuiInterface:0x18780 560, TKernelInterface:0x146f0 560, 
      SimJPTerrain:0x1b730 560, TTerrainInterface:0xaf10 560, TGuiInterface:0x10150 576, TGuiInterface:0x17490 576, TGuiInterface:0x1cb00 576, TGuiInterface:0x27c60 576
      TKernelInterface:0x8290 576, SimJPTerrain:0xcbc0 592, TGuiInterface:0x2a0f0 592, TGuiInterface:0x1f350 608, Units:0x25f80 608
      TGuiInterface:0x9290 624, Units:0x11560 624, Units:0xb5a0 624, TTerrainInterface:0x1870 624, SimJPTerrain:0x17af0 624, TTerrainInterface:0x1200 624
      TTerrainInterface:0xaca0 624, TGuiInterface:0x9010 640, TKernelInterface:0x12f20 640, SimJPTerrain:0x1b3d0 656, TGuiInterface:0x10390 656, TGuiInterface:0x14d10 656
      TTerrainInterface:0x8430 656, TRenderD3DInterface:0x6bf0 656, SimJPTerrain:0x137e0 656, PGUIRenderer:0x70e0 672, TGuiInterface:0x13a60 672, 
      TTerrainInterface:0x7470 672, TGuiInterface:0x117c0 688, TTerrainShaderD3D:0xc450 688
  - Copy constructors of TVector2, TVector4, TPlane, TMatrix44, TMatrix44ID (kernel), TAnimVector, TAnimQuaternion, TKeyFrame (TRenderInterface): ICC gives out a
    trivial copy constructor only in a file that uses it out of line (TVector3's comes from TAABox.cpp through TSphere). Find the user of each one.
  - Units.dll has slim base headers of its own (UnitsClasses.h, SimJPUnitBases.h): AUnitInvisBeacon::OnCreate / InitialLoadSteeringObject,
    AUnitHatcheryPowerBox::HurtUnit, AUnitBalloon::IsOrderAllowed_JumpToBalloonRideDepot need more members there.
  - Class unknown: the element of the TNodeList at 0xE0 of AGameController (constructor 0x70480), of the two lists at 0x54 / 0x64 of ATerrainSelection
    (constructor, OnCreate 0x123060), the list box item with vtable 0x91fb40 (FillListBoxOnOff 0x181420), the HUD element at 0x4FC of AMiniGameState (Show / HideHudElements).
  - ~ASky 0x11f200: 5 resources at 0x88, 5 TCString at 0xA0, array at 0xC8, object with its destructor in slot 0 at 0xD4 (AParkManager's members after it follow).
  - ASaveData::SerialiseTerrain 0x1d1b60 needs the unexported helper 0x5cbef0.
  - Iterator form, budget spent: UpdateAllServiceTargetPriorityModifiers 0xe8b80, NextVisibleTarget 0x147250 (`it != Iterator(list.End())`, a temporary per comparison).
- [ ] Leads from the rounds 974-977 | all files
  - Notes\UNSENT_977.txt: done (round 977).
  - APlayerInfo::ModifyEntryFee 0x1d5ff0 (matched until 974, filed in 975): the original has Clip inline; ours calls the import since TMath.h declares Clip(int&, int, int).
  - ~TLString 0x18b60 in TKernelInterface (matched until 974): one doubled `je` short. The copy in PPropertyParser matches; compare its source form.
  - TLocale::ChangeLocale 0x15e10 / 0x15e90 and Reset 0x15690: register differences after two attempts, while FindLocaleInfo was inline.
  - ~AUnitBuilding 0xc4370 (DONE in round 977): cause read in the disassembly on 2026-12-25, not built. ABuildingParticles (ABuildingParticles.h) has a
    destructor that ours lacks. Deleting a node runs 0xc93c0 (the node's compiler-made destructor), which calls 0xe51a0 on the contents at +0xC:
      ABuildingParticles::~ABuildingParticles() { f4e4660(); g_84d120--; }      // 0xe51a0; the counter goes up in the constructor 0xe3030
      void ABuildingParticles::f4e4660()                                        // 0xe4660
      { if (m_pParticles) { g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(m_pParticles); m_pParticles = 0; } }
    Declare the destructor in the class and define both functions in a .cpp of their own: 0xc93c0 calls the destructor, it is not inlined. The
    destructor has no exported name, so it needs a line in the map file. Leave the node class without a written destructor.
    Members (offsets inside ABuildingParticles, names are guesses): 0x00 / 0x04 upper and lower limit, 0x08 current value, 0x0C target (int),
    0x10 type index (-1), 0x14 flags (1), 0x18 AParticles* m_pParticles, 0x1C TVector3 position, 0x28 TVector3 direction (from the ALocator).
  - Skipped, reason: CreateTextureFromMemory / CreateEx, WalkUpDownTree, FindCommonAncestor (unnamed statics); TGUIFontBlock::Load (local static);
    ComputeSizeFunction, PGUIHorizontalSplit::Pack, GetBBox (truncation inline unknown); AddSku / DeleteSku (Find is not inlined in the original).
  - ANeuralNet::Train 0x265050, ASoma::ComputeActivationSum 0x266930, ComputeError 0x2669b0: signs of -Op, left alone.
- [ ] Leads from the rounds 966-973 | all files
  - Notes\UNSENT_974.txt: done (round 974). Notes\ONE_ATTEMPT_LEFT.txt is still open.
  - TArray::DeleteAll: the original takes the count into a local first (~AParkManager 0x1cce70, ~AUnitFactoryUnitType 0x9a330). Header change, full build.
  - ASaveData 0x64 is a TMap from class name to version (~ASaveData 0x7dbf0, GetClassVersion 0x7f2e0).
  - TKernelInterface: the TVector2 / 3 / 4 float constructors call Set out of line.
  - Units.dll AUnitBalloon, AUnitWaypoint, AUnitHatchery: written in round 976; open: AUnitBalloon InsertOrders 0xd780, GetOrders 0xd8e0, OnCreate 0xdb40, CmdCrashBalloon 0xddf0, AUnitWaypoint OnCreate 0x30580, Imp_UpdateAesthetics 0x305d0.
- [ ] Leads from the rounds 959-965 (disassembly read) | SimJP
  - ADebugProfile::ADebugProfile inline in the class: the original never calls it from the functions with a static profile object (0xc78e0, 0x217f80, 0x219400, 0x21ab20). Check its callers first.
  - Lost in round 963: AActualStaffControllerList::CreateNewStaff 0xcf2a0 calls GetController out of line, AActualStaffController::StaffHireAux 0xe8000 has it inlined (matched).
  - AInteriorPath::Create 0x222cb0: belongs in AInteriorPath.cpp (its small getters are inlined), one position / direction pair for both exits, AInteriorLink's constructor (0x4e2f00) out of line in ABuildingExitLinks.cpp.
  - AUnitVehicle::OnCreate 0xd5dc0, CreateDustParticles 0xd8f10, CreateWaterParticles 0xd8ff0, CreateFireParticles 0xd5c80, AddParticle 0xd8ea0; ADynamics::Effect_EmitDust 0x2452f0: all need the
    members of AAnimParticleLibrary::AAnimParticleSetting (floats 0x6C-0x80) and the slots 17-30 of ASplashParticles.
  - ATerrainSelection::OnCreate 0x123060, CreateTexture 0x1235e0, Render 0x122fe0, UnlockUISquareMesh 0x126030; ASky::CreateStaticMeshes 0x11f990.
  - ASaveData::GetClassVersion 0x7f2e0, WriteClassBlock 0x7ed00, Deserialise 0x819c0: a map of class names at 0x64.
  - AGUISystem::NotifyInputEvent 0x27d540; AWallManager::RenderModel 0x1edb80 (static TMatrix44, see TOSHI_MATRIX_SET_INLINED; m_pScene is a static member), DestroyAllUnits 0x1eb7f0; AMiniRgrAttackState::ProcessInput 0x14e270.
  - AInteriorPathData::Create 0x2243a0, SetAnimation 0x224d00; ARoadPoint::SetAddonPosition 0x21a8e0; ADinopediaState::CreateContextPages 0x1357d0.
  - Dialogs with a list of listeners (a node of 0x20 bytes with a TGenericListener at 0x08): ADNAInventoryDialog::OnActivate 0x16f420 / OnDeactivate 0x16f6e0, ADinopediaSpeciesListDialog::OnDeactivate 0x1a4130.
  - ADinoMoveState::OnRemoval 0x133540: the member at 0x114 is a small unexported class that stores which features were allowed (0x53a960 restores them).
- [ ] AActiveUnit: LoadUnitVariables 0xa7800 (sched), IsPlaymate 0xa7ed0 (regalloc), IsPreferredPrey 0xa7f30 (regalloc), SquashUnit 0xa8290 (branch), SetDeadTranslate 0xa9f80 (regalloc), IsFacingOppositeTargetsFacing 0xadfe0 (regalloc), AddTerritoryFactor 0xae250 (regalloc), KillHuman 0xaf900 (regalloc), IsAnimPlayingTarget 0xb05d0 (branch), SetLockLastPoseTarget 0xb0cf0 (branch), PlayAnimTarget 0xb1280 (regalloc), StopAnimLinkedTarget 0xb14d0 (branch), SetAutoMovementBlendTarget 0xb1580 (branch), StopAllUserAnimationsTarget 0xb1630 (branch), CanLatchTarget 0xb3fd0 (regalloc), CanNuzzleTarget 0xb40e0 (regalloc), SetMusterAngry 0xb5090 (regalloc), SetMusterAngryAttack 0xb5140 (regalloc), AttachTarget 0xb5900 (branch), DetachTarget 0xb5a00 (branch), FoodPreferredCompare 0xbe420 (branch), IsNonCannibalFoodTargetCompare 0xbe520 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisitorInterface: StaticUpdate 0x284470 (source), ChooseUnitToDie 0x2846a0 (branch), StopPanic 0x284a40 (regalloc), GetIconType 0x285070 (regalloc), GetStats 0x2851a0 (regalloc), GetVisitorSouvenirDesire 0x2852b0 (stack), IsAnyDriveVeryHigh 0x2853a0 (fp), ApplyAestheticBoost 0x285570 (source), ConsiderBuildingAttraction 0x285c70 (stack), VisitorAcceptsDriveBuildingAttraction 0x285df0 (stack), GetShortTimeInParkModifier 0x286020 (source), UnitHasExitedBuilding 0x286ce0 (source), GetCrowdNoiseScore 0x286da0 (source), GetAutoWalkSpeedModifier 0x2879f0 (stack), GetAutoRunSpeedModifier 0x287a70 (regalloc), GetDriveStateThought 0x288ef0 (branch), ApplyATMEffect 0x28a600 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMission: SetupRequiredSpecies 0x297b20 (shrink-wrap), CurrentHatching 0x297f60 (sched), SetDinoDNA 0x298240 (regalloc), SetAllSpeciesDinoDNA 0x2982e0 (shrink-wrap), SetRandomDinosToState 0x298ce0 (shrink-wrap), GetCurrentProfit 0x299410 (shrink-wrap), GetElapsedTime 0x299dc0 (regalloc), AccumulateStatistic 0x29a860 (regalloc), SetStatistic 0x29a8f0 (regalloc), StartMiniGame 0x29b780 (stack), FindSpecialVisitor 0x29bf50 (stack), SetObjectiveScore 0x29dda0 (regalloc), ShowPhotoAlbumDialog 0x29dec0 (stack), SysInternalGetParamVarFn 0x29e470 (regalloc), ParamToString 0x29ef80 (regalloc), ShowHint 0x29f750 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AToshiAnimationSystem: ModifyAnimationParams 0x25afa0 (regalloc), SetAnimationParam 0x25b020 (regalloc), IsAnimationPlaying 0x25b0b0 (source), SetAnimTime 0x25b110 (branch), SetVisible 0x25b390 (regalloc), LoadModel 0x25bc10 (regalloc), LoadKeyFrameLibrary 0x25bdf0 (regalloc), UnLoadKeyFrameLibrary 0x25bed0 (regalloc), LoadAnimations 0x25bf60 (branch), SetupLocators 0x25c050 (regalloc), DetachAll 0x25c2d0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisViewingComponent: Initialise 0xffc40 (regalloc), GetUserAestheticState 0xfffc0 (regalloc), SetUpgradeBinoculars 0x1004a0 (source), FindUserInList 0x100550 (regalloc), AddUserToList 0x1007b0 (branch), GetEnvironmentExperience 0x100890 (stack), GetViolentExperience 0x1008f0 (stack), GetNonviolentExperience 0x100950 (stack), ModifyDuration 0x1009b0 (regalloc), GetDinoQuality 0x100b60 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitBuilding: UnitEnterBuildingNetwork 0xc4fb0 (branch), UnitEnterBuildingNetworkPath 0xc5030 (branch), UnitExitBuilding 0xc50b0 (regalloc), UpdateBuildingTemptations 0xc5650 (regalloc), GetDialog 0xc5720 (branch), GetHelipadPosition 0xc5af0 (branch), SendBuildingEvent 0xc6440 (sched), CreateInteriorNetworks 0xc78e0 (branch), UnitEnterBuilding 0xc8b70 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitDinosaur: SetSize 0xcbc10 (fp), Deserialise 0xcbe90 (stack), GetSpeciesEra 0xcc6b0 (sched), IsComatose 0xcd0e0 (branch), GetBoundingSphere 0xcd500 (regalloc), OnRetireConfirmMsgBoxHandler 0xce0e0 (regalloc), OnVaccinationMsgBoxHandler 0xce730 (regalloc), GetAgeInYears 0xcf110 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkInfo: Deserialise 0x1c87e0 (regalloc), GetBreakoutsTotal 0x1c9b10 (regalloc), GetBreakoutsRecent 0x1c9b60 (regalloc), GetVisFatalityTotal 0x1c9bb0 (regalloc), GetVisFatalityRecent 0x1c9c00 (regalloc), GetStaffFatalityTotal 0x1c9c50 (regalloc), GetStaffFatalityRecent 0x1c9ca0 (regalloc), CanHaveVisitorFatalityMailTime 0x1cb6d0 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AWeatherManager: GetLightAmbientStructures 0x1f4aa0 (sched), GetLightAmbientDinosaurs 0x1f4af0 (sched), GetWindMagAtPos 0x1f4b90 (source), GetMonth 0x1f8320 (sched), GetNewWeatherType 0x1f83d0 (regalloc), InitLightRain 0x1f8ba0 (fp), InitHeatwave 0x1f9070 (fp), UpdateLightRain 0x1f9eb0 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkEventSystem: SerialiseMessages 0x204020 (regalloc), DeserialiseMessages 0x2043b0 (stack), AddUnitEvent 0x204b20 (branch), RemoveEvent 0x204f80 (regalloc), EventNameToId 0x2050e0 (shrink-wrap), AddEvent 0x2052d0 (regalloc), AddEventToFolder 0x205540 (regalloc), ApplyFilter 0x206da0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AInteriorPath: Create 0x222cb0 (stack), IsNetworkAllowed 0x222e40 (regalloc), GetPathEndPosition 0x2234d0 (branch), AcquireNextPath 0x223590 (sched), GetNumUsers 0x223750 (shrink-wrap), IsPathNumUsersFull 0x2237a0 (shrink-wrap), ModifyNumUsers 0x223800 (regalloc), RotateVectorForBuildingFacing 0x223b80 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHelicopterSteer: Command_Translate 0x2309c0 (regalloc), AtFlightHeight 0x231090 (regalloc), AngleBetween 0x231120 (regalloc), DoState_PreTakeoff 0x233030 (source), ExecCurrState 0x233250 (branch), GetFlyingHeight 0x233b10 (regalloc), Command_Rotate 0x233d00 (regalloc), Command_Elevate 0x233d40 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitManager: Serialise 0x9fb90 (stack), SetTerritoryDecalUpdate 0xa07c0 (branch), UpdateTerritoryDecals 0xa0940 (branch), FindUnitOfType 0xa0cb0 (regalloc), ForceRemoveDyingUnits 0xa0e10 (source), DestroyAllUnits 0xa1390 (regalloc), CreateNonInitUnit 0xa1920 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ACamera: SetProjectionCentre 0x10b340 (branch), SetAltitude 0x10b5f0 (stack), MoveForwardsHorizontal 0x10be70 (regalloc), MoveRightHorizontal 0x10bf00 (regalloc), MoveUp 0x10bfb0 (source), GetWideScreenMarginInGuiCoords 0x10c630 (fp), GetWideScreenMargin 0x10c670 (fp) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParamNamedTypeArray: Initialise 0x262040 (regalloc), FindType 0x262170 (regalloc), CopyArray 0x262280 (regalloc), FindTypeInArray 0x2623f0 (regalloc), AddFake 0x262460 (regalloc), AddReal 0x2624b0 (regalloc), Initialise 0x262500 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATreeManager: QuickRotateQuatAroundPOSZPackedAngle 0x68b20 (regalloc), IncreaseEntireDensity 0x1dba60 (regalloc), CreateTreeNodeByTreeName 0x1dd020 (sched), PlayTreeKnockSound 0x1e08f0 (regalloc), EmptyCache 0x1e0b40 (regalloc), Destroy 0x1e1ee0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitHelicopter: AddPassenger 0xd06b0 (regalloc), RemovePassenger 0xd07b0 (regalloc), DestroyAllPassengers 0xd0c10 (shrink-wrap), UpdateWeatherFeatures 0xd1850 (regalloc), GetTerrainHeight 0xd3650 (shrink-wrap), InitialiseUnit 0xd38c0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMiniGameState: SetScopeZoomLevel 0x146460 (regalloc), ShotTarget 0x146b40 (sched), FindNextTarget 0x1473a0 (branch), FindPrevTarget 0x1473e0 (branch), GetCurrentTarget 0x1475e0 (regalloc), ClipArrowTargetPos 0x14a570 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADinoBehaviourLOD: UpdateBehaviour 0x25cc90 (branch), UpdateGeneral 0x25cd80 (regalloc), UpdateDefecate 0x25d190 (regalloc), UpdateExhaustion 0x25d1e0 (fp), UpdateFlee 0x25d230 (regalloc), SimFight 0x25d270 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUISystem: PositionHudElement 0x27c6d0 (branch), SetFeatureNAMessage 0x27c890 (regalloc), GetCachedGameDialog 0x27cba0 (regalloc), GetCachedUnitDialog 0x27cc40 (regalloc), GetCachedBuildingDialog 0x27cd00 (regalloc), GetSkuDialog 0x27d460 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] other: 4AVisitorCommentData 0x6b050 (regalloc), 4AModelInstanceData 0x6f0c0 (regalloc), BreakWhitespacedString 0x840f0 (branch), 8AParam 0x25ffd0 (regalloc), 9AParam 0x260070 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisSafariComponent: IsPathAllowed 0xfc810 (regalloc), SetInitialJeepOrientation 0xfcbf0 (regalloc), CommenceRide 0xfdc50 (regalloc), CanRideBeOpen 0xfdee0 (regalloc), UpdateBuildingStatus 0xfdf70 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkManager: 1AParkManager 0x1cce70 (stack), GetToggleParkEmergencyInfo 0x1cee20 (branch), CreateInitialRoads 0x1d0f70 (stack), CreateInitialEnclosure 0x1d1180 (shrink-wrap), CreateInitialDinosaurs 0x1d11e0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARoadNetwork: GetRoadPoint 0x216890 (regalloc), DeserialiseRoadPointPtr 0x217610 (regalloc), GetBinRoadAddonIndex 0x217e40 (regalloc), GetBenchRoadAddonIndex 0x217e80 (regalloc), SafeDestroyRoads 0x217ec0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARenderer: 0ARenderer 0x772b0 (regalloc), 1ARenderer 0x77320 (shrink-wrap), CheckScreenCapture 0x79140 (regalloc), AddRenderObject 0x79650 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARoadPoint: GetKinematicsObstructionArray 0xc2cc0 (branch), ProcessTemptations 0x219400 (branch), GetHighestTemptations 0x21ab20 (regalloc), GetHighestBuildingTemptations 0x21ac10 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitVehicle: IsOrderAllowed_Move 0xd6630 (regalloc), Deserialise 0xd70e0 (regalloc), Imp_UpdateAesthetics 0xd7480 (regalloc), GetNormalisedFuelLeft 0xd9550 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisBalloonComponent: Deserialise 0xf55e0 (branch), GetEnvironmentExperience 0xf7480 (stack), GetViolentExperience 0xf74e0 (stack), GetNonviolentExperience 0xf7540 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AWallUnitNode: SetPosition 0x1e2a30 (regalloc), SetFacing 0x1e2ac0 (branch), SetHealth 0x1e2c00 (branch), DecrHealth 0x1e2c40 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADNAManager: UpdateFossilMarket 0x2011c0 (stack), Purchase 0x201400 (regalloc), GetSellPriceDescription 0x201750 (branch), RemoveOldestItem 0x201e90 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ACreatureSteer: Deserialise 0x238ca0 (regalloc), GetCommandDir 0x238e00 (regalloc), PredictFuturePosition 0x23c740 (regalloc), SetSeekPoint 0x23d4e0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAnimatableObject: GetNextAnimFromList 0x253940 (regalloc), SetStationaryAnim 0x253dd0 (branch), SetWalkInjuredAnim 0x254090 (branch), RemoveMoveAnims 0x254170 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAnimationState: 1AAnimationState 0x255ea0 (sched), GetAnimationID 0x2561b0 (regalloc), GetNextAnimation 0x256300 (regalloc), GetRandomBodyAnimation 0x256830 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParam: 0AParam 0x25f730 (regalloc), 0AParam 0x25f770 (regalloc), 0AParam 0x25f7c0 (regalloc), MakeValue 0x2606b0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVibrationManager: OnDestroy 0x268550 (branch), AddVibration 0x268620 (branch), RemoveAllVibrations 0x2686b0 (branch), OnControllerChange 0x2686f0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASoundManager: SetVolume 0x28e280 (branch), PlaySound 0x28ec80 (source), Pause 0x28f1f0 (branch), UnPause 0x28f2c0 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParticleSystem: CreateMistParticles 0x2d01c0 (branch), CreateClouds 0x2d0350 (stack), CreateDebris 0x2d0430 (branch), CreatePuffCloudParticles 0x2d0980 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADNAItem: GetBuyValue 0x69250 (shrink-wrap), Create 0x200310 (shrink-wrap), GetQuality 0x200530 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AQualities: GetValueCapped 0x6c280 (stack), GetValueCapped 0x6c2c0 (stack), GetBestDinoSeenWorth 0x26f530 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AActualStaffController: StaffDestroyed 0xe7de0 (branch), CanJumpToStaff 0xe7f40 (regalloc), JumpToStaff 0xe7fb0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ACameraManager: Serialise 0x10ca60 (regalloc), RequestTargetPosition 0x10cbc0 (regalloc), CreateCamera 0x10cc40 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] HermiteTransition: AddKeyToFront 0x10dde0 (branch), QuatSquad 0x10e600 (fp), QuatCalcInnerQuadPoint 0x10e6c0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABuildPlacementState: 0ABuildPlacementState 0x12b3f0 (regalloc), OnInsertion 0x12bc90 (regalloc), DoRemoveState 0x12d740 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ALoadSaveState: StartProgress 0x13e250 (branch), UpdateProgress 0x13e340 (regalloc), FinishProgress 0x13e420 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AScriptMoveState: ProcessInput 0x15b4c0 (regalloc), OnDissolved 0x15ba50 (fp), SetHUDMessage 0x15c020 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASecurityCameraState: 0ASecurityCameraState 0x15d270 (regalloc), 0ASecurityCameraState 0x15d300 (regalloc), AttachScopeCamera 0x15d610 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATacMapState: OnGUIPaintBorder 0x160730 (stack), RenderIcon 0x162f50 (sched), CopyStaticTextureIntoDynamic 0x163680 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATriggerPlaceState: ProcessInput 0x1671f0 (regalloc), SetState_View 0x167920 (regalloc), SetHUDMessage 0x167c20 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFossilMarketDialog: OnActivate 0x1729e0 (regalloc), OnDeactivate 0x172ba0 (regalloc), OnFocusChange 0x172e20 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AToolbarHudElement: 0AToolbarHudElement 0x1b6b20 (regalloc), 1AToolbarHudElement 0x1b6b90 (regalloc), OnBackEvent 0x1b7310 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASteerInteractionManager: CheckForNewInteraction 0x1d2550 (branch), 1ASteerInteractionManager 0x24a240 (branch), Update 0x24a7f0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARoadPath: Initialise 0x227900 (stack), Initialise 0x227d80 (stack), InsertIntoOpenList 0x228360 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AModelRepos: SetRootNodeOffset 0x258870 (branch), GetBaseName 0x259150 (regalloc), GetUniqueName 0x259230 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParser: GetTokenString 0x262ea0 (regalloc), GetTokenNumber 0x262f30 (regalloc), SkipWhiteSpace 0x263100 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUIInputContext: FireWidgetAction 0x273d50 (regalloc), AddWidgetAction 0x273d80 (regalloc), OnActionEvent 0x273f10 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUIRenderObject: 1AGUIRenderObject 0x2788d0 (regalloc), OnUpdate 0x2789d0 (branch), OnRender 0x278a30 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUIRenderModel: 0AGUIRenderModel 0x279cd0 (regalloc), SetModel 0x27a5e0 (sched), SetModelAngle 0x27a6c0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ACheatActivator: 0ACheatActivator 0x65180 (source), 1ACheatActivator 0x65f00 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABalloonSteer: Imp_SetPosition 0x68450 (shrink-wrap), Imp_Update 0x22dff0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUIGameHUD: 0AGUIGameHUD 0x6e400 (regalloc), OnActivate 0x272cd0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AModelInstanceData: 0AModelInstanceData 0x6f190 (regalloc), GetAsMatrix 0x6f270 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGameController: SetAlphaUnitAmbient 0x717b0 (source), UnloadTextures 0x721c0 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AOptions: PutOption 0x75840 (regalloc), PutOption 0x75a10 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASaveData: 1ASaveData 0x7dbf0 (source), TransferFile 0x82420 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATacMapCamera: OnUpdate 0x835b0 (regalloc), HasFinished 0x83620 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAccessorTable: 1AAccessorTable 0x8dcc0 (shrink-wrap), AddAccessor 0x8df30 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFlock: RemoveUnitInternal 0x914f0 (branch), FindUnit 0x92090 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASteerManager: GetDebugColor 0x93df0 (branch), NewVisitID 0x98260 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUIDMap: RetrieveTempPtr 0x99050 (regalloc), DeleteProxy 0x99300 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitFactory: FindUnitType 0x9af70 (branch), 1AUnitFactory 0x9c0a0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitHash: UnitHashCompareExplicit 0x9d920 (regalloc), UpdateTimeStamp 0x9da70 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitIcons: RemoveIcon 0x9dec0 (regalloc), FindIcon 0x9e1d0 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitTerritory: InsertFactorSorted 0xa51d0 (regalloc), IsValidPosition 0xa5a10 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitHelicopterCommon: SetUpgradeEnable 0xd2500 (branch), Imp_IsOrderAllowed_FlyControlOrder 0xd28c0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitRoadBuilding: Serialise 0xd3c00 (regalloc), Deserialise 0xd3c70 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisibleUnit: LoadBaseWalkSpeedScale 0xda040 (regalloc), LoadBaseRunSpeedScale 0xda150 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABuildingAnimationSystem: AddBuilding 0xe1c60 (branch), RemoveAllAnims 0xe1d50 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARangerControllerList: StaffAdded 0xea0d0 (regalloc), StaffRemoved 0xea190 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AServiceTarget: 0AServiceTarget 0xea840 (branch), IsMatch 0xeb020 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASecurityCameraComponent: 0ASecurityCameraComponent 0xefd20 (regalloc), Initialise 0xefe70 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkEntranceComponent: ArrivalEvent 0xf4b00 (branch), Imp_UpdateControl 0xf4d90 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] Camera: Interpolate 0x10d740 (fp), Deserialise 0x10d830 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] TimeScaleTransition: Set 0x10fbf0 (branch), GetFrameData 0x10fc20 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AArtifactPlacementState: Render 0x129430 (regalloc), OnActivate 0x129590 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABalloonWaypointState: 0ABalloonWaypointState 0x129bb0 (stack), BalloonRideTooFar 0x12ab30 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADemolishState: 1ADemolishState 0x130920 (regalloc), DeinitializeSelection 0x1315a0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADemoState: ProcessCommand 0x132810 (branch), ProcessInput 0x132840 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGatePlacementState: 1AGatePlacementState 0x13b7d0 (regalloc), CanGateBePlacedBesideThisPost 0x13d380 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMiniSafariState: SetState_Shoot 0x1558e0 (fp), ReturnToGame 0x155b60 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASafariLayingState: 1ASafariLayingState 0x159a00 (regalloc), ComputePathLength 0x15b020 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATerraformPreset: PayForTerraForm 0x166a30 (regalloc), OnRemoval 0x167040 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AWallLayingState: GetCurSelectedWallNode 0x16ca30 (regalloc), UpdateStatus 0x16cd50 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADinoSummaryDialog: 1ADinoSummaryDialog 0x16ded0 (regalloc), OnRowChange 0x16e690 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADNAInventoryDialog: OnSequenceItem 0x16ff60 (sched), MakeListItem 0x1701c0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AResearchDialog: OnFocusChange 0x177960 (regalloc), OnRowChange 0x178530 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AStructureSummaryDialog: 1AStructureSummaryDialog 0x1787c0 (regalloc), Initialise 0x179280 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitDinosaurDebugDialog: OnHungerValueChange 0x17c130 (regalloc), OnThirstValueChange 0x17c170 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AWeatherForecastPopup: UpdateAllLabels 0x1867b0 (regalloc), OnUpdate 0x187250 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADialogCycleField: Connect 0x187930 (regalloc), OnValueChange 0x187b00 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFossilHuntDialog: 1AFossilHuntDialog 0x18f190 (regalloc), OnUpdate 0x18f680 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFossilHuntGroundSet: IsGroundInSet 0x1966e0 (shrink-wrap), GiveInitialSite 0x196830 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADinopediaPopularityDialog: PrevPage 0x1a09c0 (branch), NextPage 0x1a0b10 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHeadOfficeDialogState: ProcessCommand 0x1a76f0 (regalloc), ChangeDialog 0x1a7af0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APopupHudElement: OnTrigger 0x1b31b0 (branch), SetDefaultPopupLabel 0x1b32a0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AEnvironmentManager: RemoveExcretement 0x1c7160 (branch), GetTerrainScore 0x1c7750 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkStatistics: TimeUpdate 0x1d4b20 (branch), FindStatisticType 0x1d4cc0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADinoInfo: AddCRP 0x1fdd80 (sched), PreCacheModel 0x1fe270 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASafariNetwork: GetRoadPoint 0x21d050 (regalloc), CompareAxis 0x21ddb0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AInteriorAnimatingPath: 1AInteriorAnimatingPath 0x21fba0 (branch), GetUserPosition 0x21fdc0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASafariPath: MoveToFenceValid 0x229aa0 (branch), CanPlaceGate 0x229e00 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABuildingSteer: PostDeserialiseLink 0x22ebb0 (regalloc), AssignSteerInteraction 0x22f850 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADynamicsSteer: Imp_Update 0x22fdd0 (branch), SetVelocity 0x230020 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AKinematicsObstructionArray: GetEarlyStopRadius 0x245a40 (stack), DeleteAll 0x245ad0 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APrimBox: 0APrimBox 0x24f5b0 (regalloc), 0APrimBox 0x24f600 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ALocator: GetForwardX 0x2572b0 (sched), GetForwardZ 0x2574e0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFSMParser: ParseAction 0x25e2c0 (sched), ParseTransition 0x25e580 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASoma: StoreInputWeights 0x266aa0 (branch), ComputeDeltaError 0x266c30 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADinoPerception: Deserialise 0x269270 (fp), GetHighestUnit 0x269440 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisitorAllTypes: 1AVisitorAllTypes 0x281720 (branch), AppendNameWithTypePostfix 0x281cd0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AServoMotor: CreateSound 0x28c530 (regalloc), SetVolume 0x28c690 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] MiniGameParamListNode: Serialise 0x290f40 (regalloc), Deserialise 0x291060 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMiniGameController: AddParam 0x2915e0 (branch), SetParam 0x2916d0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMissionFSM: 0AMissionFSM 0x2a64d0 (regalloc), 1AMissionFSM 0x2a6530 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMissionParser: ParseAssignment 0x2a7e30 (stack), ParseArgument 0x2a8130 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AModel: 1AModel 0x69ef0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitFactoryUnitType: AddUnitStaticData 0x6ca30 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAutoLoadingData: GetVariableAsInt 0x6da50 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAttachedTransform: SetTransformObject 0x6f320 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ALoadTimeProfiler: 1ALoadTimeProfiler 0x72ea0 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFrontEndMainMenuState: ProcessInput 0x86250 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASimJPTerrainPreview: AddBirds 0x8cc20 (fp) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAttachmentObject: OnRenderChange 0x8ec10 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADriveGroup: Result 0x8fce0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFlockManager: Update 0x92650 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitAestheticBoostEffect: GetMonthlyCost 0x99810 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnit: GetDialog 0xc1910 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AActualStaffControllerList: CreateNewStaff 0xcf2a0 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitStaff: JumpToDepot 0xd49b0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABuildingAnimation: PlayAnimation 0xe15e0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABuildingExit: 0ABuildingExit 0xe2590 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADoorAnimation: Update 0xe5340 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ALiftAnimation: CanPathUserExit 0xe60d0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASeparateAnimation: Update 0xe6cc0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAuxAestheticComponent: Initialise 0xec6d0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisFoodData: 1AVisFoodData 0xf9d80 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisRideComponent: JumpTo 0xfb960 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AVisShopComponent: ModifySouvenirType 0xff370 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATurretComponent: DoGunEmergingState 0x108240 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] BlendTransition: Set 0x10eda0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] SequenceTransition: Add 0x110d50 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ReverseTransition: GetFrameData 0x111e00 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFollowCamera: LockHorizAngle 0x113ec0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AInputMap: FindDisplayDoodad 0x116ed0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMiniGameFollowCamera: OnUpdate 0x11c700 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitSelection: OnUpdate 0x126d10 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADinoMoveState: ProcessCommand 0x132f30 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFloraPlacementState: UpdateContextButtons 0x1379b0 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMiniBalloonState: SetState_TakePhoto 0x142660 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMiniRgrAttackState: GetNextMode 0x151540 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APathLayingState: DestroyAllPathDecals 0x158860 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASelectState: SetContextButtonOrder 0x15df50 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AWallAddonPlacementState: CalculateBlockFlags 0x16a2b0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGameDialog: SetSliderField 0x175830 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitBuildingDialog: OnUpdate 0x17a6c0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATutorialPopup: SetHelperIcons 0x183150 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitVaccinationOrderPopup: GetSpeciesNum 0x185dd0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADialogFieldManager: TranslateFloatToInt 0x188a40 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADialogSliderField: UpdateImpl 0x18a800 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARootStateController: GetState 0x18e9a0 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFossilHuntGround: 1AFossilHuntGround 0x191f10 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFossilHuntManager: OnUpdate 0x197a00 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFossilHuntWorldMap: GetIconTypeForGround 0x199ea0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHeadOfficeGameEventDialog: ActivateSoundEvent 0x1a84f0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHeadOfficeMainDialog: 0AHeadOfficeMainDialog 0x1a92e0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHeadOfficePerformanceDialog: OnUpdate 0x1aabf0 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFatalityHudElement: OnHumanFatality 0x1ab3c0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkStatusHudElement: OnStateChange 0x1b2e80 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APriceTagHudElement: OnMoneyPreview 0x1b36f0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitSelectionHudElement: DrawSelectionBoxItem 0x1b84b0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APhotoAlbum: AddPlayerRewardScore 0x1bf680 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APhotoAnalyser: GetAccumlatedWeights 0x1c0800 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATreeAnalyserComponent: LoadAnalyserSettings 0x1c1380 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APhotoAlbumDialog: OnUpdate 0x1c1f10 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAmbientSoundManager: UpdateLightRainSound 0x1c4d00 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ACorporateInfo: TimeUpdate 0x1c5b50 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkTime: UpdateCalander 0x1d5b90 (fp) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AScriptMoveManager: AddTransition 0x1d7820 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ATreeDistribution: ToInt 0x1d84c0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AParkEventLocation: 0AParkEventLocation 0x203960 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AResearchItemRequirement: IsSatisfied 0x20c5d0 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHumanBioDriveGroup: CalcDriveGroup 0x210e50 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AHumanPsychDriveGroup: CalcDriveGroup 0x2111e0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARoadAddonType: LoadModelFile 0x215410 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARoadSegment: 1ARoadSegment 0x21ba00 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASafariPoint: PlayLinkedAnimations 0x21f160 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AInteriorAnimatingPathData: 1AInteriorAnimatingPathData 0x220c90 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AInteriorNetwork: Create 0x2220b0 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AInteriorNetworkData: 1AInteriorNetworkData 0x222780 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUserData: PostDeserialiseLink 0x223f10 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAirSteer: AttachRotationArrival 0x22d250 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ALODRoadSteer: Imp_SetPosition 0x234b80 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASafariSteer: ManualSteer 0x23fc30 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ADynamics: UpdateTumbleEffect_Integrate 0x245290 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ASteerKinematics2D: IsFacingAtDesiredFacing 0x247210 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AManualInteraction: IsFinished 0x247cf0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGeom: Imp_FindRayIntersect 0x24af70 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGeomTemplate: AddGeom 0x24c2f0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] APrim: TestPrimIntersect_Composite_Prim 0x24d970 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAnimatableObjectCreateData: 1AAnimatableObjectCreateData 0x250c70 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAnimationRef: 0AAnimationRef 0x255700 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ARandomAnimations: Update 0x259ec0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFSMState: Update 0x25d540 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AFSM: 1AFSM 0x25d6f0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitBehaviour: ForceBehaviour 0x263930 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ANeuralNet: SWAF 0x265490 (fp) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AUnitNNManager: 1AUnitNNManager 0x2676c0 (source) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AEnclosureAnalyser: GetTotalWorthDinosaursDetected 0x26c780 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUICommands: FindCommand 0x2728e0 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AGUITextureFactory: 1AGUITextureFactory 0x281570 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMissionController: StartCurrentMission 0x2a4500 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMissionFSMState: 0AMissionFSMState 0x2a6740 (regalloc) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AAreaTrigger: DestroyParticles 0x2ab4e0 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AMusterTrigger: 1AMusterTrigger 0x2ac140 (branch) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] AShellParticles: Render 0x2c3470 (sched) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ABINKMoviePlayer: RenderToFrameBuffer 0x2d5bd0 (shrink-wrap) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [ ] ACRIMoviePlayer: ConvertARGBToRGBA 0x2d7120 (stack) | SimJP | rounds 959-965, one attempt | second attempt: see MATCHING_NOTES "Session 2026-12-24, fourth"
- [x] **TManagedPtr reads the pointer again before Delete** (about 80 SimJP functions: 30 open, 48 unwritten; the nine ADinopedia...Dialog constructors, SetFace, ExecuteOrder_Info, AlertFenceJumpBreakout ...) | SimJP | solved in round 958, not applied yet -> applied in round 959
  | give TRefCountBase an inline member that decrements m_iRefCount and returns it, call it in Release and in both operator= of include\TManagedPtr.h (T that has no TRefCountBase base, such as PPropertyValueArray, needs the same member)
  | every file changes: build, then regress.py before keeping it. Evidence: MATCHING_NOTES "Session 2026-12-24, third", form H of Src\SimJP\VarManagedPtr.cpp
- [ ] Leads from the rounds 952-958 | SimJP
  - ARenderer ctor / dtor: TPriList's constructor and destructor (0x479520 / 0x479510) are called out of line. AAnimationRepos and AModelRepos done.
  - AMiniGameState::FindNextTarget / FindPrevTarget, AUnitHelicopterCommon::Imp_IsOrderAllowed_FlyControlOrder, ATacMapState::OnRemoval, AHatcheryComponent::SetCurrentDinoNumber:
    code identical, two equal return blocks in the other order. Three spellings of FindNextTarget changed nothing.
  - AGUITempSoundFactory ctor (0x27ec30): the last calls of TMap::Insert are inlined in the original, ours inlines some in the middle (inline budget).
  - AAnimationState::GetNextAnimation (0x256300): the test `m_oAnimations.Begin() != End()` of the second loop is computed in both branches before it.
  - AMiniGameController::AddParam (0x2915e0), AParamNamedTypeArray (0x262040-0x262500): array element addresses as `(count - 1) * size + data`.
  - AUnitDinosaurDialog and AUnitDinosaurDebugDialog ctors (0x17c820, 0x17b1f0): static accessor tables, guard polarity is an open wall.
  - Class kinds that hide finished functions (??4): AModelReposInitData is a `struct`, AVisitorData and AAccessorCollection::AAccessorTableRef are `class`es in the
    original. APhotoAnalyserComponent / ADinoAnalyserComponent::SetParam (0x14c7c0, 0x1ba510) take (const AParams&, AParams&).
  - ACameraMove, AVisBalloonComponent::Deserialise (0xf55e0): the waypoint count is read again after every step; AParkManager dtor (0x1cce70): 8 bytes of locals too few;
    AParkManager::CreateInitialRoads (0x1d0f70): the TVector2 temporaries share one place in the original (0x14 bytes of locals, ours 0xa4).
  - About 380 unwritten functions up to 600 bytes are declared already and have no `-Op` sign: list them with the declarations in Src\include and next.py.
- [ ] AUnitDinosaur::IsOrderAllowed_Analyse / Subdue (then Heal, Retire, AVisitorInterface::IsOrderAllowed_Rescue, AInteriorPath::IsPathAvailable, AModelRepos::IsRootNodeSetup) | SimJP 0xcb860 | SimJP\AUnitDinosaur.cpp | one attempt | proved in a Var file (round 942): `return rangers->m_iNumControllers > 0 ? (rangers->m_abHaveUpgrade[...] ? true : false) : false;` inside the IsUnitDead test gives the original's three separate returns | write it that way
- [ ] AMiniRgrAttackState::OnCameraUpdate / AFossilHuntManager::AreAllUnlockedSitesExhausted | SimJP 0x153af0 / 0x1977e0 | see tracker | round 941, one attempt | the camera getter of ACameraMove::DynamicCameraTransition (+0x10) has no callers in the original: make it an in-class inline (ACameraMove.h, large rebuild); the second declares its result after the list lookup | second attempt (matched since: OnCameraUpdate) (matched since: OnCameraUpdate)
- [x] ACameraManager::DeleteCamera | SimJP 0x10cc90 | SimJP\ACameraManagerTasks.cpp | removed in 942 | GetScheduler()->GetTree()->Remove(*camera, false), then delete; TNodeTree.h needs the tree links of TTask, which TTask.h of the game side only has as m_data[0x20] | declare TTask's node base first -> MATCH (by round 958)
- [x] AMiniRgrAttackState::SetState_UserDriveVehicle | SimJP 0x151280 | SimJP\AMiniRgrAttackStateModeState.cpp | not built | it calls the protected ACamera::SetFlag(10, false): a friend declaration or an inline of the camera is missing; then SetForwardsOffsetHack(8.0f) when the camera position is 0, else 0.0f | find the inline's name in other callers of flag 10 -> MATCH (by round 951)
- [ ] AFossilMarketDialog::ProcessCommand / OnBuyItemConfirm / RegenerateInventory | SimJP 0x172910 / 0x1731b0 / 0x172c50 | SimJP\AFossilMarketDialogMarket.cpp | round 932, one attempt | ProcessCommand: 0x8D in place with an early return, then 0x3D, base call last; OnBuyItemConfirm: list, next and previous of the item in locals before the tests; RegenerateInventory: `bool empty` computed once and tested twice, list box in a local at the end | second attempt (matched since: ProcessCommand, OnBuyItemConfirm) (matched since: ProcessCommand, OnBuyItemConfirm) (matched since: ProcessCommand, OnBuyItemConfirm)
- [ ] AAwardManager::SerialiseAwardList / AAwardDinoInParkRequirement::IsSatisfied | SimJP 0x20df60 / 0x20f870 | SimJP\AAwardManagerItems.cpp | round 932, one attempt | the original reads the id (item +0x14) and the population (dino info +0x1C) directly: the getters are inline | make them in-class inlines first (matched since: IsSatisfied) (matched since: IsSatisfied) (matched since: IsSatisfied)
- [x] AAwardManager::RegisterRequirement / RegisterEffect | SimJP 0x20e120 / 0x20e250 | include\TMap.h | round 932, one attempt | the original clears `found` before it builds the pair: the insert is written out in TMap, not Add(Pair) | AInputMap::AddInputMapping matches with the present form, test both -> MATCH (by round 958)
- [ ] ASafariLayingState::OnRemoval / Init / DestroyDecals | SimJP 0x15a540 / 0x15a660 / 0x15a790 | SimJP\ASafariLayingStateRoute.cpp | round 932, one attempt | two TVector2 passed by value | order of the locals
- [ ] ARoadNetwork::Create / PreSerialise / GetRoadAddonTypeIndexForModel, ~ARoadNetwork, ASafariNetwork ctor / dtor | SimJP 0x215df0 / 0x217380 / 0x217d80 / 0x215c50 / 0x21c1d0 / 0x21c310 | SimJP\ARoadNetworkGrid.cpp, *Constructor.cpp | rounds 931-932, one attempt | ~ARoadNetwork: the element pointer is read before the index is raised, the count is read once | second attempt (matched since: GetRoadAddonTypeIndexForModel) (matched since: GetRoadAddonTypeIndexForModel) (matched since: GetRoadAddonTypeIndexForModel)
- [ ] AMiniGameState::SetCameraType | SimJP 0x146580 | SimJP\AMiniGameStateCameras.cpp | round 932, one attempt | types 3 and 2 far, 1 in place, then 4; the scope branch has its own UpdateCameraSettings | early return in the scope branch
- [ ] ADNAManager::GetItemIcon, AAmbientSoundManager::SetNewWeather, ADNAManager::ChooseNextSequencingItem / Sell | SimJP 0x201080 / 0x1c3ad0 / 0x202230 / 0x201520 | two attempts used | GetItemIcon was a switch in both; its compares look like an if / else-if chain (MATCHING_NOTES, evening session) | one more attempt only if the user allows it
- [ ] AVisitorInterface::ChangeVisitorDrive / ConsiderLeavingPark / UpdateStateThoughtIcon / ChangeThought / MakePanic | SimJP 0x285470 / 0x285af0 / 0x287e50 / 0x289c20 / 0x284830 | not written | members and the thought tables known since round 932 | ChangeVisitorDrive multiplies by 1 - fee * 0.75 / GetMaxEntryFee()
- [ ] AUnitVehicle dtor / AddParticle / CreateDustParticles / CreateFireParticles | SimJP 0xd50b0 / 0xd8ea0 / 0xd8f10 / 0xd5c80 | not written | need AAnimParticleLibrary::AAnimParticleSetting (0x28-0x80) and the type of the four objects at 0xB4-0xC0 | class first
- [ ] AHelicopterSteer, rest | SimJP 0x230b60-0x233360 | include\AHelicopterSteer.h | members complete | UpdateWaypoint, UpdateStrafeWaypoint, DoState_*, SetNextState; those with `fchs; fadd` are deferred (-Op) | SetNextState first
- [ ] AAmbientSoundManager::Update2DSound / Init2DSounds | SimJP 0x1c4b40 / 0x1c49f0 | SimJP\AAmbientSoundManagerSounds.cpp | two attempts used (switch, else-if chain) | the chain gives the right instructions; only the place of the first body differs (ours second, original last) | find the form in a Var file first
- [ ] Second attempts for round 933: AFoodDispComp::GetPathCodeForName / CanModifyFoodType / ModifyFoodType / CanDispenseNow / StartReleaseFood, AScopeCamera::AttachToUnit(name), ASoundManager ctor / OnUpdate / PlaySound / UnPause, AHelicopterSteer::Command_TranslateWorld / UpdateAesthetics, AAnimatableObject::IsAnimStatePlaying, ASafariNetworkManager::CanPlaceGate / FindGateOwner, AParkInfo::NewVisitorArrival, AUnitVehicle::IsOrderAllowed_Move | SimJP | one attempt each | StartReleaseFood: the test of bits 2 and 8 is written out with an if, not one expression; IsAnimStatePlaying: turn the last condition round; AttachToUnit: null case (-1) first | see scoreall
- [x] AParkManager::ResetFossilHunt / ResetResearchManager | SimJP 0x1cfb30 / 0x1cfc00 | SimJP\AParkManagerSystems.cpp | taken out of round 934 | TScheduler.h does not declare `void DestroyTask(TTask&)`; destroy, CreateTask(m_sClass, this), Create(), Activate(true) | add the import, that rebuilds nearly every file -> MATCH (by round 943)
- [x] ACreditsState rest | SimJP 0x12eae0 / 0x12ec80 / 0x12edf0 | include\AStateClasses.h | the array at 0x7C has an unknown element type (freed with the vector destructor) | recover it from Load / SetDialog -> MATCH (by round 951)
- [ ] Second attempts for round 934: AParkManager::Pause (the bool of Activate after the unit manager is loaded), AFrontEndNewGameState ctor (0x3F0 set before the listeners), ACreditsState ctor / ShowSlide, ADefaultState::OnInsertion (order of the SetContextCommands arguments: 0xC is the last), AAvoidBeaconComponent::ModifyResponseState, AUnitManager::ThrowActionEvent | SimJP | one attempt each | see scoreall | second attempt
- [x] AApplication::OnDestroy | SimJP 0x84dc0 | SimJP\AApplicationMisc.cpp | the file has never compiled: ADummyTask.h does not exist (use ARegisteredClasses.h) and AApplication does not declare its virtuals | base is TApplication (vtable: dtor, OnCreate, OnUpdate, OnDestroy) | derive AApplication from Toshi::TApplication, 74 files include the header -> MATCH (by round 943)
- [x] Rows marked matched without a definition in the build | SimJP 0x14c600 AMiniGameState::GetUnitCollisionRadius, 0x2a66c0 ~AMissionFSMState; Units 0xebc0 AUnitBalloon::GetBalloonSteer; possibly a few TKernelInterface / TGuiInterface / PGUICore rows | | found in round 925 by comparing the tracker with the listings | not in the anti-cheat's numbers | write the two SimJP ones again -> MATCH (by round 951)
- [ ] TManagedPtr::operator=(const TManagedPtr&) | SimJP | include\TManagedPtr.h | round 924 | AMiniGameState::SetGenericDestinationTarget / SetCurrentTarget(proxy) / SetArrowTargetUnit differ only in the order of the two loads (source first) | small Var file with the forms of the comparison, then regress.py
- [ ] TArray iterator loops held in registers | SimJP 0x145df0 / 0x1471c0 | SimJP\AMiniGameStateTargetList.cpp | round 924 | the original keeps the index in a register and reads the array of the member, ours keeps the iterator in memory | compare with a matched TArray loop
- [ ] AMiniGameState, rest | SimJP | include\AMiniGameState.h | layout known since round 924 | ProcessInput, NextVisibleTarget, PrevVisibleTarget, InitTargetFromUnitProxy, UpdateProxUnits, both constructors | the constructors last
- [ ] ASoundManager, rest | SimJP 0x28dfa0-0x290190 | include\FMODSound.h | FMOD 3 calls named since round 923 | OnCreate, OnUpdate, LoadInitialSections, PlaySound3D, SetPitch | add the missing FSOUND_ functions (matched since: IsReadyForMovie) (matched since: IsReadyForMovie) (matched since: IsReadyForMovie)
- [ ] AWallManager, rest | SimJP 0x1e4460-0x1f2210 | include\AWallManager.h | posts known since round 923 | GetWall(AUnit*), SetSelectedWall, AreaIterator, GetTypeInfoForAddon (belongs into AWallManagerAddonNames.cpp); GetWallAddonType / GetWallSectionSize / RenderModel have function-local static objects | AreaIterator member at 0x504
- [ ] AWallUnitNode::GetHealthRatio / SetType, AVisitorInterface::LoadTraits | SimJP | string destructor out of line | round 925 | the file must define TOSHI_STRING_ASSIGN_NOT_INLINED (MATCHING_NOTES "Unit attributes")
- [x] AGeomTemplate / AGeomTemplateInstance / BoneGeomInstance | SimJP 0x9c5c0-0x9c680, 0x24b070-0x24c430 | not written | about 25 functions behind one missing class | constructor first -> MATCH (by round 951)
- [ ] Next classes by unwritten functions | SimJP | not written | ACreatureSteer 19, ATacMapState 19, AUnitDinosaur 17, AParkManager 16, ARootTask 15, ASafariNetwork 15, AVisSafariComponent 14, ABalloonWaypointState 13, ADNAInventoryDialog 13, ATreeDistribution 13 | structure from the constructor
- [x] AUnitFood::StaticGetOrders / GetOrders | SimJP 0xcf510 / 0xcf4c0 | SimJP\AUnitFoodOrders.cpp | written in round 861, the other unit classes match with the same form | the original inlines the empty InsertOrders; shape VarN26 Fs01 matched, the real file does not | compare the two (class layout, InsertOrders visible) -> MATCH (by round 943)
- [ ] TGUIInterface::InitialiseStatic | TGuiInterface | TGuiInterface\TGUIInterface.cpp | the same source matched as a test shape in SimJP (VarN25 Gi01) | early return placed inline instead of at the end | find what differs in the real file (flags, earlier functions)
- [ ] TScheduler::CreateTask / DeleteTaskAtomic / dtor | TKernelInterface 0x24c90 / 0x25040 / 0x24be0 | TKernelInterface\TSchedulerCalls.cpp, TSchedulerDelete.cpp, TScheduler.cpp | written in round 848, rest of the class matches | CreateTask: the original keeps `&node` (TNode) in ebx and the tree root on the stack, so TNodeTree::Insert goes through node accessors; dtor: our build inlines TNodeTree::DeleteRecurse once, the original calls it | change TNodeTree.h, then check regress.py (TRenderInterface uses it too)
- [x] Widget InitialiseStatic with the property loop (AGUIRenderObject, AFossilHuntRegionMap, AFossilHuntGroundMap; not written: AFossilHuntWorldMap, AGUIRenderModel, about 20 PGUICore / TGuiInterface classes) | SimJP 0x277f50 / 0x198710 / 0x194b80 | SimJP\AGUIRenderObject.cpp is the model | source is complete, one wall left | the original inlines TArray::SetCapacity into Add, ours calls it (same in TInputDevice::Latch) | find why SetCapacity is inlined; this decides all of them (solved in rounds 969-973: TArray::SetCapacity calls Clear, Add is `T& slot = AddEmpty(); slot = value;`; still open: AFossilHuntRegionMap, AGUIRenderObject)
- [ ] PGUIMenuTree::dtor | PGUICore 0x10030 | PGUICore\PGUIMenuTree.cpp | round 850 | one list member at +0x30 is still a pad (nodes freed with tfree, no destructor) | find the node type in AddMenus / RemoveMenus
- [ ] PGUIMenuBar::dtor / PGUIMenuDialog::dtor | PGUICore 0xde30 / 0xe750 | include\TListenerList.h | members known since round 846 | registers of the listener loop differ (`this` and the list head swapped), 11 shapes tried (VarN16 Lb) | other form of TListenerList or TDList
- [x] PPropertyWriter::Save / TInputDevice::IsLatched | PPropertyParser 0x81a0 / TInputInterface 0x14e0 | include\TArray.h | matched until round 850 | round 851 changed the store order in the empty branch of TArray::Begin, which fixed 29 DeinitialiseStatic functions and broke these two | an Iterator / Begin form (or a second loop form) that serves both; test shapes first, then regress.py -> MATCH (round 856, Iterator(TArray&))
- [ ] TNodeList::InsertTail callers | TGuiInterface, TRenderInterface, PGUICore | Src/include/TNodeList.h | one header change decides about ten functions | NOT_MATCHING.md 2026-12-16 | local for End() before the stores
- [ ] AAnimationSystem vtable | SimJP.exe | Src/include/AAnimationSystem.h | about 25 pure virtual slots missing | exported vtable, 55 slots | declare them in order, then AAnimatableObject::UpdateAllBones (slot 46)
- [ ] (only if the anti-cheat ever allows -Op; the flag was removed in round 832) SimJP entries of COMPILER_LIMITED.md filed for fp or stack before round 828 | SimJP.exe | | filed without -Op | one re-check each | rebuild result since round 828
- [ ] TInputDXInterface::EnumerateDeviceCallback | TInputDXInterface 0x3890 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TInputDevice::ProcessRepeats | TInputInterface 0x1560 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TMemory::dtor | TKernelInterface 0x1ec30 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TCameraViewportHandler::GetRenderer | TRenderInterface 0xeb30 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TRenderInterface::DestroyResourceTypeRecurse | TRenderInterface 0xc1f0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [x] TSkeleton::GetBone | TRenderInterface 0x80f0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order -> MATCH (by round 829)
- [ ] TSkinMesh::dtor | TRenderInterface 0x180d0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TTransformObject::GetLocalMatrix | TRenderInterface 0x11db0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TGUIStyle::InitialiseStatic | TGuiInterface 0x15da0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TGUIWidget::InitialiseStatic | TGuiInterface 0x1b510 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TGUIWindow::InitialiseStatic | TGuiInterface 0x21660 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TSumOfMinterms::ctor | TKernelInterface 0x1f160 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [x] TAnimation::GetSequencePtr | TRenderInterface 0x8740 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order -> MATCH (by round 829)
- [x] TKeyframeLibraryInstance::dtor | TRenderInterface 0x68f0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order -> MATCH (by round 829)
- [ ] TKeyframeLibraryManager::DebugDump | TRenderInterface 0x58e0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TResource::IsValid | TRenderInterface 0x12f20 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [x] TSkeleton::GetSequence | TRenderInterface 0x80b0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order -> MATCH (by round 829)
- [ ] TSumOfMinterms::ctor | TKernelInterface 0x1f1f0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TSumOfMinterms::ctor | TKernelInterface 0x1f260 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TLightingNode::Render | TRenderInterface 0x103d0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TTerrainObject::Render | TRenderInterface 0x116a0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TGUILayoutManager::DeinitialiseStatic | TGuiInterface 0x12580 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TInputDXDeviceKeyboard::EnumObjectCallback | TInputDXInterface 0x2a60 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] TThreadManager::FindThread | TKernelInterface 0x7e50 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [x] TModel::CreateInstance | TRenderInterface 0x9670 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order -> MATCH (by round 829)
- [ ] TSun::ComputeAttenuation | TRenderInterface 0x18da0 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order
- [ ] PProperties::PutPropertyUnique | PPropertyParser 0x1390 | | 'inl' group: original calls a helper our build inlines | inl | test the inline-budget lead (FROM_ZOO.md 1) and definition order

Seeded 2026-11-13 with NOT_MATCHING.md's 'inl' group (FROM_ZOO.md lead 1). The rest of NOT_MATCHING.md
(regalloc, shrink-wrap, branch, ...) is the wider backlog once this list is done.
- [ ] TGUIInterface::FindWidgetClass/FindLayoutClass/FindComponentClass | TGuiInterface | | shrink-wrap: original loads the name once before the loop, no register pushes | shrink-wrap | 1/2 attempts used; try a different loop shape
- [ ] TGUIInterface::FindFont | TGuiInterface | | shrink-wrap, filed compiler-limited 2/2 | shrink-wrap | one re-check only
- [ ] TGUIInterface::DeleteAllSkus | TGuiInterface | | regalloc (original uses ecx), 1/2 | regalloc | m_oSkus.Clear()
- [ ] TGUIScreen DoButtonPress/DoPointerMove family | TGuiInterface 0x15200 | | operate on the TGUIInputManager subobject at +0x8c, needs TGUIInputManager slot 5 | class | declare input-manager slots first
- [ ] TGUIWidgetAction new/delete/GetFreeList | TGuiInterface | | freelist family, needs the forbidden stamping macro | wall | ask the user
- [x] TGUIFunction copy ctor (+ Sawtooth/Sine/Constant ctors) | TGuiInterface 0x72d0 | | original copies +8,+4,+0x10,+0xC; reordering the mem-initialisers changed nothing | regalloc | 1/2 used; look for a different copy shape -> MATCH (by round 829)
- [ ] PGUIRowData/PGUIItemData Clone + copy ctors | PGUICore 0x6060/0x60a0/0x6170/0x61b0 | | classes are abstract in our headers (TObject pure virtuals GetClass etc. not declared); original copy ctors copy only +0x14/+0x18 (RowData) and +0x10/+0x14 (ItemData) | class | declare the TObject slots, then Clone = new(tmalloc(size,0,-1)) X(*this)
- [ ] TIndexBlockResource IsLocked/Invalidate/Unlock | TRenderD3DInterface 0xbc00/0xbc90/0xba20 | | same source shape as the matching TVertexBlockResource versions but regalloc differs (orig mov eax,[ecx+0x44]; test; ours edx/xor) | regalloc | 1/2 used
- [ ] TVertexBlockResource ctor + HALBuffer sub-struct layout | TRenderD3DInterface | | member +0x54..0x74 layout unconfirmed | class | check ctor against dtor/CreateHAL
- [ ] TRenderCaptureD3D ctor | TRenderD3DInterface | | original inlines the base ctor, ours calls the import | shrink-wrap | 1/2 used
- [ ] TModelD3D | TRenderD3DInterface | | TModel.h slot names disagree with the real slots (Create/Delete/Load/Unload/LoadTMDHAL) | class | rename slots from TRenderInterface sources first
- [ ] Vertex/Index pool + factory resources, TD3DAdapter covariance for GetCurrentDevice, TTEXTURERESOURCEFORMAT enum values 1/2, imported Clamp 0x1003f16c, TRenderCaptureD3D::Request (832 B), TD3DAssert definition, ms_oFreelist ctor args | TRenderD3DInterface | | structural | class | one line per class when picked up
- [ ] TRenderD3DInterface::IsTextureFormatSupported(TTEXTURERESOURCEFORMAT) | 0x8560 | TRenderD3DInterface\TRenderD3DInterface.cpp | 2/2 used, branch | original puts the format 1 block (mov eax,0x15) at the end and the je for 1 jumps there; both if-chain and local-variable forms give an earlier target | branch | try a switch; also overload IsTextureFormatSupported(_D3DFORMAT) 0x85b0 needs the Device/adapter helper chain (0x79b0, 0x7740) named first
- [ ] TRenderD3DInterface::Supports32BitTextures | 0x8630 | TRenderD3DInterface\TRenderD3DInterface.cpp | filed 2/2, orig keeps esi, ours ebp; ours also merges the two return-false paths | regalloc | depends on IsTextureFormatSupported shape
- [ ] TMSWindow::Destroy | 0x5990 | TRenderD3DInterface\TMSWindow.cpp | 1/2 used: original CALLS GetHWND/Disable (ours inlines them), same in the ctor 0x5810 (calls Destroy) | inline | ctor/Create/Destroy probably sit in another TU than the accessors (TRenderD3DInterface.cpp?); test moving them
- [ ] TVertexBlockResource::DestroyHAL | 0xa8f0 | TRenderD3DInterface\TD3DVertexBlockResource.cpp | 2/2 used, SAFE_RELEASE macro now in d3d8min.h (index DestroyHAL and DestroyDisplay match with it), vertex frame is 4 bytes bigger (esp+0xac vs 0xa8) | stack | original has one more local, probably the factory/vertex format pointer
- [ ] TRenderD3DInterface::DestroyAdapterDatabase | 0x9ad0 | TRenderD3DInterface\TRenderD3DInterface.cpp | 1/2 used, shrink-wrap (orig push ebx/call import first, ours sub esp,0xc); node pointer = object + 4 (TRenderAdapter has a vtable before its TNode) | shrink-wrap | TNodeList T* vs node pointer conversion
- [ ] TOrderTable::DeregisterMaterial/Render | 0x5ef0/0x5ff0 | TRenderD3DInterface\TOrderTable.cpp | not tried: DeregisterMaterial is the InsertTail family wall; Render needs the TRenderInterface C export _TRenderInterface_GetFlushShaderSorted@0 (undeclared) | class | declare the export first
- [ ] TRenderD3DInterface BeginScene/EndScene/Update/Create/Destroy/LoadShaders/ResetDevice/LostDevice, GetMaxTextureWidth/Height (Device caps helper 0x7740), ConnectDefaultViewportHandlers (listener class 0x47a0), IsCapableColourCorrection (D3DCAPS8 struct), TransformGamma (x87 + TMath::Pow), D3DGetErrorString/DescriptionString (internal helpers 0x3386b/0x38b87), TD3DAssert | TRenderD3DInterface | | need device/emitter/TWString/TCString structure | class | one class header (emitters + TWString) unlocks most of them
- [ ] TIndexBlockResource implicit copy ctor | 0xbd90 | TRenderD3DInterface\TD3DIndexBlockResource.cpp | 2/2 used: original copies +0x4c as a dword while the default ctor zeroes a word there | source | the member at +0x4C is probably a small struct or a pair that ICC copies as one dword; ours (two ushorts) copies the word only
- [ ] AWeatherManager::RenderLightning | 0x1fcca0 | SimJP\AWeatherManager.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [x] ADinoInfo::CanCreateDino | 0x69680 | SimJP\ADinoInfo.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [ ] AUnitHelicopter::SetDefaultFuelTankSize | 0xd3700 | SimJP\AUnitHelicopter.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [ ] AUnitHelicopter::SetFuelTankSize | 0xd3730 | SimJP\AUnitHelicopter.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [x] ARootState::GetCurrent | 0x18e5a0 | SimJP\ARootState.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [x] APlayerInfo::ModifyEntryFee | 0x1d5ff0 | SimJP\APlayerInfo.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [ ] AWeatherManager::GetWindStrengthAsMag | 0x1fcce0 | SimJP\AWeatherManager.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [ ] AWeatherManager::GetWeatherInterp | 0x1fcd40 | SimJP\AWeatherManager.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [x] ADinoInfo::RemoveFromSelectedSet | 0x1fe240 | SimJP\ADinoInfo.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [x] AParkEventSystem::IsFolderSetEmpty | 0x2073a0 | SimJP\AParkEventSystem.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [x] AVisSafariComponent::IsPreventedByWeather | 0xfdc20 | SimJP\AVisSafariComponent.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [ ] ATurretComponent::CanFireGun | 0x1090b0 | SimJP\ATurretComponent.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [x] AUnitVaccinationOrderPopup::EnableSpeciesButton | 0x186400 | SimJP\AUnitVaccinationOrderPopup.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category source | source-level difference (types/referents) -> MATCH (by round 943)
- [x] AVisitorInterface::CanBeRescued | 0x2855d0 | SimJP\AVisitorInterface.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [x] AVisitorInterface::IsRainingAndNeedUmbrella | 0x286170 | SimJP\AVisitorInterface.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [ ] AVisitorInterface::GetVisitorDriveThresholded | 0x6af50 | SimJP\AVisitorInterface.cpp | parked by Sonnet session 2026-12-13 | 3/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [ ] AFollowCamera::ConstMaxPitch | 0x114320 | SimJP\AFollowCamera.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [x] AParamNamedType::AccessCanModify | 0x261550 | SimJP\AParamNamedType.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms -> MATCH (by round 943)
- [ ] ADriveSystem::Subsume | 0x908f0 | SimJP\ARegisteredClasses.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [ ] AAxon::SetWeight | 0x264890 | SimJP\AAxon.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [x] AHurtDrive::Need | 0x213960 | SimJP\AHurtDrive.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category shrink-wrap | callee-save placement differs -> MATCH (by round 943)
- [x] AStructureSummaryDialog::ShowBuilding | 0x179560 | SimJP\AStructureSummaryDialog.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AFrontEndNewGameState::OnFocusChange | 0x87a50 | SimJP\AFrontEndNewGameState.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [ ] AActiveUnit::SetMass | 0xacfb0 | SimJP\AActiveUnit.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category stack | reorder locals / check temporaries
- [x] AServiceTarget::IsValid | 0xeafa0 | SimJP\AServiceTarget.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category shrink-wrap | callee-save placement differs -> MATCH (by round 943)
- [x] AHatcheryComponent::SetDinoPopControlEnabled | 0x1065a0 | SimJP\AHatcheryComponent.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [ ] ACamera::SetFieldOfViewDegrees | 0x10c6f0 | SimJP\ACamera.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category fp | x87 ordering
- [ ] ACorporateInfo::GetCurrentCEO | 0x1c5b20 | SimJP\ACorporateInfo.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category sched | instruction order only
- [x] APrimPlugin::IsPrimIntersectSupported | 0x24fdc0 | SimJP\ARegisteredClasses.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] ARoadPath::IsLast | 0x2286b0 | SimJP\ARoadPath.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AUnitBuildingDialog::OnDeactivate | 0x17a700 | SimJP\ADialogClasses.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AParkTime::IsNewQuarterSecond | 0x6ac80 | SimJP\AParkTime.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category source | source-level difference (types/referents) -> MATCH (by round 943)
- [x] AParkTime::IsNewSecond | 0x6aca0 | SimJP\AParkTime.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category source | source-level difference (types/referents) -> MATCH (by round 943)
- [ ] AUnitComponent::UpdateControl | 0x6d8b0 | SimJP\AUnitComponent.cpp | parked by Sonnet session 2026-12-13 | 2/2 used, category branch | block/return shape differs; try other if/else or early-return forms
- [ ] AActiveUnit::CanFlock | 0xa9900 | SimJP\AActiveUnit.cpp | parked by Sonnet session 2026-12-13 | 3/2 used, category stack | reorder locals / check temporaries
- [ ] AActiveUnit::IAmLarge | 0xb9010 | SimJP\AActiveUnit.cpp | parked by Sonnet session 2026-12-13 | 3/2 used, category stack | reorder locals / check temporaries
- [ ] AActiveUnit::IAmSmall | 0xb9070 | SimJP\AActiveUnit.cpp | parked by Sonnet session 2026-12-13 | 3/2 used, category stack | reorder locals / check temporaries
- [x] AVisibleUnit::SetHashing | 0xdc1d0 | SimJP\AVisibleUnit.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AVisibleUnit::SetControl | 0xdc210 | SimJP\AVisibleUnit.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AVisibleUnit::SetMovement | 0xdc250 | SimJP\AVisibleUnit.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AVisibleUnit::SetAesthetics | 0xdc290 | SimJP\AVisibleUnit.cpp | parked by Sonnet session 2026-12-13 | 1/2 used, category regalloc | register allocation only; check widths, local order, helpers -> MATCH (by round 943)
- [x] AResearchItem::AreRequirementsSatisfied | - | SimJP\AResearchItemRequirements.cpp | parked handed off by Sonnet session 2026-12-13 (later) | 2/2 used, category branch | loop exit shape -> MATCH (by round 943)
- [x] AAwardItem::AreRequirementsSatisfied | - | SimJP\AAwardItemRequirements.cpp | parked handed off by Sonnet session 2026-12-13 (later) | 2/2 used, category branch | loop exit shape, same as AResearchItem -> MATCH (by round 943)
- [x] AResearchManager::FindItemByName | 0x20b4e0 | SimJP\AResearchManagerFindInList.cpp | handed off by Sonnet session 2026-12-13 (later) | 1/2 used, category branch; AAwardManager::FindItemByName (0x20e680) is the same shape | original frame stores the iterator one slot higher; check TPCString comparison helper -> MATCH (by round 943)
- [x] AVisComponent::Deserialise | 0xf7c70 | SimJP\AVisComponentLoad.cpp | handed off by Sonnet session 2026-12-13 (later) | 1/2 used; original calls vtable slot 0x94, ours 0x90 | vtable order of AVisComponent (overloaded or missing virtual before GetDinoHabitatQualities) -> MATCH (by round 943)
- [ ] AFrontEndDemoState::AFrontEndDemoState | 0x85540 | - | handed off by Sonnet session 2026-12-13 (later) | not written | unnamed callee 0x58e320
- [ ] AGUIInputContext::FireWidgetAction | 0x273d50 | - | handed off by Sonnet session 2026-12-13 (later) | not written | needs class layout
- [ ] ASafariNetwork::CreateAllSegments | 0x21ddf0 | - | handed off by Sonnet session 2026-12-13 (later) | not written | needs members and container types
- [ ] AAreaTrigger::Deserialise | 0x2ab240 | - | handed off by Sonnet session 2026-12-13 (later) | not written | collider helpers
- [x] ARoadPath::DoesContainRoadPoint | 0x2281f0 | SimJP\ARoadPath.cpp | handed off by Sonnet session 2026-12-13 (later) | not written | ARoadPath looks like it holds a TNodeList<ARoadPathNode> at +4 -> MATCH (by round 943)
- [ ] ASteerManager::FreePath | 0x986a0 | - | handed off by Sonnet session 2026-12-13 (later) | not written | needs path pool types
- [ ] AMissionController::ClearFossilGrounds | 0x2a5b50 | - | handed off by Sonnet session 2026-12-13 (later) | not written | needs members
- [ ] ALODRoadSteer::Arrive | 0x234fc0 | - | handed off by Sonnet session 2026-12-13 (later) | not written | needs road types
- [ ] AActualStaffControllerList::GetSerialisationReference | 0xe8470 | - | handed off by Sonnet session 2026-12-13 (later) | not written | needs list layout
- [ ] ACommonBuildingComponent::AddDirtiness | 0xee3b0 | - | handed off by Sonnet session 2026-12-13 (later) | not written | x87
- [ ] AVisitorInterface::ExecuteOrder_DebugMakeHappy | 0x286370 | - | handed off by Sonnet session 2026-12-13 (later) | not written | unnamed callee 0x687e50
- [ ] ATerrainSelection::GetSelectedHeight | 0x1226a0 | - | handed off by Sonnet session 2026-12-13 (later) | not written | global 0x85006c
- [ ] ATriggerPlaceState::DestroyDecal | 0x167f20 | - | handed off by Sonnet session 2026-12-13 (later) | not written | global 0x85006c
- [ ] AParkManager::FillAccessorCollection | 0x1d23c0 | - | handed off by Sonnet session 2026-12-13 (later) | not written | long list of accessor registrations
- [ ] AHelicopterSteer::Serialise | 0x230340 | 736 | handed off by Sonnet session 2026-12-13 (evening) | not written | field labels and offsets are all in the PutValue calls
- [ ] AHelicopterSteer::Deserialise | 0x230620 | 832 | handed off by Sonnet session 2026-12-13 (evening) | not written | two GetClassVersionMajor branches at the end
- [ ] A*HudElement::SetHudVisibility (12 functions) | - | - | handed off by Sonnet session 2026-12-13 (evening) | not written | needs the common HUD element base class (vtable slot 0x2c = 0x5ae580, not exported)
- [ ] AUnit::Deserialise | 0xc1fb0 | - | handed off by Sonnet session 2026-12-13 (evening) | parked, regalloc 1/2 | this and data land in swapped registers
- [ ] AAvoidBeaconComponent::Deserialise | 0xed3a0 | - | handed off by Sonnet session 2026-12-13 (evening) | parked after 2 | our frame is 0x10, original 0x8 (the two state temporaries should share a slot)
- [ ] ADinoLureComponent::Deserialise | 0x101640 | - | handed off by Sonnet session 2026-12-13 (evening) | parked, stack 1/2 | original keeps totalDays as an 80-bit temporary (frame 0x18)
- [ ] AVisFoodComponent::Deserialise | 0xf9080 | - | handed off by Sonnet session 2026-12-13 (evening) | parked after 2, branch | tried both if/else orders of the default case; block layout still differs
- [ ] AVisShopComponent::Deserialise | 0xff0f0 | 160 | handed off by Sonnet session 2026-12-13 (evening) | parked, branch | default-value getter for int: the default case is laid out first in ours; reordering the if/else in ASaveData.h did not change it
- [x] AParkTime::IsNewQuarterSecond / IsNewSecond | 0x6ac80 / 0x6aca0 | SimJP\AParkTime.cpp | cloud session 2026-12-14 (round 781) | third try, new evidence | the original compares with jae, so the source is `>=` (round 781 writes `>= 0.25f` / `>= 1.0f`); the 3/2 count came from a header re-hash, not a new attempt -> MATCH (by round 943)
- [x] AParkTime::Deserialise | 0x6a9e0 | SimJP\AParkTime.cpp | cloud session 2026-12-14 (round 781) | regalloc after round 781's call-set fix | the quarter-second loop loads 0.25 from a file-level float at VA 0xd2ffec (not exported), negates it with fchs and keeps the loop value in [esp+8]; Create's emitter Throw is inlined (Create now sits after Deserialise) -> MATCH (by round 951)
- [ ] Object-pointer save helpers (SequenceTransition, ATriggerManager, AActualStaffControllerList, AScriptMoveManager, ARootTask, Hermite/Reverse/TimeScaleTransition Serialise and Deserialise) | - | - | cloud session 2026-12-14 | not written | all call unexported ASaveData template helpers (0x512840 "PtrArray" writer, 0x5127b0 object writer with "IsNull"/"ClassName", 0x512720 reader, 0x6ad4e0/0x6ad1f0 and 0x4e9330/0x4e9050 TNodeList writers/readers, 0x47d860/0x47d7d0); the helpers need declaring in ASaveData.h first
- [x] AFossilHuntRegionMap::Serialise / Deserialise, AFossilHuntWorldMap::Serialise | 0x1995b0 / 0x1995d0 / 0x19a020 | - | cloud session 2026-12-14 | not written | they call the imported TGUIWidget::Serialise/Deserialise, so the class needs Toshi::TGUIWidget as its base (m_bPacked at 0x84 is TGUIWidget's m_bValidated); no SimJP widget derives from TGUIWidget yet -> MATCH (by round 951)
- [x] AAutosaveManager (ctor, OnCreate, OnActivate, OnDeactivate, dtor, SerialiseOptions, DeserialiseOptions) and ARootTask::Create* -> written in round 781 (Src/include/TTask.h now declares Toshi::TTask; task classes rebased on it); the Allocate* functions are still open, see the AApplication line below
- [ ] ARootTask::Allocate* (AllocateGameStateController, AllocateSoundSystem, AllocateMissionController, AllocateCameraManager, AllocateARenderer, AllocateGUISystem, AllocateAnimationSystem) | 0x7c570.. | - | cloud session 2026-12-14 (round 781) | not written | they read the kernel from g_oTheApp+4 (TApplication::m_pKernel) and call TKernelInterface::GetScheduler and TScheduler::CreateTask(TClass&, TTask*); AApplication must first derive from Toshi::TApplication (its ctor calls TApplication's ctor import, and m_unk00[0x1C] is exactly sizeof(TApplication)), and TApplication.h needs an import mode
- [ ] AMissionController::OnDestroy | 0x2a30f0 | - | cloud session 2026-12-14 (round 781) | not written | reads GetRootTask()->m_pOptions with no call, so ARootTask::GetOptions is probably an inline in the header (it is also an exported function); ARootTask.h's stub AGameController clashes with AGameController.h, so a TU cannot include both
- [ ] AMissionController / AGUISystem constructors and CONCRETE factories | 0x2a2e60 / - | - | cloud session 2026-12-14 (round 781) | not written | AMissionController's ctor sets up three inline list heads at 0x24..0x54 (the header's m_iMission at 0x24 is probably wrong); sizes are now right (AMissionController is 0xb0; AGUISystem still needs a 4-byte tail pad to reach 0x1a0)
- [ ] ACamera on TTask | - | SimJP\ACamera.cpp | cloud session 2026-12-14 (round 781) | not done | ~ACamera calls TTask's dtor import, so ACamera derives from Toshi::TTask; its header still has padding virtuals vf3..vf12 for TTask's slots. Rebasing it opens ACameraManager::OnActivate/OnDeactivate/OnCreate
- [ ] ARootState vtable order | - | Src\include\ARootState.h | cloud session 2026-12-14 (round 781) | not done | classes.csv gives slots 3..19: ProcessControllerLoss, ProcessLostInput, ProcessInput, ProcessCommand, OnUpdate, OnInsertion, OnRemoval, OnActivate, OnDeactivate, Render, TransferControlTemporary, TransferControl, RemoveSelf, ReturnToState, ReturnToExactState, ParentAllowed, FlushUnitProxy; our header's order differs (run regress.py after fixing)
- [x] AUnitNNPerception / AResearchBuildUnitEffect / ADriveSystem / ASteer ctors | 0xa3ae0 / 0x699d0 / 0x490910 | SimJP\AUnitNNPerception.cpp | cloud-free session 2026-12-15 (rounds 785-799) | written, DIFF [source]: original calls 0xd8cec0 (TObject base ctor via a non-import slot) | scoreall says relocation target differs; not fixable from source with imports | find what makes ICC call 0xd8cec0 (CreateObject with tmalloc?) before retrying -> MATCH (by round 951)
- [ ] AUnitFood / AUnitRoadBuilding / AUnitStaff / AUnitArtifact ctors | 0xcfb70 / 0xd4050 / 0xd42f0 / 0xc39b0 | - | session 2026-12-15 | not written | headers derive from TObject, originals call AActiveUnit / AUnitBuilding / AVisibleUnit ctors | base-class rebasing needed first | see AActiveUnit hierarchy
- [ ] ADoorAnimation / ALiftAnimation / ASeparateAnimation / ASimpleAnimation ctors | 0xe5230 / 0xe7920 | - | session 2026-12-15 | not written | low-nibble bitfield flags and an ANamedAnimation array; header has only a 2-bit m_uiState | re-derive the flag layout from the disassembly
- [ ] ALocatorSet / ARoadAddonType / ASafariNetworkManager / AAwardItem / ADNAItem / ADinoList ctors | 0x67f00 and others | - | session 2026-12-15 | not written | header layouts do not match the originals (ARoadAddonType has no vtable at 0, ALocatorSet lists at 0x10/0x20) | verify the layout with fields.py first
- [x] AUnitVehicle forwarders (CmdRequestUserControl, CmdRemoveUserControl, IsUnitInBuilding...) / AUnit::SetPosition, SetFacing, GetCurrentlyInsideBuilding | 0x4c2a50 / 0x4c2a30 / 0x4c2950 | SimJP\AUnit.cpp | session 2026-12-15 | not written | forward to m_pSteer vslots 0x100 / 0x10c / 0x124 / 0x150 which ASteer does not declare (it ends near slot 45) | work out which class m_pSteer really is and declare its slots -> MATCH (by round 943)
- [ ] AActiveUnit AParam::GetFloat family (12 functions: IsAwayFromFlock, SetSpeedDirect, SetVisibility, SetVariable, AMission::StartTimer...) | - | SimJP\AParam.h | session 2026-12-15 | filed COMPILER_LIMITED after the round 789 experiment changed AParam::GetFloat | the old shape (early return of m_fValue) is back in round 790; the filed entries need the one re-check after GetFloat matches again | do not touch GetFloat's shape
- [ ] PGUICore DeinitialiseStatic (22 functions) / PGUITRRenderObject::dtor / PGUITRViewportHandler::GetRenderer / TLineMeshHAL::ctor | - | PGUICore, PGUIRenderer, TLineShaderD3D | session 2026-12-15 | regalloc walls (iterator, callee-saved register choice) | 1-2 attempts spent | classify as wall class 4 only after helper recovery
- [ ] ATriggerManager / ATreeDistribution / ASoma ctors | - | - | session 2026-12-15 | MATCH after stores in original order and 0.0f members | note: immediate-0 stores mean a float member; register-0 stores mean an int | none
- [ ] TTerrainMeshHAL / TTerrainMaterialHAL / TGrassMeshHAL / TWaterMaterialHAL / TWaterShaderHAL ctors | 0x10960 / 0x10a10 / 0x15480 / 0x16740 / 0x16a60 | TTerrainShaderD3D\*.cpp | session 2026-12-15 (round 800) | written, DIFF at +5 [source]: the original calls a local base ctor (0x100015a0, 0x100017e0, 0x10011760, 0x10015d60, 0x10015ab0), ours does not | TGrassMaterialHAL ctor (members at 0x40/0x44) not written | find which header-defined TMesh/TMaterial/TShader base ctor the DLL compiles locally
- [ ] AUnitBuilding::GetHealthRatio | 0xc9000 | SimJP\AUnitBuilding.cpp | session 2026-12-15 | DIFF regalloc 1/2 (ours pushes ebx, original edi; health read before GetUnitStaticData, float temp via stack) | tried int local first and a float result local | the original probably inlines ACommonBuildingComponent::GetHealthRatio from the header
- [ ] CreateObject/CreateObjectInPlace with `relocation target differs: __imp_?tmalloc... original uses 0xd8cec0` (AAttachmentObject, ALinkedAnimation, ADinoVetControllerList, AVisShelterComponent, APlayDrive, AServoMotor, AMiniGameController...) | - | SimJP\*.cpp | session 2026-12-15/16 (round 812) | TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE matches when the ctor is matched; these 2/2 fail on the allocator call target | find which allocator wrapper the original calls (0xd8cec0)
- [x] InitialiseStatic accessor-table registrations (~26: AAvoidBeaconComponent, AVisComponent, AUnitBuilding, AUnitDinosaur, AStaffController, ATurretComponent ...) | - | SimJP\*.cpp | session 2026-12-16 | original builds AAccessorTable (Initialise(0)) then new AAccessor(name, get, set, modify) + AddAccessor; no source yet; needs AAccessorTable.h | write one class as the model -> MATCH (rounds 826-847: all accessor tables, last ACommonBuildingComponent and AVisitorInterface)
- [ ] AGameDialog vtable order | - | SimJP\include\AGameDialog.h | session 2026-12-16 | header declares virtuals in wrong order (correct slots in Notes\classes.csv: 4 ProcessInput ... 16 UpdateFields); ForceUpdateFields/OnUpdate call slot 0x14 instead of 0x40 | reorder and check all subclasses
- [ ] ~165 classes with unwritten ctors whose CreateObject mismatches (AResearchUpgradeUnitEffect, AAwardTrophyEffect, ASteerInteractionNode list-node members; AFreeCamera/ADebugCamera done in 814) | - | SimJP\include | session 2026-12-16 | headers often have wrong bases/placeholders; AUnitFood, AInteriorNetworkData, AParkEventUnit headers derive TObject but original bases are AActiveUnit/AUnitStaticData | fix header bases first
- [x] AActiveUnit::HasMusterTarget (const) | 0xa7a30 | SimJP\include\AActiveUnit.h | session 2026-12-16 | DIFF branch 2/2: original falls through to the null return (jne body; xor eax,eax; ret) | tried early returns and nested if | block order of an inline dllexport function -> MATCH (by round 943)
- [ ] ATarget::OnUpdate / AFollowCamera::InputRotateRight / InputPushLeft / ATacMapCamera::InputRotate* | 0x120140 / 0x114410 / 0x838b0 | SimJP\*.cpp | session 2026-12-16 | DIFF branch: original emits `jne body; jmp end` where we emit `je end` (x87 arg loaded before the test) | several if forms tried on the Tac camera ones | find the source shape that gives jne+jmp
- [ ] AActiveUnit script functions taking a float (SetSpeedModifier, SetSpeedModifierWalk, IsAwayFromFlock, IsUnitInsideTerritory, SetLookSpeed, SetVisibility) | 0xab9a0.. | SimJP\AActiveUnit.cpp | session 2026-12-16 | stack frame 0x10 in the original vs 0x8 ours | a float local did not change it (2/2) | the AParam temporaries or GetFloat's return path
- [ ] Review group A (14: TGUIScreen ctor, both TArray SetCapacity copies, TLightingNode / TTerrainObject Render, CreateIcons, ABuildingSteer Serialise / Deserialise, IncreaseVertexCacheTStamp, TISOFile::LoadBuffer, TTextureFactory::Dump, TQuaternion::Lerp, TScheduler::CreateTask, TInputDevice::ProcessRepeats) | - | various | cloud session 2026-12-17/19, rounds 862-893 | filed compiler-limited (COMPILER_LIMITED.md "Compiler build wall, second set") | source forms leave the same or a worse difference | re-test with Intel 5.0.1 build 020125Z
- [ ] Review group B (TGUIPropertySpec copy / enum-name ctors, TArray<TPCString>::operator=) | 0x12cf0 / 0x12bb0 / 0x7b50 | TGuiInterface | cloud session, rounds 885-891 | shelved (COMPILER_LIMITED.md "Shelved after the TPString.h test"); the copy ctor and the array copy show as need-a-human | the TPString.h assignment change made all three worse and broke 25 matches | null-path placement of the inline string assignment
- [ ] Review group C (IsGrass, SetEdgesZero, SobelDualEdgeMask, mouse ProcessEvents, Invert(source), FileRead, FindResource, LoadSpriteMaterial, SafeGetHeightPositionSet) | - | SimJPTerrain, TInputDX, TKernel, TRender, TTerrain | cloud session, rounds 887-893 | filed compiler-limited (COMPILER_LIMITED.md "Compiler build wall, group C") | decoded loops, layouts, load orders and return shapes all tried | re-test with build 020125Z; SafeGetHeightPositionSet with both limits first was 147 (source 150), not adopted
- [ ] Functions that read unit attributes | SimJP | AUnitBuilding CreateBuildingAnimations / CreateBuildingExits / CreateInteriorNetworks / CreateComponents, ABuildingAnimation::Create, ALiftAnimation / ADoorAnimation / ASeparateAnimation::Create, ABuildingExit::Create, AVisitorAllTypes Load*, ATurretComponent / AFoodDispComp / AVisFoodData / AVisData / ACommonBuildingData / AConstants::Initialise, AGUIRenderModel::Load | not written | the inline overloads exist since round 916 | copy the shape of AHatcheryComponent::Initialise
- [ ] Classes whose members are still a pad, so their constructors cannot be written | SimJP | AFeatureInfo, AUnitProxy, AGUIPicture, AGeomTemplate, AGeomTemplateInstance, ASteerInteractionManager, AAnimationRepos, AMiniGameController, ADialogFieldManager, AFossilHuntGround, ANeuralNetInterface, ATerritoryDecalUpdate, AUnitDinosaur, AVisibleUnit | 48-336 bytes each | the constructor lists every member: arrays store 0xa,0,0,0, lists store their own address twice | fill the pad from the constructor, then write constructor, destructor and getters
- [x] ACameraMove Serialise / Deserialise of the child transitions | SimJP 0x10ef70, 0x10f090, 0x10f510, 0x10f690, 0x10fb20, 0x10fc70, 0x110d30, 0x110f80, 0x111120 | not written | they call template members of ASaveData without an exported name (0x5127b0, 0x512720, 0x512840), which symcheck cannot name | needs a decision of the user on naming template callees (matched since: Deserialise, Deserialise) -> MATCH (by round 965)
- [ ] GetGUIInterface() callers (84) | SimJP, PGUICore | TManagedPtr temporary | twelve shapes in rounds 914 / 915 | the original reloads the pointer and keeps `mov [esp],0` | other form of TManagedPtr::Release
- [ ] AVisRideComponent list functions (AddVisitor, RescueUnit, FindUserInList, RemoveRescuedUnits, IsUnitRescued, AddStrandedVisitor, DetachVisitorsFromRide ...) | SimJP 0xf6220-0xfbdd0 | SimJP\AVisRideComponentVisitors.cpp, AVisBalloonComponentRide.cpp | 2/2 used, rounds 916 / 917 | iterator stores in a different order | the TArray iterator as a by-value End() next to a cached array pointer
- [ ] AVisRideComponent::ConfirmUnitPurchase | SimJP 0xfbdd0 | SimJP\AVisRideComponentDialogs.cpp | 2/2 used, filed | not a compiler limit: our AMessagePopupState is 0x58 bytes, the original allocates 0x78 | recover the missing members (m_oResponseEmitter is at 0x4C), then retry once
- [ ] Constructors that miss a member type | SimJP | AStaffController (listener at 0x30 is a pad), AActualStaffController, ARootState (AGUIGameHUD at 0x10), ALoadSaveStateWin, AInteriorNetworkData (base is AUnitStaticData), AGUITextureFactory | written in round 918, 1/2 used | our header lacks the member or the base | complete the header, rebuild
