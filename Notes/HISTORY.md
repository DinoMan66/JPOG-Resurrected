# History - JPOG

The "Current state" section of CLAUDE.md as it was on 2026-11-12, kept whole when CLAUDE.md was shortened.
The newest session is in CLAUDE.md, one short entry; the round-by-round record is kept here, newest first.

## Session 2026-12-30/31, fifth (rounds 1022-1029, Opus): the 39 functions without a sign of -Op
- **1033** (1 file): 0 new, 0 lost. AGameMenuState::DoMenuCommand: the empty branch for "Freeform" became `else if (command != freeformCommand) { ... }`; same bytes.
- **1030, 1031, 1032**: no source change (1031 tested whether the compiler works out arithmetic between constants: it does).
- **1029** (full build): 17,353 -> 17,355, 0 lost. New: AHatcheryComponent::UnitExitedPath, AWallManager::DestroyPost. Second attempt: AWallLayingState::ProcessCommand (one jump differs).
  TVector.h: TVECTOR_USER_COPY works again as its comment says. All Var files emptied.
- **1026, 1027, 1028** (test shapes only, about 3 minutes each).
- **1025** (full build): 17,342 -> 17,353, 0 lost: ScanForSickOrEnragedDino, CanCrashBalloon, UnitEnteredPath, SetSelectionColour, SetTargetColour, UpdateSelectedUnit,
  ASafariLayingState::AddDecal, AddPost, RemoveWallDirFromPost, IsPositionObstructed, IsAreaObstructed.
- **1023, 1024** (test shapes): 1 new, the TGenericEmitter constructor (protected in the original).
- **1022** (full build): 17,322 -> 17,341, 19 new, 0 lost, all at the first attempt: GetSelectionColour, IsInGrazeArea, EatFromTree, IsLineToUnitObstructed,
  GetLineToUnitVisiblityRating, AddToTerrainScore, SetSurroungTreeMag, CheckForTrees, AArtifactPlacementState::IsPositionValid, APathLayingState::AddDecal, SetType,
  UpgradeAsNonAddon, UpgradeAsAddon, AddWall, AddAddon, RecalcPost, PlaceGateOverSafariNetwork, SetBackGroundColour, UpdateThirst.

## Session 2026-12-30, fourth (rounds 1018-1021, Opus): the end of Stage 1
- **1021** (full build): 0 new, 0 lost. Back: LoadDinoList, DestroyModels, GetAnimatableMesh, GetExclusiveAnimatableMesh, FreeExclusiveAnimatableMesh, FormatTags x7
  (their files had been replaced by new files with the same names in rounds 1014, 1018 and 1020; the new code is now in AFossilHuntGroundLoad.cpp,
  AParticleSystemEffects.cpp and ALocaleFormatTags.cpp). Written again, all matched at once: SetOrientation x2 and SetScrollBarPosition (PGUICore),
  ~PGUITRViewportHandler, ~TGUITextureSection, TGUIWidget::NotifyFocusGained, AUnitBalloon::GetBalloonSteer, ACameraMove::Camera(const ACamera&),
  AMiniGameState::GetUnitCollisionRadius (the tracker called them matched, but no source file defined them).
- **1020** (345 files): 3 new (AMiniGameState SetCurrentTarget, UpdateTarget, FindTarget). First attempt: ALocale::FormatTags. Second attempts: the five functions of
  ASimJPHeightFieldLevel.cpp left, CreateMeshes, DestroyMeshes, ~AMiniGameState (filed).
- **1019** (full build): 0 new, 0 lost. Second attempts of eleven functions, first ones of eight. Tesselate filed.
- **1018**: 0 new, 0 lost; two files did not compile.
- Deferred, because they contain inlined original assembly: CreateRivers, AUnitBalloon::Imp_UpdateAesthetics, AUnitTornado::CheckForUnitsInRange, LoadVolumeTextures,
  TSkinShaderHAL::Render. TTerrainMaterialHAL::PreRender is deferred by the user.
- Tracker rows corrected from matched to todo: TMath Round, SetFPUControlWord, GetFPUControlWord, FloatToInt, RoundToInt (no source: they look like original
  assembly) and the TGenericEmitter constructor (public in our header, protected in the game).

## Rounds 1013-1017 (2026-12-30, third Opus session: Stage 1, only unwritten functions)
- **1013** (scored with 1012): 17,307 -> 17,308 (constructor of ADinopediaSpeciesListDialog); six files did not compile (old scope of `for (int i ...)`), repaired in 1014.
- **1014**: 17,308 -> 17,316, 9 new: AApplication::OnCreate, AMiniRgrAttackState::OnInsertion, constructor of AUnitVaccinationOrderPopup, UpdatePage of the
  diseases and the popularity dialog, ADinopediaSpeciesDialog::OnActivate, ADinoAnalyserComponent::IsDinosaurVisible, AParkInfo::Create, AMission::Create.
  One lost (conversion operator of AAttachedTransform), back in 1015.
- **1015** (full build): 17,316 -> 17,323, 7 new, none lost: AttachmentTransition GetFrameData and GetBoneTransform, AMiniSafariState::PushOutOfGeometry, constructor of
  AParkManager, ACreatureSteer::Imp_Create, AMissionFnPtrWrapper::operator=.
- **1016** (full build): 17,323 -> 17,322. New: copy constructor of TGUIFont, RemoveGlyph. Lost: GetGlyph, IsCharacterDefined, GetCharacterDimensions, because the
  glyph map became Toshi::THashMap (its buckets were read before their count). 14 large functions of the terrain DLLs and PGUIRenderer were built
  for the first time: open, one attempt left each.
- **1017** (full build): 17,322 -> 17,325: the three TGUIFont functions are back (GetBucket takes the key by value), none lost. 17 functions were built for the first time,
  none exact: RenderComplex, DrawTexturePie, ten of ASimJPHeightFieldGeneration, ActivateTerrainSection, TMatrix44::InvertArbitrary, InitHeavyRain,
  ABuildPlacementState::ProcessCommand, ADialogLabelField::UpdateImpl. One attempt left each.
- Session: 94 functions written, 15 exact at the first build (16%), 18 matches gained in all, none lost. The first-try rate falls because what is left is large.

## Rounds 1008-1012 (2026-12-30, second Opus session)
- **1008** (full build): 17,257 -> 17,267, 10 new, none lost (DeleteAllContainedVisitors, both AHeadOfficeDialogState constructors, ~AParticleSystem, InitializeVideoResource,
  StartCurrentMission ...). 17 new functions, 4 at the first try.
- **1009** (full build): 17,267 -> 17,297, 30 new, none lost. The `reader.Load(...) == false` form (Load of AResearchManager / AAwardManager, LoadDinoList, LoadAddonNames,
  SaveOptions, Create of the ambient sound and steer interaction managers), GetAnimatableObject() in eight AActiveUnit "Target" functions, the AGUISystem constructor.
  ABuildingCamState::OnActivate, AMiniSafariState::SetState_TakePhoto and AGameMenuState::DoMenuChange differ only by `fdiv` (-Op): moved to WAITING_FOR_OP.md in 1011.
- **1010** (incremental, 32 files, under two minutes): 17,297 -> 17,306, 9 new, none lost: FindUnitType, CanLatchTarget, Imp_UpdateControl (AUnitHelicopterCommon) and
  NumPossibleTargets (empty cases from the jump tables), ProcessCommand (ADinoMoveState), OnAction (AWindowsVideoOptionsDialog), CreateInitialDinosaurs, AParam::operator!=,
  CreateMiniGame.
- **1011** (incremental): 17,306 -> 17,307, AParam::operator==. GetRoadPoint's condition, cut down by mistake in 1010, is whole again.
- **1012** (sent, not scored): TPriList.h, constructor and destructor out of line for ARendererRenderObjects.cpp only.
- Prechecks covered the staged files, not all of the about 1,700 SimJP sources.

## Round 1007 (2026-12-30, Opus)
- 17,257 matched, 0 lost against round 1005 (48 new); the 58 matches lost in round 1006 are back.
- Array loops that need `Iterator it(array)`: FindFontID, ResolveMaterials, AddStateVars, IfDef x2, FindTemporary, TWStringPool::Dump, UpdatePassengers, DetachVisitorsFromRide,
  IsUnitRescued, RemoveRescuedUnits, FindUserInList, AttachVisitorsToRide, UpdateVisitorsOnRide, FindDoodad, FindDisplayDoodad.
- Copy constructors and assignments that the original exports although they are trivial (written out, or a class-level export): TMatrix44, TMatrix44ID, TPlane, TSkeletonBone,
  TSkeletonInstanceBone, TAnimVector, TAnimQuaternion, TKeyFrame, APerlinNoise, ASimJPSingleTendril, PGUITRViewportHandler, AWallUnitNode, AUnitCreationEvent, AVisitorStateThoughtData,
  AModelInstanceData, ASteerInteractionNode, AUnitSelectionHudElement, APrimWallManagerPlugin, ARopeParticles; `??_F` of AMission and AFrontEndSplashState.
- Others: AKinematicsObstructionArray::Initialise and DeleteAll, ARopeParticles constructor and Initialize.
- Close misses, second attempt in round 1008: AParticleSystem::LoadTexture, AToolbarHudElement::Init (one instruction in another place), AMiniGameState::Initialise, AWeatherHudElement copy.
- Bookkeeping: the header change of round 1006 and its removal in 1007 counted as two attempts for 47 functions whose code is now the same as in round 1005. Twenty-three of them changed
  from open to limited or needs-human that way. attempts.csv is left as verdict.py wrote it; those are NOT added to COMPILER_LIMITED.md. The user decides whether the count is put back.

## Round 1006 (2026-12-30, Opus): UNSENT_1005 built
- 21 new matches (AGameController::LoadTextures, GetBoundingSphere, PredictFuturePosition, MoveForwardsHorizontal, MoveRightHorizontal and 16 array loops).
- 58 lost: `Begin() { return Iterator(*this); }` is wrong for the loops of the static property sets. Both forms exist in the original: `Iterator it(array)` and `it = array.Begin()`.
  Round 1007 takes the header change back and writes `Iterator it(array)` in the 18 functions (and in 4 near misses that came closer).

## Session 2026-12-30 (rounds 1001-1004)
84 matched, 2 lost (scoreall: 17,208 in the tracker after round 1004, 17,126 before the session). New functions: 7 of 43 at the first try.
- **1005** (clears the 6 hard-rule violations of the 2026-12-29 21:51 run): 1 matched (UnitSelected is back), 0 lost. TMatrix44Invert.cpp has its 16
  long lines wrapped; the five deleted source files no longer have results.
- **1004** (every file compiled): 39 matched, 1 lost (AMission::UnitSelected: GetUnitType(name) in place of the pool lookup; taken back afterwards,
  not built). From the variants of 1003: SetInterpolation, CanHaveNormalVisitors, CanHaveScaredVisitors, InsertTypeLookup, SendBuildingEvent,
  AUnitHelicopter::InitialiseUnit, CommenceRide, GetMappedName, AddTerritoryFactor, AMiniRgrAttackState::OnActivate. From reading: ASaveData
  GetSubProperty x2 and CreateSubProperty x2, the AUnitFactory, AMission, ARandomAnimations, ALoadTimeProfiler and Font destructors, the
  AResearchManager constructor, ARoadAddonType::Initialise, BuildAdapterDatabase, ShowMissionFailure, OnDeleteButton, EmitLureGas.
  Test copies: `TArray::Begin() { return Iterator(*this); }` is exact for three functions (Notes\UNSENT_1005.txt). No form found for the wrap tests
  (TickLODCounter, UpdateTimeStamp), the node list destructors and RotateX (96 orders).
- **1003** (three variant files did not compile, no real source): 14 matched, 1 lost (SwapType2Tree). TMath and TQuaternion copies by assignment,
  Invert4, CreateDisplay, TSkinMeshHAL::Render, AAnimationState::AddAnimation, GetUIFlags. 26 new functions, 4 at the first try.
- **1002**: 18 matched, 0 lost: the seven Pack functions, FindFileSystem, TD3DAssert, the TTerrainMeshHAL copy constructor. 16 new, 2 at the first try.
- **1001**: 13 matched, 0 lost: the four TGUIStyle list functions, ReserveTextureID, GetTextureID, the TVector constructors, TGUIFont::InitialiseStatic.
- The cloud rounds before (996-1000): 17,063 to 17,140 matched; the 17 matches lost in 997 (AVisFoodData.cpp did not compile) came back in 998.
  Round 1000 left one file uncompiled (TGUIFontStatics.cpp, `node` declared twice in TKeyHashMap.h); repaired in 1001, with the wrong target in
  ASaveData::WriteHeaderBlock that the anti-cheat had reported.

## Session 2026-12-26/28 (rounds 996-, cloud)
- **998** (17,111 matched by scoreall, 17,091 before; every file compiled): the 17 AVisFoodData.cpp matches came back, 3 new
  (AVisData::Initialise and InitialiseNames after the TLString dtor macro, AFoodDispComp::Initialise after SetFlag became an in-class
  dllexport inline), 0 lost. New functions 0 of 7: GetShadow, IsSafeToLevelCircleRegionUI / SquareRegionUI (SimJPTerrain), AVisFoodData::Initialise
  (branch), TSkeletonInstance::AddAnimationFull and TQuaternion::GetEulerXYZ (stack slots), TTerrainShaderHAL::SetTerrainScatteringConstants (regalloc).
  Decoration fixes now build under the right name but differ: TSysShaderHAL::SetVertexShaderScatteringConstants and TLocale::Remove (regalloc),
  the TGUIStyle copy ctor (stack); the TTerrainDecal polygon ctor is filed limited. Second attempts: InitTornado, ABuildingExit::Create still
  differ (branch); AActiveUnit::SetHurt still differs (stack) with IsHurt inline; filed limited after two tries: ACheatActivator::IsMatchCheatCode,
  ATreeManager::GetNextType1PointInRegion, AVisitorAllTypes::LoadAttachmentDataSection. All files: 1,062 open, 678 limited, 38 need a human, 1,576 not written.
- **997** (17,091 matched by scoreall, 17,096 before): 12 matched, 17 lost. First try 8 of 49 new (ALocale::MagicFormat,
  AFossilHuntManager::LoadData, ADinoInfo::operator=, the AActionValues ctor in SimJP and Units, AMusicManager::OpenStream,
  AUnitBalloon::IsOrderAllowed_JumpToBalloonRideDepot, AUnitInvisBeacon::OnCreate); access fixes 3 of 3 (TryToFindRoad, GetStaticWidgetInfo,
  AWindowsVideoOptionsDialog::OnSlider); second attempts 1 of 3 (ACheatActivator::ActivateCheat). Filed limited: AAttachmentObject::AttachObject,
  AGUIMenu::ResolveUnits / RefreshHints, TTerrainDecal polygon ctor. Lost: the 17 functions of AVisFoodData.cpp, which failed to compile
  ("i" declared twice in one scope); AVisFoodData::Initialise was not built. The 0x1C animation stride did not make OnRenderChange match
  (now "condition inverted"). Most other new misses are register or stack-frame differences.
- **996** (17,096 matched by scoreall, 17,063 before; build 17 min 22 s): 33 matched, 0 lost, every file compiled. First try 20 of 37 new
  (ARootTask ctor, ASky ctor, AFossilHuntGroundMap ctor, AMiniRgrAttackState::UpdateMusterTarget, ACRIMoviePlayer::InitializeAudioResource,
  AMissionController Deserialise / SetObjectiveCount, AActiveUnit::Serialise, ARootState::OnDeactivate, AShellParticles dtor, AAnimParticleLibrary
  ctor/dtor, AMoviePlayer ctor, TGUIWidgetInfo::SetWidgetLabel, TTerrainMeshHAL::Render, TGrassMeshHAL::Deallocate, the Grass/Skin/Sys
  GetRenderer, TWaterShaderHAL::CreateMaterial, TSpriteShaderOrderTable::GetShader). Second attempts 13 of 24 (the PGUIRENDERER_API dllimport
  fixes: AMinimap dtor, ATacMapState::OnRemoval, AGraphHudElement dtor / CreateTexture; ARootTask::UnloadMaterialLibrary, HGetPrivateProfileString,
  AUnitRoadBuilding InitialiseUnitSpecific and dtor (was limited), ADemolishState ctor, AFossilHuntGround::LoadDinoList, AVisitorAllTypes::LoadTypeSection,
  ASimJPTerrain::IsLineObstructed). Filed limited: SetInitialJeepOrientation, AssignOptionalDinosaur, GetWindMagAtPos, ExpandDinoMask,
  MultipleBuffersGetData. Two read as not written (declaration decoration wrong): TryToFindRoad (private), GetStaticWidgetInfo (public static).

## Session 2026-12-26 (rounds 991-995, Opus with the PC)
- **995** (17,049 matched): 1 of 21 at the first try (AGUIRenderObject::Clear). The list header is back in round 992's form: 87 of the 92 regained; the other 5 (~ANeuralNet, AUnitManager::DestroyAllUnits, ASafariLayingState::DestroyDecals, TGUIInterface DeleteAllTopLevelInstances / DeleteAllScreenInstances) had matched for the first time in round 993 and need another form. Several destructors were filed as limited by the attempts that these two header changes used up, not by a finding about the compiler.
- **994** (16,961 matched): 13 matched, of these 8 regained from round 993; first try 2 of 34 (ASimJPHeightField::InvalidateSections, TTerrainShaderHAL::RenderInscattering), second attempts 3 (PGUIDiscMenuDialog::OnAxisMove, AUnitHatchery::CreatePowerBoxUnit, AUnitHatcheryDialog::TranslateNumber). 92 lost, nearly all destructors, because TNodeList::DeleteAll() read the head through m_oRoot.Next().
- **993** (17,040 matched): 24 new, 8 lost. New at the first attempt (8 of 35): PGUISliderBar::LayoutComponents, TKernelInterface ctor, TRenderContextD3D
  perspective / orthographic frustum, TTerrainDecalMesh::SetMaterials, AUnitBalloon::ExecuteOrder_TakePhotos, AUnitBuilding::AttachPaths,
  AParkManager::CreateDebugIsland. Second attempts (16): TGUIInterface DeleteAllTopLevelInstances / DeleteAllScreenInstances, TGUIWidget copy ctor,
  TGUIComponent / TGUIElement Deserialise, both lexers' Token::tostring, TSpriteMeshHAL::Render, TSkinShaderHAL::Validate, TSkinMaterialHAL::PreRender,
  TTerrainShaderHAL Invalidate / CreateLowEndTextures_TerrainSky, AUnitManager::DestroyAllUnits, ~ANeuralNet, ASafariLayingState::DestroyDecals,
  AUnitBalloon::InitialiseStatic (the one that round 992 lost). Lost: eight functions with IsEmpty() followed by a loop (APhotoAlbum
  HasTakenPhotoOfDinosaur*, ASafariNetwork ResetNetwork / GetSafariPoint, AAnimationRepos::UnloadAnimationSet, AMiniGameController::FindNodeByID,
  PGUIMenuTree::PropagateState), because TNodeList::Begin() had been changed; regained in round 994.
- **992** (17,024 matched): 21 new (10 of 33 first try, 11 second attempts), 1 lost (AUnitBalloon::InitialiseStatic: its callee got inlined, back in 993).
- **991** (17,004 matched): 14 new (14 of 49 first try), none lost; second part of UNSENT_991 and the first of the functions without a sign of -Op.

## Round 990 (cloud session, 2026-12-26)
- **990** (scored 2026-12-26 from the user's ALL990: 17,002 matched in all files, 33 new, 2 lost; 967 open, 620 limited, 32 need a
  human, 1,844 not written): 60 new functions and 11 written ones put under the right decorated name. Of the 60: 26 matched, 31
  mismatches at attempt 1/2, RotateVector(TVector4) filed limited, AConstants::Initialise not compiled. Lost: AConstants ctor / dtor,
  because AConstants.cpp declared "int i" in three for loops (ICC 5 keeps the loop variable in the enclosing scope); the fix is the
  first part of Notes\UNSENT_991.txt. Also filed limited by scoreall: TQuaternion::SetFromEulerYX, AUnitBalloon::InsertOrders.
  Before scoring, the entry read:
- **990** (sent, not scored; based on 989 as built): 60 new functions and 11 written ones put under the right decorated name.
  First part: ADinopedia{Eras,Companions,Visitor,SecurityMeasures,Diet,Environment,Experience,DNA}Dialog::UpdatePage, AResearchManager
  OnCreate / FindItemByUID, ALocale::FormatMoney, TTask::GetKernel, TGUIDeserialisable Serialise / Deserialise, ~ADinoMoveState,
  AGUIRenderObject copy ctor, ARandomAnimations::GetClass. Second part (SafeDisc list and TGuiInterface): HGetPrivateProfileString,
  HUnloadFile, GetTraitString, SaveOptions, PutOption(array), CalcDriveGroup (self preservation), ADialogVisibleDinosField::Update,
  ??_F of AFrontEndSplashState and AMission, IsSpeciesInSet, FocusRequirementsMet, AConstants::Initialise, LoadAmbientAndDiffuse,
  OnRowChange, AAwardTrophyEffect::Create, LoadDinoList, ChooseVoice, ADoorAnimation / ALiftAnimation Create, SetParameterCount.
  Access fixes: AResearchDialog::OnItemSelect, AWindowsVideoOptionsDialog::OnSelection, AUnitOrdersPopup::OnActionEvent,
  AMessagePopup::Initialise, AParkManager Serialise / DebugPlaceVisitors, TKernelMemory::MemRecurseR, TTerrainShaderD3D low-end caps /
  fog / sky colours; GetSectionDataRaw takes signed char*.
  Third part (DLLs): TGUIFont::CleanupTextures, TVector3 / TVector4 RotateZ, TQuaternion operator*= / RotateVector(TVector4),
  TBitArray FindFirstSetBit / FindFirstClearBit, TLocale::Dump, TTerrainInterface::SetLODDetail (+ LOD statics),
  TTerrainMaterialHAL::GetRenderer, TTextureFactoryHAL CreateTextureFromMemory / CreateEx, AUnitTornado ctor / dtor / HurtUnit /
  OnCreate / MoveUnitsInLayerUp, AUnitBalloon ctor, ~AUnitHatcheryDialog, AUnitHatcheryPowerBox::HurtUnit.
  Read and left: TClass::RecurseTree (calls a null visit function when none is given: needs a construct that is not plain code),
  TProfiler::operator> (compares a parent pointer with 1), ASimJPTerrain::IsInRegionFast, AUnitInvisBeacon OnCreate (GetSteerClass is
  slot 103, not in the slim headers), AUnitBalloon::IsOrderAllowed_JumpToBalloonRideDepot (GetDepot, slot 139), the tornado's
  PickUpUnit / InitUnitForFling / CheckForUnitsInRange / Imp_UpdateControl (FPU), the hatchery dialog ctor (render model setup).

## Round 989 (cloud session, 2026-12-26)
- **989** (scored 2026-12-26 from the user's ALL989: 3 new, 1 lost; 16,971 matched in all files; a full rebuild, about 12 minutes):
  matched: AVisibleUnit::OnCreate (the anti-cheat's wrong target, fixed), TGUIInterface dtor and OnReaderError (UNSENT_989).
  Lost: AWindowsScreenResDialog ctor (fakematch local removed; now "the original keeps a call here, ours inlined it").
  AOptionLogic::EnumerateModes stays a mismatch. TGUIStyle / TGUIWidget / TGUIElement Serialise and TGUIElement::InitialiseStatic: branch
  inversions, attempt 1/2. The 16 new SimJP functions all missed: every one has -Op signs (jcc + jmp, fchs + fadd) that next.py does not
  drop; they are taken out again in round 990 and kept in Notes\WAITING_FOR_OP.md (attempt 1/2, not filed limited).
  First try: 2 of 22 new functions.
- As sent: UNSENT_989 (TGUIElement Serialise and its names, TGUIWidget / TGUIInterface / TGUIStyle pieces);
  the anti-cheat's wrong target in AVisibleUnit::OnCreate (unsigned int flags); the two fakematch locals removed
  (AOptionLogic::EnumerateModes, AWindowsScreenResDialog ctor: both now expected mismatches, in FOR_OPUS.md); 19 new functions.
  precheck: 0 warnings on the changed files; layoutcheck clean.

## Rounds 983-988 (Opus session, 2026-12-25, third part)
- **983** (19 new, 1 lost and back in 984): UNSENT_983 and second attempts; 8 of 21 new functions at the first try.
- **984** (20 new, none lost): 15 of 30 at the first try. **985** (26 new, none lost): 24 of 51.
- **986** (13 new, 1 lost and back in 987): 13 of 40 at the first try. A `private:` put into ASoundManager.h kept AFrontEndNewGameStateControls.cpp from
  compiling: after a header change run precheck over every .cpp of the DLL, not only over the changed files (about 3 minutes with two processes).
- **987** (24 new, none lost): 7 of 23 at the first try, 17 second attempts, 10 filed limited; both repairs of round 986 hold.
- **988** (scored 2026-12-26 in a cloud session from the user's ALL.txt: 8 new, 19 mismatches, 5 filed limited, none lost; 16,969 matched): 24 new functions (SimJP dialogs, managers and commands; TGUIWidget, TGUIInterface and TGUIFont in
  TGuiInterface) and second attempts of 9. It touches TArray.h and TMath.h, so it is a full build.
- Not built: Notes\UNSENT_989.txt, a diff against the source of round 988.
- precheck over 983-987: 13 warnings, 5 of them real mistakes.

## Rounds 977-982 (Opus session, 2026-12-25, second part)
- **977** (25 new): UNSENT_977 with the ~AUnitBuilding fix; the three matches lost since round 974 are back. 18 of 47 new functions at the first try.
- **978** (30 new, none lost): 22 of 37 at the first try, 10 filed limited.
- **979** (51 new, 5 lost and back in 980, 21 filed limited): mostly second attempts; 3 of 4 new functions at the first try.
- **980** (42 new, 1 lost and back in 981, 2 filed limited): TArray::Add through operator[] brought 12 functions back from the compiler-limited list.
  9 of 43 new functions at the first try: 13 of them had the 10-byte float spill, a sign of -Op not known until then (WAITING_FOR_OP.md).
- **981** (27 new, 1 lost, 2 filed limited): save-game functions, dialog and state constructors; 19 of 46 at the first try. Lost: ADinoMoveState::OnActivate
  (its member at 0x60 became a pointer), not back yet.
- **982** (32 new, none lost, 1 filed limited; 16,847 matched in all files): TRenderD3DInterface (device, windows, order table, Validate of blocks and pools),
  TTerrainDecal, TGUIElement, dialogs, model repository; 23 of 50 at the first try, 9 second attempts.
- precheck over the six rounds: 37 new functions flagged, 14 of them real mistakes (a wrong slot, access level, overload or call); the rest were gaps of the tool.
- Emptied files for the user to delete: Src\SimJP\VarFloat.cpp, Src\PGUICore\VarArrayAdd.cpp, Src\SimJP\AnimNotifyNode.cpp, Src\SimJP\AnimNotifyNodeAssignment.cpp.

## Rounds 966-973 (Opus session, 2026-12-25)
- **966** (16,289 matched in all files; 147 new of 194 written, none lost): first round filled with next.py --round 200: PGUICore, TGuiInterface,
  TKernelInterface, TSpriteShaderD3D, TRenderInterface, TTerrainInterface, TSkeleton, SimJP.
- **967** (12 new of 26, 21 second attempts matched, 4 filed) and **968** (2 new of 14): second attempts, GUI menus, TLString helpers.
- **969** (29 new of 72): the PGUI layouts, list box, table box, buttons. TArray::SetCapacity solved: the zero path calls Clear() (VarSetCap.cpp), now in TArray.h for every file.
- **970** (16,408; 43 new of 97, 8 second attempts matched, 1 lost and back in 971): TGUIWidget, the InitialiseStatic families, fonts. TGUIWidgetTree.cpp did not compile.
- **971** (16,485; 58 new of 84, 19 second attempts matched, none lost): TTerrainShaderD3D shader classes derive from TTerrainShader / TGrassShader with their whole
  slot list, PGUIRenderer display context, SimJP constructors. VarInit.cpp: how TArray::Add has to be written.
- **972** (16,521; 19 new of 27, 17 earlier misses matched, 6 filed, none lost): TSkinShader with its whole slot list, order table, file lexers, profiler, second attempts.
- **973** (16,543; 3 new of 4, 18 earlier misses and 1 limited function matched, 1 filed, none lost; full build): TArray::Add and TSortedArray::Add in the original form (6 InitialiseStatic, AddAccessor, AddFake, AddReal), terrain interface matrices, terrain and water shader HAL, file lexers.

## Rounds 959-965 (Opus session, 2026-12-24, fourth)
- **959** (10,476 in SimJP.exe; 35 new, none lost): the TManagedPtr fix (the count is lowered through the TRefCountBase part), work prepared last session.
- **960** (10,516; 40 new, none lost) and **961** (10,563; 48 new): dialogs, options, save data, unit lookups, park systems.
  Lost in 961 and back in 962: AAccessorCollection::operator= (an explicit AAccessorTableRef::operator= is wrong, removed).
- **962** (10,595; 32 new, none lost): option logic, tactical map, camera transitions, second attempts.
- **963** (10,628; 34 new, 1 lost): transition save helpers, fossil hunt, photo album, mini game targets, weighted choice, road and wall helpers. AUnitBuilding.cpp did not compile
  at first (AUnitBuilding.h only forward declared the node type of a list), repaired as 963b before scoring. Lost: AActualStaffControllerList::CreateNewStaff, still open after 965
  (it calls GetController out of line, StaffHireAux has the same function inlined; moving it into the class in 964 did not help).
- **964** (10,657; 29 new, none lost): interior networks and paths, award requirements, HUD elements, fossil market dialog, shoot states, steering
  helpers, second attempts for 963. AUnitFactoryUnitType keeps its static data in a TArray; AWeightedChoice became ARandVector (its real name).
- **965** (10,663; 6 new, none lost): quick repairs of the 964 diffs (award requirements, root task creation, garage entry helper, visitor temptations).

## Rounds 952-958 (Opus session, 2026-12-24, third)
- **952** (30 matches lost, back in 954): changing the member order of TArray::Iterator's constructor was wrong; it stays `: m_index(index), m_array(array)`.
- **953 / 954** (10,205, then 10,269 in SimJP.exe): first register variants, second attempts, the TArray repair in the DLLs (PGUICore 22, TGuiInterface 5,
  TKernelInterface 12, Units 2).
- **955** (10,339; 75 new, 5 lost and back in 956): command maps of AGUICommands, options, behaviours. The loss: removing ATrigger's pads
  showed that TEmitter was byte-aligned (layoutcheck.py had said "really 0x22").
- **956** (10,393; 54 new, none lost): AGUICommands lookups and maps, AActiveUnit behaviours, vibration manager, parameter types, TPointerMap,
  helicopter passengers, TTask with its real bases (TObject, TRefCountBase, TNode).
- **957** (10,415; 22 new, none lost in SimJP.exe; TRenderInterface.cpp did not compile because a member had been renamed only in the header, repaired in 958): save and load functions (AParkInfo, AUnitDinosaur, AUnitVehicle, AVisBalloonComponent, AUnitRoadBuilding, ACameraMove transitions,
  AScriptMoveManager), ~AParkManager, drive groups, renderer and root task options, music manager.
- **958** (10,441; 26 new, none lost): declarations whose access level differed from the export table (14 functions that were written long ago but could not count),
  camera assignment operators, second attempts, and Src\SimJP\VarManagedPtr.cpp (20 forms of a counting pointer, see the first line of FOR_OPUS.md).
- `delete\move_unneeded_files_here.bat`: moves files nobody needs any more into the folder `delete` (list in its README.txt).

## Rounds 944-951 (Opus session, 2026-12-24)
- Setup changes noted at the start: the slim ALL.txt (about 34 MB, its size no longer limits a round), `Results\FAILED.txt` and DONE.txt name the
  files that did not compile, new functions go into the class's existing .cpp, empty source files are listed for deletion before the anti-cheat run.
- **944 / 945** (9,851, then 9,897 in SimJP.exe): second attempts for 939-943, destructors by the rules in MATCHING_NOTES. Four files of 945 did not compile.
- **946** (+74, 1 lost, back in 947): the repairs, about 60 small functions, list nodes with a written-out empty destructor.
- **947** (+27, none lost): second attempts, ACreatureSteer / AActiveUnit script functions.
- **948** (+46, none lost): about 55 small functions of states, dialogs and HUD elements (Init, OnDeactivate, context buttons).
- **949** (+43; ClearMessage and CreateObject of AMiniGameMsgHudElement were missing because an old copy of its .cpp was sent, back in 950):
  dinopedia pages, fossil hunt, drive groups, player info, security manager. The second, invented definition of
  AHeadOfficePerformanceData in AParkInfo.h is gone.
- **950** (+28, none lost): photo objectives, tree manager, format tags, animation and model repositories, action steering. Full rebuild.
  The matched ADinoList::GetNumExistingPopulationDinoTypes had not been emitted by any file since about round 940 (an `inline` definition
  without export; the tracker still said matched). It is declared exported from round 951 on.
- **951** (+8, none lost): second attempts for 939-949, creature commands, safari ride set-up, sku dialogs, AGUISystem::UpdateHintMessage.

## Tools session after round 943 (2026-12-23 / 24)
- Fakematch AParkManager::ResetFossilHunt (`ARootTask* rootTask` never used) solved: the original wrote
  `g_oTheApp.GetRootTask()->GetGameController()->SetInitialisePark(true)`. Evidence: the exported static
  `?SetInitialisePark@AGameController@@SGX_N@Z` (0x46aaa0) and the flag's own name `?sm_bInitializePark@AGameController@@0_NA`, private.
  Our source had that flag twice (sm_bInitializePark and an invented ms_bInitialisePark). Now one private member with two inline
  accessors; the four other users go through them. Var builds: all five files keep every match, the flag's address is verified in all.
- Build time measured: of 656 s for a full build, about 510 s compile 1,390 files and 115 s write and copy ALL.txt (406 MB); a round
  with one changed file spent 126 s on ALL.txt. Proposal slim_bundle: same verdicts from about a tenth of the size.

## Rounds 936-943 (Opus sessions, 2026-12-23 / 24)
- **936** (+75, none lost): second attempts for 932-935, awards, road network, wall and safari helpers. **937** (+87, none lost).
- **938** (+54, none lost): the first round with callee-set comparison (see MATCHING_NOTES, "Session 2026-12-24").
- **939** (built, scored with 940): mission dialogs, cheats, front end, dialogs of dinosaurs / buildings / fossils, about 20 getters made
  inline, class-level exports for types whose `delete` is written out. Its ALL.txt was 431 MB and could not be fetched.
- **940** (+197 for both rounds, 2 lost, back in 941): AUnitManager (creating, saving, territories), ALocator, ANeuralNetInterface,
  ARoadSegment, AUnitIcons, AGUIRenderObject / AGUIRenderModel, ADinoInfo, about 45 small corrections. ALL.txt back to 403 MB by
  removing 8 includes from headers and unneeded ones from 32 files (no code change).
- **941** (+64, 3 lost): AUnitFactory, AFossilHuntManager, ALoadSaveState, ACameraManager, AAttachmentObject, AVisibleUnit,
  about 50 small functions of 40 classes, second attempts for 940. Three files did not compile (AGUISystem.cpp for the second round
  running, so its functions stayed matched only on paper), and AVisitorTypeInfo::GetFlagConstant out of line cost three names.
- **942** (+24, none lost): those repairs, ARootState (removing states), AParkInfo (breakouts and deaths), dialogs, timers.
- **943** (+7, none lost): thirteen corrections and small functions of 941 (slot order of APhotoAnalyserComponent, SetEnabled against SetVisible, the unused
  local of AUnitBuilding::DestroyBuildingTrees removed).
- Filed compiler-limited in these rounds: 5 in 937, 3 in 938, 37 in 940, 14 in 941, 1 each in 942 and 943 (second misses, nearly all register choice).
- The anti-cheat run after 935 (2026-12-23, evening): clean, 14,769 verified (72.3%), one match-pending function.

## Rounds 928-935 (Opus session, 2026-12-23, evening)
- **928 / 929** (+220 together, 3 lost, back in 930): 928 could not be scored, its ALL.txt was 433 MB and staging stops at 400 MB
  (ARegisteredClasses.h with its inline exports was included everywhere; split). AApplication derived from TApplication, AFlock,
  ATrigger, ARoadPoint and other list-node classes with their real base order, ATacMap, ASafariPoint, AInterior classes. Lost: the
  destructors of ADriveGroup / ADriveSystem (TNewDelete.h missing) and the AGUITextureFactory constructor (export macro).
- **930** (+95, none lost): second attempts for 929, AEnclosureAnalyser, APathfindingNetwork, message popups.
- **931** (+51, none lost): the maps of AInputMap and TGUIInputContext (TMap.h, TSortedArray.h), ADNAItem / ADNAManager lists,
  AAmbientSoundManager, AOptions / AActionPoint / ASimJPTerrainPreview are not TObjects, AUnit.h without AUnitFactoryUnitType.h
  (ALL.txt 400 -> 354 MB).
- **932** (+53, none lost): AVisitorInterface (needs, states, thoughts), AGUIGameHUD whole, AMiniGameState cameras and input, awards,
  ASafariLayingState layout, constructors of AResearchItem and ARoadPoint.
- **933** (+43, none lost): AHelicopterSteer (flight states, commands, targets), AFoodDispComp, AScopeCamera, ASoundManager (sample maps,
  listener), AParkManager (start, pause, reset), AUnitTerritory, and the second attempts for 931 / 932.
- **934** (+33, 1 lost): AFrontEndNewGameState, ADefaultState, ACreditsState, AAvoidBeaconComponent, AParkManager (start, pause; the file did
  not compile in 933), second attempts for AFossilMarketDialog and ARoadNetwork. Lost: AAvoidBeaconComponent::Serialise (missing
  include), back in **935** (that one file).
- layoutcheck.py: 0 wrong offsets in all headers after every round.

## Rounds 920-927 (Opus session, 2026-12-23)
- **920** (+59, none lost): AParticleSystem, ATreeManager, ARoadPoint, ARoadIntersection, AVisibleUnit components.
- **921** (+85, none lost): AAnimatableObject (animation lists, playing), ATurretComponent, AUnitManager, ARoadNetwork, and the second
  attempts for round 920.
- **922** (+42, 1 lost): AGUISystem, AGUIMenu, AUnitVehicle, AVisitorInterface (states, rescue, souvenirs). Lost:
  AAnimatableObject::IsStationaryLockActive (the inline test of AModelInstanceData was changed for two other functions); back since 924.
- **923** (+33, none lost): AWeatherManager (the light values are five lists plus a default node), ASoundManager (its FMOD 3 calls,
  FMODSound.h), AWallManager, AWallUnitNode (a TQList node, not a TObject).
- **924** (+28, none lost): AUnitBuilding (exits, networks, units inside, helipads, trees), AMiniGameState (targets, radar, states).
- **925** (+45, none lost by the scorer): AMiniRgrAttackState, APhotoAlbum (APhoto is a list node), AScriptMoveState, AUnitVaccinationOrderPopup, ALODRoadSteer.
- **926 / 927** (repair, one file): AGUISystem.cpp had not compiled in rounds 922-925 (AHudElement and AGameDialog were only declared). 31
  functions were missing from those builds: the "none lost" of 922-925 above does not include them. scoreall's totals left them out, but
  the tracker kept its old "matched" and the list of changes said nothing. All 31 are verified again in round 927 (8,809).
- layoutcheck.py: 0 wrong offsets in all headers after every round.

## Rounds 907-919 (Opus sessions, 2026-12-22/23)
- **907-912** (+535): the family lists of TWINS.md, dialogs, popups and their CreateObject functions. Anti-cheat clean afterwards: 13,520.
- **913** (+67): AToshiAnimationSystem, AModelRepos, ALocator / ALocatorSet, AAnimationRef, AAttachedTransform, AAnimatableObjectCreateData.
- **914** (+83 net), **915** (+99, none lost): dialog functions, getters moved into their classes, AMission, AMusicManager, ASoundManager.
- **916** (+76 net, 79 new, 3 lost): 65 placeholders renamed, ACamera movement, AOptions reading / writing, ASaveData, AVisRideComponent,
  AVisBalloonComponent, the `Initialise` functions that read unit attributes. Lost: StopSteeringEffect and SelectPrevUnit (a rename had
  emptied their bodies) and SoundState_StartEngine (callee in the same file); all three are back since 917.
- **917** (+7 net, 54 new, 47 lost): AHatcheryComponent, about 25 save / load functions, 144 members named from save strings, ATrigger /
  AAreaTrigger. The 47 lost ones are camera functions: ACamera was 8 bytes too big in our header.
- **918**: (+115, none lost): the camera size corrected, 39 functions of the ACameraMove transitions with their real base classes,
  constructors, small functions. Units.dll and the other DLLs unchanged.
- **919** (+19, none lost): AAnimationRepos, ASteerInteractionManager, AMiniGameController and its parameter lists, AFossilHuntDigSite
  (derived from AFossilHuntRegion).
- COMPILER_LIMITED.md: 19 entries that round 917 had filed only because of our wrong ACamera size (or of functions that match again) were
  taken out before round 918; those functions match since then.

## Entries moved from CLAUDE.md on 2026-12-22 (full text)
- **2026-12-19 (cloud writing session, all 19 binaries, from round 894).** scoreall after round 906 (NOT anti-cheat verified): 13,002
  matched (+28, none lost), 131 open (2 of them CeilToInt / FloorToInt, deferred), 308 compiler-limited, 28 need a
  human, 6,989 not written (round 894: 12,565 matched, +49; round 895: 12,681, +116; round 896: 12,712, +31; round 897: 12,724, +16;
  round 898: 12,740, +22; round 899: 12,756, +16; round 900: 12,764, +8; round 901: 12,878, +114; round 902: 12,922, +44;
  round 903: 12,935, +13; round 904: 12,921, 28 new, 42 lost; round 905: 12,974).
  Goal (user, 2026-12-19): write the remaining functions, as many per round as possible, in every file that still has unwritten ones.
  Round 894 matched: PGUIItemData / PGUIRowData copy constructors and the item constructor from a value, the value factory's
  AllocateValueArray(counts) and AllocateRowData, PGUIItemData::UpdateWidget, PGUIMenuTreeItem::Clone / RecurseTree, PGUIMenuTree's
  input forwarders (it has TGUIInputManager as a second base at +4) and CancelMenu / DeselectMenu (TGUIScreen::PopInputManager is inline
  in TGUIScreen.h), the whole TGUIActionMap class except Create / AddActionMapping / GetActionLabel / dtor, RuntimeError's implicit copy,
  assignment and destructor (the nested class is exported), TGUIWidget::SetParameter(TWString), GetStateSlaveList / GetActionList
  (TDList has a second template argument, 0 in every export), TGUIWidgetAction Throw / SetLabel / GetLabel, TGUIFont::GetGlyph(name),
  Segment's destructor, TLocale GetVolatile / GetTemporary(TWString), PGUITRTextureFactory GetTexture(name) / SetTextureRoot, eleven SimJP
  functions (AUnitDinosaur, AVisitorInterface, AAnimatableObject). Open from 894: both Clones (the copy constructor is inlined in the
  original; ours calls it), the PGUIItemData(count, state) constructor, DeallocateValueArray(count, values), Texture dtor, GetTextureName
  (the original calls the inline GetName out of line), SetParameter(PPropertyValue) (the original stores the value in both branches),
  IsCarnivore (load order), GetFirstNotification (branch layout).
  Lessons: (1) many SimJP headers declare their virtual functions out of slot order (AUnitVehicle has 144 slots in our header, 148 in
  the binary; AMiniGameState): a function that makes a virtual call only matches when the slot index agrees, so compare our layout
  (clang -Xclang -fdump-vtable-layouts) with Notes\classes.csv before writing it. (2) PGUIRenderer.h has its own empty stub of
  TGUITextureFactory; PGUITRTextureFactory now declares its slots 3-13 in the binary's order. Next: score each round, then the next
  round, bigger: fix class vtables first, then the getters and forwarders of those classes in bulk.
  Round 895 matched (+116): 19 TTerrainShaderD3D HAL functions (the HAL classes are exported whole with TTERRAINSHADERD3D_EXPORTS; their
  CreateObject / CreateObjectInPlace and ctors), both PGUI Clones (copy ctors inline in PGUIItemData.h / PGUIRowData.h), 88 SimJP functions
  (AParam ctors and operator=, AAnimatableObject forwarders to the animation system, ACommonBuildingComponent, AUnitBuilding, AVisibleUnit,
  ARoadPoint / ARoadIntersection inline exported getters, AGeom, AInteriorPath, ASaveData, factories, Dinopedia page ctors in
  ADinopediaPageConstructors.cpp, AUpgradeAccessor, ASteerInteraction / AManualInteraction, AGUITempAudioContext), TGUIMemory's
  TGUINew / TGUIDelete / TGUISetUseMemoryPile (Src\include\TPile.h is now the public TPile header), TGUITextureSection::operator=,
  TGUIWidgetAction's debug operator new, TQuaternion(axis, angle), TThread(). Open from 895 (22, mostly one register or one inverted
  branch): AParam x3, AUnitProxy factories x2, AGeom::SetName, LinkBuildings, CheckRemoveCausesEmpty, GetKinematicsObstructionArray,
  ACommonBuildingComponent x4, IsUserAtQueueHead, AManualInteraction::IsFinished, ASteerInteraction ctor (store order), TVector2/3/4
  float ctors (shrink-wrap), four HAL material ctors (register), TTerrainMeshHAL ctor (source). IsCarnivore filed (shrink-wrap).
  Lessons: (3) SimJP calls many DLL functions through DAT_0073xxxx pointers that Ghidra cannot name: those are the original import
  table; the dword there is a hint/name RVA, so the imported name can be read from the exe (the cloud's scripts/imp.py does it).
  (4) A getter the original never calls out of line but reads directly goes inline into the header as __declspec(dllexport)
  (AParkManager::GetResearchManager, ARoadPoint::GetNumBuildings); the exported copy is still emitted.
  Round 896 matched (+31): AMission flag callbacks and SysInternal*ParamFn, ASaveData::GetValue (int, uint, TVector3, the three array
  forms), the ADialogLabelField ctors (ADialogLabelFieldConstructors.cpp; ADialogField() is inline in its header), TGUIInterface
  FindStyleInstance / FindTextureSection, TGUIWidget::GetStateSlaveMask, ADinopediaDialog GetNextDialog / OnUpdate / OnActivate, the
  photo analyser component ctors, AGeom::Imp_FindIntersect and more. ARootTask.h and AParkInfo.h no longer carry their own stub of
  AGameController. Open from 896: three AOptions::GetOption (register), ASaveData::GetValue(float) (branch), AGeom::Imp_FindRayIntersect.
  Second tries that changed no byte (the source shape is not the cause): ARoadPoint::GetKinematicsObstructionArray,
  AInteriorPath::IsUserAtQueueHead, the ASteerInteraction ctor. CanHaveNormalVisitors filed (register). User (2026-12-20): next, put
  the virtual functions of the biggest SimJP classes in the binary's slot order (Notes\classes.csv) before writing their functions.
  Round 897 (class layouts first, as the user chose): AGUIGameHUD is 0x38 bytes (its constructor fills up to +0x34), so ARootState is
  0x48, not 0x1C; every state's leading pad was really the rest of the HUD. ARootState's slots 3-19 are in the binary's order, AGameState
  has slot 20 (ProcessMoreInfo), AMenuState slots 20-24 and its real layout (0x94: three TListeners), AMiniGameState its 47 own slots.
  16 states and AGameController / the managers sit on their real bases (AScrollingState 0x60, AFollowState 0x68, ASelectState 0x84,
  AModalDialogState 0x4C with the AGameDialog* at 0x48, AFrontEndDialogState 0x50, ABuildPlacementState 0x140). 27 AParkManager static
  getters are in-class inline exports (the original never calls them out of line). Matched (+16): AGameController::OnActivate,
  AFrontEndState OnInsertion / OnRemoval, AFrontEndDialogState::OnRemoval, ALoadSaveState CreateState / OnActivate / OnDeactivate,
  AMiniGameState SetState / OnGUIPaintHandler, AMenuState::ProcessCommand and more. Lost and fixed in 898: AFrontEndOptionsState ctor and
  AMessagePopupState SetMessage / SetHeading (they still assumed a TObject base), ADinopediaState::CreateObject (the scorer filed it as
  limited after two misses, but the cause was our class size, not the compiler). Open from 897: AFollowState::OnUpdate (AScrollingState
  did not declare its OnUpdate), AFloraPlacementState::ProcessCommand (branch), AMiniGameState::ScopeZoomToggle (ours inlines
  IsScopeZoomedIn, the original calls it).
  Round 898: about 150 SimJP headers now declare the overrides the binary's vtables show (Class::Name in one of Class's own slots);
  without them a call such as AScrollingState::OnUpdate bound to the base class's function. 12 methods sat under the wrong access
  label. AModalDialogState holds the AGameDialog* at 0x48 (protected). Matched (+22): the four that round 897 broke, AFollowState::OnUpdate,
  ARootStateController ReturnToState / TransferControl / Render, AMiniRgrAttackState's three event handlers, AToshiAnimationSystem::
  PreCacheModel, AVisibleUnit OnDestroy / AddNewComponent (they had the wrong access) and more. Lost and fixed in 899: six AUnit
  functions that make virtual calls (GetSteeringEffect, UpdateControl / Movement / Aesthetics, GetScreenName, Serialise).
  Lesson (5): moving a virtual declaration to fix its access changes the class's slot order; put an access label around it in place.
  (6) The original calls the const AVisibleUnit::GetComponent overloads directly (36 and 31 calls, the non-const ones never), so the
  non-const GetComponent(TClass) is an in-class inline export.
  Round 899 matched (+16): the six AUnit functions round 898 broke, both AUnitBuilding post-created-state functions (GetComponent),
  AUnitDinosaur::IsEnraged, AMiniRgrAttackState::IsValidTarget (m_eMode at 0x790), AFollowCamera GetDesiredDist / UnlockHorizAngle,
  ADinoLureComponent ModifyDispenseState / Command_EmitGasNow, ASecurityCameraState::OnRemoval, AFrontEndMovieState::OnActivate.
  Open from 899: AVisBalloonComponent::GetBalloonUnit (branch, two tries). Most small functions left need class layouts that are
  not recovered yet (members behind m_unkXX pads), so the next rounds recover layouts class by class.
  Round 900 matched (+8): ARootState ProcessControllerLoss / TransferControlTemporary / TransferControl / RemoveSelf /
  ReturnToState / IsInput (0x0E is the temporary-transfer flag), AGameState ProcessInput / OnRemoval (sm_iGCRefCount). g_84d9c0 is
  AInputMap::ms_pSingleton. Open: ARootState::ReturnToFrontEnd (ours inlines GetCurrent, the original calls it; TU split next).
  Round 901 (the biggest round so far, 263 files): about 60 SimJP classes declare their virtual functions in the binary's slot
  order (classes whose vtable differs: 259 -> 146), about 330 getters the original never calls out of line are in-class inline
  exports, and singletons carry their real static names (ASoundManager / AMusicManager s_pInstance, AOptions ms_pSingleton,
  AUnitSelection m_bStateUpdateNeeded). Matched (+116): AUnitVehicle 10, AUnitHelicopterCommon 8, ATurretComponent 5, TGUIScreen 4,
  HumanFatalityEvent 4 (an exported nested class holding a TManagedPtr<AUnitProxy>; its implicit copy, assignment and dtor are
  exported), AVisitorInterface 4, AScopeCamera 4, AHelicopterSteer 4, TSysShaderHAL 3, ATurretControlState 3, TGrassShaderHAL 2 and
  about 70 single functions across SimJP (visitor building components, walls, steering, sound, dialogs, states). Lost: ASafariSteer::
  IsAtRestPoint (the original calls IsSteerState out of line, so IsSteerState is not inline; fixed in 902) and AAutosaveManager::
  OnCreate (load order changed when the options global became AOptions::GetOptions(); fixed in 902). The scorer filed IsAtRestPoint as
  limited after two misses; the cause was our header. Open from 901 (27, first tries): AFlockManager::Update, ASteerManager::NewVisitID,
  AUnitHelicopter UpdateWeatherFeatures / GetTerrainHeight, AUnitVehicle IsJeepInactive / GetNormalisedFuelLeft, AVisBalloonComponent
  JumpToUnit / UpdateCrashProbability, AHelicopterSteer x3, ATreeDistribution::ToInt, AWallUnitNode::SetHealth and more.
  Lesson (7): a function in the inline-export block (SimJP RVA 0x66000-0x6a000) can still be called out of line by its neighbours
  in that block (IsAtRestPoint calls IsSteerState); check the callers' asm before moving a getter inline.
  Round 902 (87 files): matched (+46): PGUIRenderer 12 (PGUITRDisplayContext ctor / Create, the font and texture factories' ctors /
  dtors and Font / Texture members, the viewport handler's begin / end render events; PGUIRenderer.h now uses the real GUI headers,
  not stand-ins), AUnitInvisBeacon::Imp_UpdateControl, TGUIFont::CharToString, and 32 SimJP functions: AAnimatableObject x8 (getters and
  animation-system forwarders), AActiveUnit SetSick / SetDefenseRoar / DestroyUnit / IsTerritoryAllowed / InitialiseUnit /
  AnyAliveUnitCompare (+ IsTargetTerritoryAllowed, which calls IsTerritoryAllowed by its real name now), the four implicit
  AAccessor / ABaseAccessor copies (both classes are exported whole now), AUnitTerritory::GetTerritoryFactor, ATarget::SetTargetUnit,
  ASteer::SetOwner, AEnclosureAnalyser::SetOwner, both ADinoList counters, APlayerInfo::CanCost (AGameController::
  AreGameSystemsDisabled is inline now), AServiceTarget::SetNumModPriorities, ASoundManager::SetPaused, APrimWallManagerPlugin::
  GetWallSize, the ShouldAnyRoadPointsBeDirty retry and both round 901 losses. Statics now carry their exported names: the 31 AParkManager managers (m_pDNAManager ...; ms_pInstance is s_pThisObject),
  AUnit::m_pUnitManager, the ASoundManager tables (s_aChannels, s_aSamples, s_pFileSystem, s_iPauseCount, s_bUseHardware,
  s_aSoundStringBuffer); 15 AActiveUnit / AVisibleUnit placeholder functions got their export names. Lost (2):
  PGUITRTextureFactory::IsTextureIDValid (branch layout after m_iTextureCount became m_oTextures.Count(); 903 nests the test) and
  AUnit::UnitExitPark (it reads AUnitManager::ms_pSingleton at 0x84c3e0, not AUnit::m_pUnitManager at 0x84c718; the old
  AUnitManager::ms_pUnitManager name was unverified, so the byte match hid the wrong target; 903 uses the inline GetUnitManager()).
  Open from 902 (28, first tries): AActualStaffController StaffFireRef / CanJumpToStaff / JumpToStaff, AInteriorPath user counters x3,
  the two AssignSteerInteraction, AAttachedTransform Assign / SetTransformObject, IsValidDinoType / TimsIsValidDinoType,
  GetAnimFromList / GetNextAnimFromList, AQualities::GetBestDinoSeenWorth, ASoundManager::SetVolume and more.
  Lesson (8): a static under a name the binary does not export still byte-matches, but symcheck cannot verify it; renaming it to the
  exported name can expose that it was the wrong global (UnitExitPark). Look up the address before renaming.
  Round 903 (29 files, a small round): matched (+13): both round 902 losses (UnitExitPark through the inline AUnitManager::
  GetUnitManager(), which returns ms_pSingleton), PGUITRDisplayContext dtor (a null test before each factory delete),
  AssignSafariNetwork, AUnit / AActiveUnit GetTraitIndex (AUnitTraits::GetTraitStringDirect with ETRAIT_TYPES 0 and 2),
  AStaffController::DebugCreateAllSlaveUnits, AShootingUnitComponent::RemoveWeaponOwner, ARootState::AddChild,
  AMiniRgrAttackState::GetItemType, ASafariPath::ValidateDirection, AAnimBreakpoint::GetTypeForName (s_szTypeNames), and
  AActionValues::GetID in both SimJP and Units. Open from 903: ResolveMaterials, InsertColour, FindExistingState, AParam(TVector4),
  and still IsTextureIDValid and both AssignSteerInteraction. Most small SimJP functions still unwritten read file-static name tables
  or classes we do not model yet (ADinoConstants name tables, ASample's vtable, the food dispenser's static data); round 904
  adds those first.
  Round 904 (70 files): first the missing tables and classes (ADinoConstants name tables, the real TRandom in ARootTask,
  AUnitFactoryUnitType as a TNodeList node, the service target list in AActualStaffControllerList, AServiceTarget's managed
  proxy, the tornado pointer, TGUIWidget's input emitter, a size-only TMap for TLocale), then 64 new functions. Matched (+28):
  TGUIWidget OnButtonRepeat / Release / Hit / OnAxisMove, TLocale::GetNumberedStrings, GetTraitStringDirect, GetDriveRateIndex,
  AUnitBuilding InitialiseUnit / ConvertFacingToVector, AUnitDinosaur OnDestroy / ExecuteOrder_Subdue, AActualStaffControllerList
  GetSerialisationReference / DeserialiseLinkReference / NumUnclaimedTargets, ~AServiceTarget, HireStaffButton, SetToggleField,
  DinoCompareName, AInteriorPath Is...AnimationUnlocked x2, AParams(int), SetLookFSM, AVisitorInterface AddAttachment /
  GetCurrentAttachmentType, AMission HideHint / GetVisitorFatalities / ObjectivesClosed / SysInternalSpawnMission.
  Lost: the whole of AUnitManager.cpp (41 functions) did not compile under ICC: AUnitFactoryUnitType.h now includes
  TNodeList.h, and AUnitManager.cpp included it before AUnitManager.h, which defines TNODELIST_NO_DTOR first; the TNodeList<AUnit>
  destructors were instantiated and failed. Round 905 includes AUnitManager.h first. Also lost: AServiceTarget::IsMatch(AUnit*)
  (GetUnit is no longer inlined into it since the proxy became a TManagedPtr). Lesson (9): ICC instantiates member templates that
  clang skips, so the clang check does not catch a header that pulls in TNodeList.h before a file's TNODELIST_NO_DTOR; check the
  include order of the three headers that define it (AUnitManager.h, AUnitBuilding.h, ARoadPoint.h).
  Round 905 (22 files, a repair round): AUnitManager.cpp compiles again (AUnitManager.h first) and all 41 of its functions are
  back; no other file lost the no-destructor setting (checked every .cpp with a preprocessor run). New matches: AUnitBuilding
  ExecuteOrder_StructureSummary / GetBuildingAnimIndexForAnimName, AUnitDinosaur and AUnitFood GetTraitIndex,
  AUnitHelicopterCommon::ExecuteOrder_Info and AVisitorInterface ExecuteOrder_Guestbook / Passport (AUnitInfoState is 0x90
  bytes), AVisibleUnit::SetHashExclude, and on retry PlayEmergencyVO (the sound manager is read before the random number) and
  the three ADinoConstants Translate functions (TPCString operator* in place of GetCString: the branch layout follows the
  accessor). The scorer auto-filed three functions after two misses (MatchIsLiveSickHerbivore / SickCarnivoreDinosaur,
  register choice only; IsBadWeather, where the original saves no register); they are not proven compiler-limited and stay on
  the retry list. Still open from 904 / 905: IsMatch(AUnit*), the other dinosaur matchers and ranger orders, the staff list
  loops, AVisibleUnit::GetTraitIndex, CanPurchaseJeep, FindType, both APrimBox ctors, DeinitTornado, IncreaseWanderRandomCount.
  Round 906 (17 files, 35 written, 28 matched): the shader DLLs. TSysShaderHAL / TSpriteShaderHAL / TSkinShaderHAL /
  TGrassShaderHAL / TWaterShaderHAL CreateMaterial and CreateMesh all match with one shape: Validate() where the
  original calls vtable slot 4, m_pRenderer->CreateResource(&XHAL::m_sClass, name, this), SetShader(this) (the base
  material / mesh class names its HAL shader as a friend, because TMaterial::SetShader / TMesh::SetShader are
  protected), then the order table's RegisterMaterial for materials. The HAL constructors and destructors match when
  the platform class (TSysShader, TSysMaterial, TSpriteMesh, TSkinMaterial, ...) gets its own out-of-line constructor
  / destructor in the platform .cpp, as the original calls them out of line. d3d8min.h has D3DCAPS8, IDirect3D8 and
  the device's shader slots 74-90 (SDK names). New shader virtuals are declared after the existing ones, so no vtable
  slot a matched function uses has moved. Files that include TRenderD3DInterface.h do not compile under clang
  (windows.h); that is a local check problem only. Open from 906: TSysShaderHAL Invalidate / IsCapableHighEnd /
  IsCapableLightScattering / TSysMaterialHAL::PostRender, TSpriteShaderHAL::Invalidate, TSpriteMeshHAL::Create,
  TSpriteShaderOrderTable::AllocRenderPacket.
  User (2026-12-23): session ended after round 906 was scored. NEXT (round 907): score nothing first; model the missing
  classes before writing (Units.dll AUnitHatcheryDialog, AUnitVisitorDialog, AUnitBalloon, AUnitTornado; the SimJP
  classes behind the ~700 small unwritten functions, e.g. AParkManager's popup members 0x74-0x7C, APopupHudElement,
  the ACameraMove transitions, AMusicManager, ASoundManager), then write everything that depends on them across every
  file in one big round; retry the seven 906 mismatches. After each scored round, send the four files at once.
  User (2026-12-20): every round as big as possible, across all game files.
- **2026-12-17 (cloud mismatch session, all 19 binaries, rounds 862-893, ended 2026-12-19).** scoreall after round 893 (NOT anti-cheat verified): 12,516
  matched, 2 open (CeilToInt / FloorToInt, deferred by the user), 302 compiler-limited, 28 need a human, 7,610 not written; no
  regressions (12,435 matched after round 861). Every open mismatch of this session is matched or filed with evidence.
  Rounds are written in the cloud and built by the user on the VM. Matched in 862-885: the TTerrainShaderD3D intermediate classes (TTerrainMaterial,
  TWaterMesh and the rest, with their own TClass and out-of-line ctors / dtors), TGrassMaterialHAL, the PGUICore default
  ctors (each ends by setting m_pWidgetInfo to its own ms_widget_info), TGUILayoutManager / TGUITextureSection ctors, QuickExp, Imp_GetScreenName,
  ~AGeomIntersectResult, SetTextureStages, TLineMeshHAL copy ctor, ~TGUIFormattedText, ShowTrees, AUnitFood::StaticGetOrders / GetOrders (round 867:
  the original never calls the empty AUnitFood::InsertOrders), ARangerControllerList::CreateObject (round 868), the four exported dtors and all 11 TGUIPropertySpecSimple
  functions (round 869), the HermiteKey copy / default ctors (round 870), PutPropertyBlock, TMath::SphereIntersection and
  TTerrainInterface::SetLightColours (round 871), TMath::SphereIntersectionPlanar (round 872), PPropertyReader::Token2Value and AUnitFactory::GetUnitType (round 873), ASimJPRiverGeneration::Split (round 881), ASimJPTerrain::IsCoast (round 884), TArray<TGUIStateVarInfo>::operator= (round 885).
  Lessons: (1) TU-split rule also for base ctors: PGUIPanel / PGUIDialog ctors live in PGUICore\PGUIBaseConstructors.cpp and the TGUIWindow ctor
  in TGUIWindow.cpp, because the original calls them out of line from the derived ctors (+5 in round 866). (2) An array element type that
  is not plain data (a declared ctor, e.g. TVector3 members) gives new[] a null test and delete[] a doubled `je` (Contact, APrimComposite::Child).
  (3) TUs that do not include TNewDelete.h call the external new/delete from template COMDATs where the original inlines tmalloc. But TGUI's
  TArray<TPCString> / TArray<TGUIStateVarInfo>::operator= still call operator new out of line (as its own COMDAT) even with TNewDelete.h first
  and with -Qsfalign- (round 867: no byte changed), while tfree is inlined in the same function. Fixed in round 885: TNewDelete.h now
  declares an inline global operator new[] (tmalloc(size, 0, -1)); `new T[n]` for a class with a dtor used the out-of-line operator new without it.
  (4) A member stored before a class-type member's ctor goes in the initialiser list (TGUITextureSection::m_sTexture).
  (5) Read the original's calls before chasing registers: a call the original does not make (InsertOrders) shows up as "regalloc".
  (6) An exported inline dtor written out (`__declspec(dllexport) virtual ~X() {}`) stores the vptr before calling ~TObject; the originals
  (AUnitTimer, HermiteKey, AGeomRayIntersectResult, ADummyTask) do not. Class-level `class __declspec(dllexport) X` with an implicit dtor
  matches them all (round 869; member-level dllexport must then go, C2487).
  (7) Round 869 shapes with no match: both TGUIPropertySpec loop ctors under -O1, -Qunroll0, -Qip, -Ob1, -Qscalar_rep- (no byte changes;
  the copy ctor's switch form is 38 bytes off), IsInRegion (outer-loop section z, shift form: worse), GetUIFlags x3, FindThread x3,
  TNativeFile::Write local order x3, DeleteResourceAtomic x3 (all equal to the source); TISOFile::LoadBuffer without the file/target locals
  is 102 bytes off against 143 for the source.
  (8) Round 870: HermiteKey has TNodeList<HermiteKey>::TNode as its FIRST base and TObject second (the vptr stays at +0, the node at
  +4..+0xC; the implicit ctors build the node before calling TObject's ctor): +2. PutPropertyBlock matched in a test with the end
  iterator taken once and one || failure test per branch (now in the source); TDImpMaterial::FileRead as a switch is 233 bytes off
  against 428 (now in the source). No change: CreateIcons x2, SetNumParams x3, GetNext x3, LoadSkinMaterial / LoadSpriteMaterial;
  worse: mouse ProcessEvents case order, TQuaternion::Lerp with an inline negate.
  (9) Round 871: SphereIntersection matched with the offset scale in a local (the original divides before setting up the call);
  SetLightColours matched with default-constructed grass colours assigned, the same style as SetAmbientColour / SetSunColour.
  verdict.py files a regalloc / sched / fp function after its second changed attempt, but a second miss is not evidence: write the wall
  for every filing in COMPILER_LIMITED.md (round 871 section) and only send a second attempt once the wall is named. EnableScratchPad and
  ChangeToManaged: the round 870 shapes differ from the original by registers only (round 871 shapes were worse; the round 872 source goes back to the round 870 shapes).
  RaySegmentVsLine2D: same operations, x87 product scheduling. SphereIntersectionPlanar matched in round 872 with penetration declared
  first, as in SphereIntersection (so verdict.py's limited filing was not a wall).
  Normalise x3, TGenericFifo::Create (semaphore argument order) and GetBoneTransformCurrent (branch order) compiled to the same bytes.
  Filed limited with dump evidence: the SimJP `jcc; jmp` build-signature functions, SimJP -Op float forms (fchs; fadd, stack store-reload,
  80-bit spills; re-test with the -Op decision), ARootStateController ctor (sched), TGUIInterface::InitialiseStatic (duplicated epilogue).
  Tried without a match: ATarget ctor (3 shapes, 32 bytes off), TVector2 / TVector3::Normalise (Set(...) and early return; register choice only);
  round 867 shapes, all equal to or worse than the source: IncreaseVertexCacheTStamp (3), SafeGetHeightPositionSet (in-range test first),
  PGUIPanel::Pack (2), EnsureVisibleImpl x2 (end iterator first), UpdateVirtualButtons (stick arrays: 751 bytes off), TNativeFile::Write
  (bytesWritten declared late), ASimJPSingleTendril::GetNext (visited test inside the range block).
  (10) Round 872: the three empty TGUI InitialiseStatic bodies (TGUIStyle, TGUIWidget, TGUIWindow) were written from the original.
  Two declaration walls found in the result: (a) with -vmg -vmm ICC still gives a member pointer the 4-byte form when its class is
  complete at the point the pointer type is formed; TGUIPropertySpecSimple.h must be included while TGUIDeserialisable is only declared
  (as TGUIPropertySpecSimple.cpp does), so Setter/Getter are 8 bytes and `new` takes 0x40 (ours had 0x30 and passed 7 words instead of 9);
  (b) TGUIStyle / TGUIWidget build ms_oPropertySet with the out-of-line TArray(int grow, int capacity) ctor, called with (4, 0), and
  TGUIWindow with the inline default ctor. verdict.py filed all three "regalloc" after the empty body plus this one; they are not walls.
  Test wins: Token2Value as a switch on the token type (VarToken1/2 match), AUnitFactory::GetUnitType as
  `if (!type) type = LoadUnitType(name); return type;` (VarUnitType1/2 match; callers inline it, so AUnitManager.h's dependents need regress),
  Split with the clamps by value (15 bytes off from 235). CalcPercentageLand and TScene::Update: one independent instruction pair
  scheduled the other way round (evidence in COMPILER_LIMITED.md, round 872 section).
  (11) Round 873: Token2Value (switch on the token type) and AUnitFactory::GetUnitType (AUnitManager.h; no regression in its 28
  dependents) matched. The three TGUI InitialiseStatic bodies now have the 8-byte member pointers (the spec copies are word for word
  the original's), but they hit the inliner: the same TArray::Push / TSortedArray::Insert are called out of line at some sites and
  inlined at others in one function (TGUIStyle: the first pair calls 0x19ea0 / 0x19e50, the next four are inlined; TGUIWidget: all nine
  out of line; TGUIWindow: both inlined), and TArray(int, int) is out of line there while the matched PPropertyValueArray ctors inline
  it. Ours inlines every site. One inline definition gives both in the original, so this is ICC's inline budget for the TU (the
  TGUIStyle / TGUIWidget / TGUIWindow TUs still have unwritten functions; untested whether writing them changes the budget).
  HeightBasedSmooth (filed regalloc by verdict.py) is not a proven wall: the original works out the window start in x after the y-loop
  guard and loads 0.0 before 1.0 (VarSmooth3-5 in round 874). No change: Split2/3 (15), TStamp4-6 (7, the wrap test folds),
  VirtButtons3 (local names do not move the save slots), UIFlags1 (19) / UIFlags2 (134), Pack2 (GetSize, 10; Pack1 does not compile:
  m_sWidth is private). Closer: IsCoast with IsLand inline 145 (from 168; IsLand at 0x1c100 has no direct callers).
  (12) Round 874: no new match and no regression (12,508 / 57 / 256 unchanged). Reshaping a branch in the source does not reach the
  bytes: SetNumParams inside `if (m_iNumParams != numParams)`, Lerp with the `>= 0` branch first and GetNext with the visited test
  returning first all compiled to the same bytes as round 873 (ICC normalises the branch layout). Test wins: ARangerControllerList::Deserialise
  with one index `i` shared by both loops (VarRangerList2 matches; 4 bytes off with two loop variables), OnBeginRenderEvent with the
  projection stored as a chained assignment (`m_Proj.y = m_Proj.x = width * 0.5f / tan(fov * 0.5f)`; VarBeginRender1 14 bytes off
  from 26), ABuildingSteer::Serialise 29 from 30. No change: TableBox / ListBox EnsureVisibleImpl (7 / 25), FindThread (43),
  DeleteResourceAtomic (39), GetNext2 (27), CreateIcons1 (32), ATarget ctor x2 (32), TNativeFile::Write (112). Worse: Normalise
  variants (all three stay at 5: ours uses edi/esi where the original uses ebx/edi), TTerrainObject::Render (34), IsCoast3 (219),
  HeightBasedSmooth 4/5 (Smooth3 363 from 396).
  (13) Round 875: +1 (ARangerControllerList::Deserialise with one loop index), no regressions (12,509 / 56 / 256). Test wins:
  TNativeFile::Write matches with the unbuffered path in an `else` block that declares its own `DWORD bytesWritten` (VarNativeWrite3;
  the block-scoped local takes the lower stack slot), OnBeginRenderEvent matches with the projection type as a `switch` (VarBeginRender3;
  the if / else-if form puts the perspective call last). Both go into the source in round 876. CreateSystemResources matches only when
  m_SystemResources[7] is re-read into a local before each shader's TClass::Find (VarSysRes1); the re-assignments are redundant, so it
  is not applied: the original reads the parent before the Find, which points at the parent coming from a call (GetSystemResource,
  0xc430, inlined); round 876 tests that. IsGrass through the header UI-field helpers (GetTLUIFromFlags etc.) is 17 bytes off from 92:
  the shifts now come from memory as in the original; left: the original falls through to TL / TR (z >= 8) and keeps a separate
  return-false block for the water test. No change: TTerrainObject::Render (27). Worse: FindThread3/4 (49 / 113), VirtButtons4/5 (751).
  (14) Round 876: +2 (TNativeFile::Write, OnBeginRenderEvent as a switch), no regressions (12,511 / 54 / 256). The UI-field
  functions want the z test written as `localZ < 8` first (BL / BR in the then-branch): IsGrass through the helpers with that order is
  15 bytes off (VarIsGrass2; left: the water test's return-false is a separate block in the original), IsInRegion with that order and
  the local position computed before GetSectionFlags is 20 bytes off from 214 (VarInRegion2; left: the original takes sectionZ before
  the inner loop test). Both go into the source in round 877. Water test as `return !water` (43) or `if (water) return false` (36)
  is worse. CreateSystemResources with the shader parent from GetSystemResource is worse (269, inlined before or after), so the parent
  read before Find stays unexplained.
  (15) Round 877: no new match (12,511 / 53 / 257). IsInRegion with sectionZ taken at the top of the z loop (outside the x loop)
  is an exact MATCH (VarInRegion4) and goes into the source in round 878; the scoring tool had already filed the source version
  as limited (regalloc), which the source change replaces. IsGrass stays 15 bytes off with the z<8-first order: the original keeps the
  water test's return-false as its own block after the return-true, which none of `return !b && !r && !w`, a single || test or a
  nested water test reproduce (53 / 15 / 65).
  (16) Round 878: +1 (ASimJPTerrain::IsInRegion, removed from COMPILER_LIMITED.md), no regressions (12,512 / 53 / 256). The 37
  throw-away tests on 21 other open functions moved none closer: Normalise x3 stays 5 (ebx vs edi for the zero, with Set or the
  zero case first), TableBox EnsureVisibleImpl 7 and ListBox 25 (iterator order), Pack 10, TStamp 7, Fifo Create 5, GetUIFlags 19
  (lookup inside the bounds test), IsGrass 15 (early returns 37-44), FindThread 43, ATarget 32 (initialiser list), DeleteResourceAtomic
  39 (early return), FindResource 86 (if/else start, for loops); IsCoast 119-130 from 168 (land test in a bool: closer, not close),
  Lerp, SetNumParams and GetBoneTransformCurrent worse. VarSkinMat3 / VarSpriteMat3 did not compile.
  (17) Round 879: no new match in the source (12,512 / 53 / 256), no regressions; 48 throw-away tests on 24 open functions.
  The ASimJPTendrilsGeneration ctor is an exact MATCH with the direction (sin / cos of the angle) computed into locals before the
  `new ASimJPSingleTendril` in the loop (VarTend1-3, float or double locals alike); it goes into the source in round 880. Closer, and
  also going into the source in round 880: SobelDualEdgeMask 222 from 257 (max written inline as `(gy < gx) ? gx : gy`; row indices
  are worse, 272 / 323), CopyRegion 432 from 459 (width / height locals before the new), EnumerateDeviceCallback 611 from 670 (keyboard
  case first in the switch), ProcessRepeats 181 from 213 (while loop, `continue` after RemoveFast; the original keeps the entry pointer
  in ebp and reads the timer through the array), SafeGetHeightPositionSet 150 from 181 (separate ifs; the original's layout is an
  if / else-if per axis), ListBox / TableBox EnsureVisibleImpl 24 / 6 (`end != it`; what is left is it / end register choice).
  TLightingNode::Render with the old ambient colour saved first counts fewer bytes (299 / 324) but the original copies both matrices
  first and only schedules the ambient w read early, so the source keeps its order (scheduling). Equal to the source: Split x3 (15;
  the original's frame is 8 bytes smaller and its y line loads scale before roughness), GetNext x2 (27), FindThread (43), CreateTask
  (191), Skin / Sprite material (159 / 200), FileRead (233), GetBoneTransformCurrent (143), EnumObjectCallback (55: the difference is
  inside the inlined TLString assignment). Worse: Push x2, GetLocalMatrix x2, Invert with source locals (370), SetEdgesZero x2,
  TStamp x2, FileRead1 (517).
  (18) Round 880: +1 (the ASimJPTendrilsGeneration ctor), no regressions (12,513 / 48 / 260). The scoring tool filed ListBox / TableBox
  EnsureVisibleImpl, CopyRegion and EnumerateDeviceCallback as limited (regalloc) after their second miss; they stay on the work list,
  since the attempt budget is unlimited. ASimJPRiverGeneration::Split is an exact MATCH with `m_fRoughness * scale * GetFloat2()` on
  BOTH lines (VarSplit4; the y line's `scale * m_fRoughness` was the 15-byte difference) and goes into the source in round 881.
  No change or worse: ProcessRepeats by reference (181) or with the timer through the array (216), SafeGetHeightPositionSet with
  if / else if (181, separate ifs stay at 150), EnsureVisibleImpl with end declared first (29 / 11), GetNext returning this straight
  after marking it visited (106).
  (19) Round 881: +1 (ASimJPRiverGeneration::Split from VarSplit4), no regressions (12,514 / 47 / 260). IsCoast: the original inlines
  IsLand (heightfield GetHeight through [ecx+0x28], the bool materialised with mov edx,1 / xor ecx,ecx / ja, then movzx / test) for the
  centre and every neighbour; IsLand defined (not inline) before IsCoast in the same file is still called (VarCoast5, 168 as the
  source), so IsLand is probably an inline in ASimJPTerrain.h with an exported copy (0x1c100 has no direct callers); round 882 tests an
  inline definition. Lerp with dot < 0 first compiles to the same bytes as the source (ICC picks the layout). Push / GetLocalMatrix with
  the quaternion mode tested apart: 374 / 322 as the source. GetNext with break: 27 (source 24). The IsGrass and GetUIFlags tests read
  the flag values from memory (the Var copied no constant definitions), so they are not valid tests and are repeated in round 882.
  (20) Round 882: no change (12,514 / 47 / 260 / 26 / 7,611), no regressions. VarCoast6 (IsLand as an `inline` member defined before
  IsCoast, IsCoast written as !IsLand tests) inlines IsLand for the centre and all four neighbours: 145 bytes against the source's 168, with
  the same instruction pattern as the original; what is left is the callee-saved register choice (ours this/x in edi/esi, original esi/ebp)
  and the layout of the later neighbour blocks. Next for IsCoast: IsLand inline in ASimJPTerrain.h (shared header, run regress.py --who).
  IsGrass13 29 (source 15, worse), UIFlags7 134 (worse), UIFlags8/9 19 (as the source), ListVis7 24 and TableVis7 6 (as the source).
  (21) Round 883: no change in the score (12,514 / 47 / 260 / 26 / 7,611), no regressions; all tests were throw-away. IsCoast MATCHES
  with IsLand as an `inline` definition in ASimJPTerrain.cpp and IsCoast as `if (IsLand(x, z)) { if (neighbour or-chain) return true; }
  return false;` (VarCoast7 with IsLand before, VarCoast10 with IsLand after, both 0; the exported IsLand copy still matches). Round 884
  puts that in the source (IsLand stays at its place, ASimJPTerrain.cpp:578, now `inline`; no header change). Other shapes: Coast8 152,
  Coast9 145, Coast11 251; UIFlags10 19 (as source), UIFlags11 118; SetNumParams via a local pointer 90 / ternary 110 (source 111).
  Flag checks on the unchanged source: -O3 gave the same bytes as -O2 for every function tested. -O1 was worse for most, but closer
  (never matching) for SobelDualEdgeMask 195/222, SetEdgesZero 527/739, TISOFile::LoadBuffer 135/143, GetBoneTransformCurrent 63/143,
  TTransformObject::Push 224/374, TLightingNode::Render 175/324, SetNumParams 93/111. Not valid: VarInvert2/3 built the other Invert
  overload, VarFindRes4/5 did not compile (TResourcePathTokenizer is local to TRenderInterface.cpp).
  (22) Round 884: +1, ASimJPTerrain::IsCoast through an `inline` IsLand (12,515 / 46 / 260 / 26 / 7,611), no regressions. Flag checks on
  the unchanged source of 30 open functions: -G5 and -G7 matched none and were worse for nearly all (slightly smaller only for
  TStamp 6/7, CreateTask 182/191, Dump 239/241, LoadBuffer 139/143, mouse ProcessEvents 614/639, Push 361/374, GetLocalMatrix 296/322);
  -Qunroll0 gave the same bytes as -O2 for 13 of the 14 loop functions, but SetEdgesZero went 739 -> 492 with the same structure as the
  original apart from registers and a 0x18 larger frame in the original: the original does not unroll a loop our -O2 unrolls (next:
  find which loop and the source shape that keeps it rolled). Invert(const TMatrix44&): -O1 302, -G5 299, -G7 300 (source 315).
  FindResource: do-while under if (list) 80, for loop 83, TNode base step 86 (source 86). SetNumParams operand swaps 112, early return
  with if/else 111. Together with round 883 (-O1, -O3) no optimisation or CPU setting reproduces the register / order-only differences.
  (23) Round 885: +1, TArray<TGUIStateVarInfo>::operator= through an inline global operator new[] in TNewDelete.h (12,516 / 45 / 260 / 26 /
  7,611), no regressions; only PPropertyParser and TGuiInterface objects changed, and no other unit calls the out-of-line operator new now.
  TArray<TPCString>::operator= went from 105 to 62 bytes off (what is left is the inline TPCString::operator= layout in the copy loop).
  Compiler records: every object in the 18 original _inst DLLs (270 records) names Intel C++ 5.0.1 build 020125Z with
  `-Qvc6 -nologo -Gz -MD -W3 -vmg -vmm -Zi -O2` and our /D and /I list (no -G; Units has no -Zi); our VM compiler is build 010525Z. So the
  flags are known and already ours, and flag sweeps cannot fix anything: make no more flag variants. The user chose (2026-12-18) to file
  the register / order-only functions under that compiler-build wall: 18 rows in COMPILER_LIMITED.md ("Compiler build wall", round 885),
  which the scorer files on the next scoring. Still in play: ABuildingSteer::Serialise / Deserialise, TArray<RepeatInfo>::SetCapacity,
  TLightingNode::Render, TTerrainObject::Render, both TGUIPropertySpec ctors, and the 20 structural ones.
  (24) Round 886: no change (12,516 / 27 / 278 / 26 / 7,611), no regressions; the 18 compiler-build-wall rows filed as planned. Throw-away
  variants, none better: ABuildingSteer::Serialise with a local building pointer 90 (source 30), with a reference before StartSubSection 32;
  Deserialise with the building pointer read before ASteer::Deserialise 45 (source 8); CreateIcons with the TManagedPtr in its own scope 32
  (source 32, same diff); TTerrainObject::Render with Set() calls 34 (source 27). The user asked (2026-12-18) for bigger rounds: test new
  shapes for as many of the 27 open functions as possible each round.
  (25) Round 887: no new match, no regressions (12,516 / 27 / 279 / 26 / 7,610); the TGUIScreen.h change rebuilt PGUICore, SimJP and
  TGuiInterface with no loss. TGUIScreen::TGUIScreen (0x13510) is now written (the list node is a base of its own whose links point at the
  screen, TGUIInputManager a plain interface, ms_widget_info, SetEnabled / SetVisible): everything else lines up, but the original inlines
  TArray<TGUIWidget*>::SetCapacity (tmalloc, the Min copy loop, the zero-capacity free) inside m_oFocusGrabWidgets.Add(0) and we call it,
  so the registers differ. The scoring tool filed it as limited (regalloc) on its second miss; it stays on the work list (an inlining
  difference, not a compiler wall). Throw-away variants, none matched: SetEdgesZero with the edge from the smaller closeness 698 (source
  739, both forms); TTextureFactory::Dump with the count raised after the line 237 (source 241), with a named line string 241;
  ProcessRepeats removing through a TArray iterator 180 (source 181, both forms); TQuaternion::Lerp with a TVector4 target 150 / member
  copy 147 (source 108); LoadSpriteMaterial with one index local 200 (same as the source), failing after the loop 232; SafeGetHeightPositionSet
  with else-if clamps 181 (source 150); IsGrass as one chain 53 / one result local 86 (source 15); Sobel in the original's load order with
  pointers 222 (same as the source), with row indices 277 / 283; TGUIPropertySpec enum ctor with a named pooled string 55 (same), with the
  enumCount bound 271 (source 55); copy ctor with source / destination pointers 238 and the array made first 218 (source 38).
  (26) Round 888: no change (12,516 / 27 / 279 / 26 / 7,610), no regressions. The TGUIScreen ctor alone in its own file compiles to the
  same 314 bytes as in TGUIScreen.cpp: our compiler keeps TArray<TGUIWidget*>::SetCapacity out of line whatever else the file holds,
  while the original inlines it (the same inlining difference as the three widget InitialiseStatic rows already filed). Closer but not
  matched: mouse ProcessEvents with the button cases in the original's compare order 0, 1, 2 (610, source 639), SetEdgesZero with the
  per-column distance fraction 699 (source 739), Dump with the list end read once 237 (241). The same as the source: FindResource with
  the name test in the loop condition (both forms, 86: ICC lays out every form tried alike), FileRead with the codebook size by if-else
  (233), LoadSpriteMaterial through the material slot (200). Worse: Invert(source) with the 3x3 read into locals 370 / 367 (source 315),
  Lerp with 1 - t first 168 / 170 (108), IsGrass return !water 43 / water as its own return 36 (15), FileRead with the counts at the top 517.
  (27) Round 889: no new match, no regressions (12,516 / 25 / 281 / 26 / 7,610). A scan of every variant built since round 862 found five
  closer readable forms never adopted; now in Src: mouse ProcessEvents 586 (was 639), TISOFile::LoadBuffer 102 (143), FindResource 80
  (86), SetEdgesZero 698 (739), TTextureFactory::Dump 237 (241). The scoring tool filed LoadBuffer and Dump (regalloc) on their changed
  attempt; like the TGUIScreen ctor they stay on the work list until the user decides. Flag variants that came closer (-O1: SetEdgesZero
  492, Sobel 195, TLightingNode::Render 175, CreateTask 182, Invert 299, TStamp 6) are not usable. Variants on top: the mouse button set
  before the switch and FindResource guarded by the resource both give the same bytes as the new source. A function-by-function evidence
  review for the user is in after889\EVIDENCE_REVIEW.md.
  (28) Round 890: the user filed group A of the review (COMPILER_LIMITED.md "Compiler build wall, second set"): 12 of the 14 are filed
  now. The two TArray SetCapacity copies are not: the scorer matches rows by Class::method, and a template member has no such name
  (triage_lib's pretty() keeps the mangled name, and verdict's already_listed needs a word boundary before it), so their row is on record
  but they still count as open. A scorer fix would go through a proposal. Group B header test (user asked): TPCString::operator= taking
  the new pointer from its local made all three worse (TGUIPropertySpec copy ctor 38 -> 149, enum ctor 55 -> 116, TArray<TPCString>
  copy 50 -> 106) and lost 25 matches in PPropertyParser, TGuiInterface and TKernelInterface (the out-of-line TPCString::operator=,
  the PProperty / TGUI*Info / TLocaleInfo assignments and the SetName family), so the original's inline re-reads o.m_pPooled as
  ours did. Reverted in round 891; the scorer auto-filed five of the lost ones on the changed build and those rows are taken out
  with the revert. Variants: Invert(source) with the cofactor operands in the original's load order 296 (source 315, the best
  non-flag form, adopted in 891); IsGrass if / else 36 (15); LoadSpriteMaterial read-success branch 204 (200).
  (29) Round 891: TPString.h back, all 25 matches back, no other change (12,516 / 12 / 292 / 28 / 7,610). Group B shelved as the user
  planned (COMPILER_LIMITED.md "Shelved after the TPString.h test": a TGUIPropertySpec ctor row; the TPCString array copy is a template
  member, so it stays counted, now as need-a-human, with the copy constructor until the row applies). Invert(source) with the
  original's operand order built at 296 bytes (source was 315); the scorer filed it on that changed attempt, it stays on the work list
  with group C. VarInvertC2 (all nine cofactors before the test) 366, worse. Work list now: group C (IsGrass, SetEdgesZero, Sobel, mouse ProcessEvents, Invert(source), FileRead, FindResource,
  LoadSpriteMaterial, SafeGetHeightPositionSet); the two SetCapacity copies and the TPCString array copy are filed in the notes but the
  scorer cannot apply a row to a template member; CeilToInt / FloorToInt deferred.
  (30) Round 892: no change (12,516 / 12 / 292 / 28 / 7,610). Sobel with the original's indexing decoded from its code (running row
  index, +21 per row, a column index beside x) 226 / 245 (source 222); FindResource do-while with the TNode base step 98 (80). Scorer
  note: a row only moves a function that is open or matched (verdict.py), so the TGUIPropertySpec copy constructor and the TPCString
  array copy stay need-a-human; the limited_template_rows proposal therefore changes only the two SetCapacity copies (PROPOSAL.md
  corrected in round 893).
  (31) Round 893 (last of the session): no new match; SafeGetHeightPositionSet with both limits first 147 (source 150, not adopted),
  IsGrass with early returns 16 (15). The user accepted the limited_template_rows scorer change, so the two SetCapacity copies are
  limited. Group C's untried ideas are exhausted, so its 9 functions are filed (COMPILER_LIMITED.md "Compiler build wall, group C"),
  as the user decided. Parked work is in Notes\FOR_OPUS.md (groups A, B, C); IsGrass (15 bytes) added to PERMUTER_TARGETS.txt.
  The user lifted the attempt budget: keep going until every open function is matched or filed limited with evidence.
  Focus (user, 2026-12-17): open mismatches only, until only compiler-limited functions are left; write an unwritten function only when a
  fix for an open mismatch also fixes it. Next: run the anti-cheat (py C:\AntiCheat\anticheat.py C:\OpenSourceProjects\JPOGDecompiled --rebuild) and
  the permuter on PERMUTER_TARGETS.txt; the 28 need-a-human functions are the next pool; the -Op / assembly decision is still deferred; then anticheat.py --rebuild;
  skip the deferred -Op and assembly-looking functions.
- **2026-12-16/17 (all 19 binaries, rounds 837-861; four mismatch sessions).** scoreall after round 861 (NOT anti-cheat verified): 12,435 matched, 161 open, 221 compiler-limited, 7,615 not written; no known regressions.
  Anti-cheat run of 2026-12-16 14:00 (after round 844): no rule violations, 11,124 readable + partial (54.4%), 442 mismatches. Main wins: list / array iterator
  forms, x87 operand order, hidden constants, null checks behind a bool inline (six AActiveUnit functions at once), real members instead of pads
  (PGUI listener lists and emitters, TGUIFont glyph map), all accessor tables, TTask / TScheduler on TNodeTree<TTask>, AAccessor, AMoveAnimationSet,
  AGeomIntersectResult, 29 DeinitialiseStatic functions (round 851). Details: MATCHING_NOTES.md (session 2026-12-16/17).
  Lessons: (1) read a pad's use in the destructor first: it names the member's type. (2) A list header change is checked on all 19 binaries: round
  849 moved the accessor into IsEmpty and lost 22 matches, round 850 moved it into RemoveHead. (3) Test shapes (VarN files, at most 128 KB, only
  functions that vary) answer a spelling question for 20 forms in one round; they are deleted by the build. (4) -Op and assembly-looking functions stay
  deferred (DEFERRED_DECISIONS.md); `fnstcw` conversions and `x * 2.0f` as fmul belong to that group.
  Round 856: PPropertyWriter::Save and TInputDevice::IsLatched (lost in 851) match again; a register-order difference in an index or a test was four
  times a member read where the original calls the class's own small getter (GetDinoIndex, GetFieldSizeX, GetTypeInfo, IsState): try that first.
  Round 861: +21 (StaticGetOrders / GetOrders of the unit classes, getters for emitters). `Notes\pending_r862.patch` holds edits to 14 .cpp files that
  were NOT built: apply them first (git apply), build, score, and drop what does not match. No header changes, so it is a short build.
  Next: run anticheat.py --rebuild; pending_r862.patch; other regalloc / sched near misses with an exported getter for the member; TArray::SetCapacity inlining (three widget InitialiseStatic, TInputDevice::Latch); TScheduler::CreateTask through
  TNodeTree; PGUIMenuTree list at +0x30; then FOR_OPUS.md from the top.

## Entries moved from CLAUDE.md on 2026-12-17
- **2026-12-16 (second mismatch session, all 19 binaries, rounds 832-836; about 1h20).** scoreall (NOT anti-cheat verified): 12,121 matched, 361 open, 277 compiler-limited, 7,673 not written (11,977 matched at round 832).
  The hard-rule violation (`/Op` in Src\SimJP\flags.txt) was removed in round 832: the file is `-Qsfalign-`. It cost 53 SimJP float matches, listed
  in NOT_MATCHING.md; do not work on them while the anti-cheat does not allow the flag.
  Rounds 833/834 were slowed or stopped by variant files that were far too large: see "Variant files stay small" above.
  Round 835 (full) +144 matches, 9 regressions; round 836 (2 files) recovered all 9. Groups fixed: PGUICore `Val_*_property` (one `return a && b`
  expression), virtual slot order of AUnit / AUnitBuilding / AAnimationSystem, managed pointer and string copy code, InitialiseStatic accessor tables.
  Deferred by the user: 13 TMath / TRandom functions that look like original assembly, and `-Op` (DEFERRED_DECISIONS.md).
  Next: anticheat.py --rebuild; the remaining InitialiseStatic bodies (AVisitorInterface, ACommonBuildingComponent); DeinitialiseStatic (PGUICore)
  and InsertTail, with small shape tests only (VarX2 InsertTail T0-T7 and DeleteAll D0-D8 in round 835: none exact).

- **2026-12-16 (mismatch session, all 19 binaries, rounds 826-831; session 1h30).** scoreall (NOT anti-cheat verified): 12,030 matched, 456 open, 250 compiler-limited, 7,696 not written over the 19 binaries (SimJP.exe 7,025 matched, 147 open, 46 limited, 4 need a human, 6,442 not written).
  **SimJP.exe is compiled with `-Op`** (the flag was removed again in round 832: not allowed by the anti-cheat); the 18 DLLs are not. Every unwritten SimJP function with
  floats depends on it, and older SimJP entries in COMPILER_LIMITED.md filed for fp / stack deserve their one re-check. Evidence and the other
  compiler findings: MATCHING_NOTES.md, "Session 2026-12-16 (mismatch session)".
  513 functions changed to matched and none that matched before the session stopped matching. Groups fixed: CreateObject / CreateObjectInPlace (declared ctor, real size, _CONCRETE macro), callers that inlined a callee the original calls
  (about 60 `<File>Calls.cpp` files: the TU-split rule), AParam::GetFloat / GetInt32 callers (-Op plus a local for the object), TPString accessor
  shapes, the AActiveUnit `if (m_pAnimatableObject) {...} return AParam(false);` family.
  AActiveUnit.h: the new virtual functions of AVisibleUnit and AActiveUnit now follow the exported vtable (slots 108-165).
  Walled (NOT_MATCHING.md): the TArray iterator DeinitialiseStatic family in PGUICore, InsertTail (two addresses computed before the first store),
  TMath::CeilToInt / FloorToInt (the original looks like hand-written fist code).
  Next: anticheat.py --rebuild; AMission / AActiveUnit script functions still open; then unwritten SimJP float functions, now that the flag is known;
  AAnimationSystem.h needs the exported slot order (UpdateAllBones is slot 46) before AAnimatableObject::UpdateAllBones can match.

## Entries moved from CLAUDE.md on 2026-12-16
- **2026-12-16 (SimJP.exe, rounds 801-823; session 3h).** scoreall (NOT anti-cheat verified): SimJP.exe 6,592 matched,
  583 open, 47 compiler-limited, 6,442 not written (6,377 matched at round 800). The anti-cheat run before the session reported 10,256
  verified (50.2%), 1,352 mismatches, 0 rule violations. Big win (round 812, +94): many classes used TOSHI_DEFINE_CLASS_FUNCTIONS (stub CreateObject
  returning 0) while the original allocates; TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE matches whenever the class ctor is matched (50 classes). Other
  wins: null-check ternary `return p == 0 ? 0 : p->GetUnit();` with AUnitProxy::GetUnit inline+dllexport in AUnit.h; nested ternaries, swapped
  if/else, switch forms (AParkManager); layout fixes (ICC does not reuse base tail padding, so a derived member after an odd-size base starts at the
  next 4-byte offset: AVisBalloonComponent m_unk84, AUnitBehaviour m_unk38, ASteerKinematicsBuilding; sizeof(AParams) is 0xC); ctors for ALureDrive,
  AFreeCamera, AMiniGameFollowCamera; AGameDialog and AVisComponent virtual slot order fixed from Notes\classes.csv (rounds 816-817); ABuildingExit stub removed from AUnitBuilding.h.
  Lessons: (1) re-stage every header/source from the PC right before editing and keep CRLF - stale uploads copies broke rounds 804/808. (2) device_commit_files takes
  at most 50 files per call; commit request.txt last, alone. (3) CreateObject/ctor calls through 0xd8cec0 (SafeDisc stub) are no longer a wall: symcheck now counts them as unverified and they match (AUnitNNPerception, AAnimationSystem, ADriveSystem, AAwardTrophyEffect ctors). A ctor defined inline in the class (`__declspec(dllexport) X() {}`) is needed when the original CreateObject inlines it (AResearchBuildUnitEffect, AAwardTrophyEffect). (4) AMissionController::IsMission* flag tests (10 functions) are at budget: orig has `xor eax,eax` before the first test and separate return paths.
  Late wins: AUnitFood (base AActiveUnit, m_unk190[0x80] gap), AUnitRoadBuilding (base AUnitBuilding), AVisitorInterface::SetHasUmbrella (if(!x) first), AMiniGameState::GetScreenBBox (`unit == 0 ? 0 :`), AUnit::SetPosition/SetFacing/SetTargetPoint/RoadPointInvalidated via inline ASteer forwarders. Tried without effect: float locals in AActiveUnit script functions (stack 8 vs 16), TPString::GetCString null-check order (reverted). Open: ~26 InitialiseStatic accessor-table registrations (AAccessorTable::Initialise(0) + new AAccessor + AddAccessor; no source yet), ~165 classes with unwritten ctors (headers often have wrong bases: AUnitFood, AInteriorNetworkData, AParkEventUnit),
  ADebugCamera ctor shrink-wrap 1/2, ASafariSteer::MaxTurnRate 2/2, stub class clashes ARootTask.h (AGameController) and AVisBalloonComponent.h (AWeatherManager).
  Next: run anticheat.py --rebuild; write one InitialiseStatic accessor-table class as the model; fix header bases for the small-ctor classes; continue small SimJP functions.

## Entries moved from CLAUDE.md on 2026-12-16
- **2026-12-15 (SimJP.exe + small DLL fixes, rounds 785-800; session 1h50).** scoreall (NOT anti-cheat verified): SimJP.exe 6,376 matched,
  791 open, 32 compiler-limited, 6,465 not written (6,341 matched at round 788). The anti-cheat run at the start of the session reported
  10,203 verified (49.9%), 1,351 mismatches, 0 rule violations; cloud rounds 780-784 had built all 19 binaries. Work: constructors with declared
  members (AServoMotor, AServiceTarget, ADialogField, ABuildingAnimation, AResearchEffect/FeatureEffect, AAxon, ASecurityManager, ANeuralNet(File),
  AUnitNNManager, AParser, APhotoAnalyser(Component), APrimSphere/Capsule, AScriptMoveManager, AFossilHuntRegion, AAnimationState, ATreeDistribution,
  APathfindingNetwork, ALinkedAnimation, ALODRoadSteer, ASoma, ATriggerManager, ADriveGroup, AUnitFactory, AUnitTimers, AUnitTimer copy ctor, AResearchDiseaseFoundRequirement, APrimSphere/Capsule copy ctors, AUnitBuilding::IsPerfectHealth), AVisFoodData FoodType stride 0x14 (5 matches), ATerrainSelection
  overloads, AUnitBuilding::GetFirstRoadPoint, Camera/DirectTransition ctors, TTerrain/TGrassShaderHAL setters. Round 800 (last, scored): the five TTerrainShaderD3D ctors DIFF at +5 (original calls a local base ctor); AUnitBuilding::GetHealthRatio regalloc 1/2.
  Lessons: (1) a round-789 experiment on AParam::GetFloat (to fix the 12 AActiveUnit [stack] DIFFs) regressed GetFloat and made verdict.py file 12
  functions as compiler-limited; reverted - do not touch AParam.h without regress.py. (2) Re-stage every header/source from the PC right before
  editing: /mnt/user-data/uploads copies go stale and broke AUnitVehicle (round 787). (3) A TObject-derived class whose ctor is defined out of line
  in a .cpp is called from the derived CreateObject, but when the original inlines the ctor (AResearchEffect/FeatureEffect) define it inline with
  __declspec(dllexport) in the header. (4) SetLightColours must be declared in both TTerrainShaderHAL and TWaterShaderHAL. (5) Immediate-0 stores in an original ctor mean a float member (0.0f); a derived copy ctor needs the base copy ctor inline in the header with __declspec(dllexport) (APrim); ctors added to a Toshi-namespace .cpp must be inside namespace Toshi (round 799 compile error); a PC file missing from outputs (AUnitTimerConstructor.cpp) can already define the ctor - list the PC folder first. (6) Original ctors that
  call 0xd8cec0 instead of the TObject import (AUnitNNPerception, AResearchBuildUnitEffect, ANeuralNetInterface, AAnimationRepos) CAN match
  (correction 2026-12-15): 0xd8cec0 is SafeDisc's stub, and symcheck now counts such a call as an unverified reference, not a wrong
  target (Tools\CHANGES.md, safedisc_stub). Write the call to the import as usual; only the bytes must match.
  Open: AUnitNNPerception ctor (0xd8cec0: retry, see (6)), ADoorAnimation/ALiftAnimation/ASeparateAnimation ctors (bitfield, ANamedAnimation), the 12 AActiveUnit
  AParam::GetFloat [stack] functions, PGUICore DeinitialiseStatic (22, iterator regalloc), AUnitVehicle DriveControlOrder forwarders (need base-class slot order).
  Next: AActiveUnit/AMission script accessors with new members, ctors with TNodeList/TList members (AAwardItem, ASafariNetworkManager, ALocatorSet,
  ADinoList), the TTerrainShaderD3D base-ctor DIFFs (FOR_OPUS), then run the anti-cheat.

## Entries moved from CLAUDE.md on 2026-12-16
- **2026-12-15 (all 19 binaries, round 784; a cloud session, files handed over as patches).** scoreall (NOT anti-cheat verified):
  69 new matches in round 784 (SimJPTerrain 17, TGuiInterface 15, SimJP 13, TTerrainInterface 7, PGUIRenderer 4, TKernelInterface 4
  (TMalloc.cpp compiles again), TSpriteShaderD3D 3, PGUICore 1, Units 1, and 1 each in TLineShaderD3D, TSkinShaderD3D, TSysShaderD3D,
  TTerrainShaderD3D) of 128 new functions written. Tracker after round 784: 11,275 matched, 1,158 open, 214 compiler-limited, 7,785 not
  written (SimJP.exe 6,366 matched; the 18 DLLs 4,909). regress.py: 1 regression, still ATurretComponent::CanSetControlTurretState: the
  round 784 reshape of CanControlGun did not fix it, and verdict.py filed it as compiler-limited. It matched while CanControlGun was not
  defined in the file; the caller's registers follow the callee's body, so it should come back once CanControlGun itself matches (its
  wall: branch, the original falls through to return true). Most new DIFFs are regalloc on first attempt: the 22 PGUICore
  DeinitialiseStatic bodies push ebx where the original pushes edi (one shape for all 22), APerlinNoise noise1/2/3 are x87 [fp],
  TTerrainInterface light-colour setters and SafeGetHeight* push a different callee-saved register. ACamera::dtor calls the imported
  TObject dtor where the original calls TTask's: ACamera's base class is wrong. Not tried yet (user ended the session after scoring).
  Next: CanControlGun, then the PGUICore DeinitialiseStatic shape (fix once, apply to all 22), then the [branch] DIFFs.

## Entries moved from CLAUDE.md on 2026-12-14
- **2026-12-13 (SimJP.exe, rounds 709-739).** scoreall (NOT anti-cheat verified): SimJP.exe 5,533 matched, 804 open, 25 compiler-limited,
  7,302 not written (5,239 matched at round 708). Sources: script accessors, getters/setters, small forwarders, handlers. Two build errors were
  introduced and fixed: round 731 (duplicate AAnimationRef, fixed in 732 with AAnimationRef.h) and round 737 (TQList<ATreeNode> member in
  AUnitBuilding needs the complete node type; reverted in 738, so AUnitBuilding::GetTreeList stays unwritten). Round 709 had overwritten
  Src\include\TInputInterface.h with a stub; restored in round 710. Parked functions: FOR_OPUS.md and PERMUTER_TARGETS.txt.
  Header clash to resolve: ARootTask.h declares a stub `class AGameController` that duplicates AGameController.h (blocks
  AGameController::GetParticleSystem). Next: run `anticheat.py` with --rebuild (the 2026-12-12 report did not re-verify TInputDXInterface /
  TInputInterface), then continue small SimJP functions.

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

## Entries moved from CLAUDE.md on 2026-12-15
- **2026-12-14 (SimJP.exe, rounds 780-782; a cloud session with no access to the PC, files handed over as patches).** scoreall (NOT anti-cheat
  verified): SimJP.exe tracker 6,260 matched after round 779 -> 6,346 after round 782 (+117 in 780, +69 in 781, +86 in 782; regress.py: no
  regressions). Round 782 broke the compile of AMiniHuntingState.cpp and AStateClasses.cpp (a TArray<ProxUnit> member with an incomplete
  ProxUnit, added for AMiniGameState::GetProxList); round782-fix.patch takes it out again, so both files are as in round 781.
  Lessons: the access level is part of the decorated name (UAE public, MAE protected; about 22 On* overrides were declared protected and
  never scored); AUnitHelicopter is 0x104 bytes (its CreateObject allocates that), which moved every AUnitHelicopterCommon member.
  Shared headers changed without regress.py --who (AUnitHelicopter.h, AVisitorInterface.h, AAttachmentObject.h, ARootTask.h, ARenderer.h,
  AParkEventSystem.h, ASoundManager.h and others): run the anti-cheat with --rebuild. Open from round 782: the AMissionController IsMission*
  family (source wall), AWeatherManager::GetSeason, ARoadIntersection::GetBuilding (branch order).
  Next: the open DIFFs above, then more small SimJP functions.
- **2026-12-13 evening (SimJP.exe, rounds 756-779).** scoreall (NOT anti-cheat verified): SimJP.exe 5,899 matched at round 754 -> 6,136 at round 779 (810 open, 28 compiler-limited, 6,690 not written).
  Sources: save/load functions (member names taken from the save labels), inline default-value getters in ASaveData.h.
  Shared headers changed without regress.py (ASaveData.h, AUnit.h, AUnitManager.h, ADrive.h, ARegisteredClasses.h and others):
  run the anti-cheat with --rebuild. AUnitVehicle and AUnitHelicopter now derive from AUnitStaff (their saves call it).
  Two wrong compiler-limited entries (ADinosaurDriveSystem / AHumanDriveSystem::CreateObject, caused by a header edit in
  round 771) were removed by hand from COMPILER_LIMITED.md, attempts.csv and the tracker; both match since round 772.
  Next: more save/load functions (many classes have headers on the PC that need only Serialise/Deserialise declared),
  then the HUD SetHudVisibility cluster (needs the common base class; FOR_OPUS.md).
- **2026-12-13 afternoon (SimJP.exe, rounds 740-755; ended on the usage limit).** scoreall (NOT anti-cheat verified):
  SimJP.exe 5,533 matched at round 739 -> 5,899 at round 754.

## Entries moved from CLAUDE.md on 2026-12-15
- **2026-12-15 (all 19 binaries, round 783; a cloud session, files handed over as patches).** scoreall (NOT anti-cheat verified):
  376 new matches in round 783 (SimJPTerrain 131, TTerrainInterface 112, PGUICore 74, TTerrainShaderD3D 26, TGuiInterface 16, SimJP 8,
  PPropertyParser 5, TKernelInterface 4). Tracker after round 783: 11,206 matched, 1,095 open, 213 compiler-limited, 7,918 not written
  (SimJP.exe 6,353 matched; the 18 DLLs 4,853). regress.py: 1 regression, ATurretComponent::CanSetControlTurretState (ICC inlined
  CanControlGun; fixed in round 784). Compile failure: TKernelInterface TMalloc.cpp (TMemory ambiguous between TMemory.h and
  TKernelMemory.h; fixed in round 784). ACamera.h had 66 vtable slots, retail 61 (GetAimCursorInScreenCoords is slot 57, SetFacing first
  appears in AFreeCamera); fixed in round 784. Every round now covers all game files at once (user's rule, 2026-12-15).
  Next: score round 784 (TTerrainShaderD3D HAL classes need their real TTerrainMesh/TTerrainShader bases before their ctors can match).

## Current state as of round 998 scored (moved 2026-12-29)
- **2026-12-26/28 cloud session (rounds 996-999).** Two counts, do not mix them: scoreall's all-files total after round 998 is 17,111
  matched (NOT anti-cheat verified; 17,091 after 997); the tracker counts template copies once. All files compiled in round 998.
  SimJP.exe 11,037 (767 open, 400 limited, 1,439 not written). All files: 1,062 open, 678 limited, 38 need a human, 1,576 not written.
  Last anti-cheat run (VERIFIED_PROGRESS.md, 2026-12-25 23:24): 17,063 verified (readable 16,634 + partial 429), 0 hard-rule violations.
  Round 998: the 17 AVisFoodData.cpp matches came back, 3 new (AVisData::Initialise, InitialiseNames, AFoodDispComp::Initialise),
  0 lost. New functions 0 of 7 at the first try (GetShadow, both IsSafeToLevel...RegionUI, AddAnimationFull, GetEulerXYZ,
  SetTerrainScatteringConstants, AVisFoodData::Initialise); 3 filed limited (IsMatchCheatCode, GetNextType1PointInRegion, LoadAttachmentDataSection).
  User (2026-12-28): write all remaining workable functions; when only -Op/deferred functions, open mismatches and compiler-limited
  ones are left, stage 1 ends and stage 2 (the Mismatch stage) begins. Round 999 (in progress): the AFossilHuntDialog and
  ALoadSaveState(Win) clusters; the 93 blocked SimJP functions are in progress as layouts and helpers are worked out.
  Before sending a round: Tools/layoutcheck.py, Tools/precheck.py, and no repeated for-loop variable in one scope (ICC 5 for-scope).
  A full rebuild takes 17 minutes 22 seconds, so every round must be as big as the workable pool allows.
  Details: Notes\HISTORY.md; findings: Notes\MATCHING_NOTES.md, session 2026-12-27.
