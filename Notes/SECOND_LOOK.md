# Compiler-limited functions that deserve a second look

Written by Tools/mismatch.py recheck; do not edit, run it again after an anti-cheat run. Advice only: nothing is
reopened by this list. Budgets and COMPILER_LIMITED.md stay as they are until the user decides (CLAUDE.md).

- 522 functions filed as compiler-limited were compared with the last build.
- **40** call other functions than the original (section 1).
- **160** have a check, a calculation or a jump condition that the other side does not have (section 2).
  In sections 1 and 2 the source is the first suspect, not the compiler.
- 103 differ in copies, register saves or block order (section 3): that can be the source or the compiler.
- 123 differ only in registers, order or encoding (section 4): the likeliest real compiler limits.
- 95 are on hold (-Op signs, or listed in DEFERRED_DECISIONS.md / NOT_MATCHING.md): not listed.
- 0 match in the last build; 1 have no listing in it.

Structure = instructions that differ when all registers have one name.

## 1. Other calls (40 functions, 37 causes)

Look at the callee first: is it inline in the original, or did ours inline it? One change can fix a whole cause.

**2 x** only the original: tfree

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TSkinMesh::dtor` | TRenderInterface 0x180d0 | 94 | 5 | calls | regalloc | TRenderInterface.TDImp.txt |
| `TTerrainSection::dtor` | TTerrainInterface 0x6f00 | 220 | 50 | calls | regalloc | TTerrainInterface.TTerrainSection.txt |

**2 x** only ours: APerlinNoise::GetSectionTexture

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `APerlinNoise::GetCurSectionTextureValue` | SimJPTerrain 0x28e0 | 152 | 7 | calls | regalloc | SimJPTerrain.APerlinNoise.txt |
| `APerlinNoise::GetCurSectionTextureValue` | SimJPTerrain 0x2980 | 333 | 37 | calls | regalloc | SimJPTerrain.APerlinNoise.txt |

**2 x** only ours: TKeyFrame::dtor

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TSequence::DeleteData` | TRenderInterface 0x13ab0 | 189 | 10 | calls | shrink-wrap | TRenderInterface.TDBaseCalls.txt |
| `TSequence::dtor` | TRenderInterface 0x13be0 | 169 | 10 | calls | shrink-wrap | TRenderInterface.TDBaseCalls2.txt |

**1 x** only the original: TVector3::VEC_NEGY

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ASoundManager::ctor` | SimJP 0x28dd50 | 227 | 1 | calls | regalloc | SimJP.ASoundManagerSamples.txt |

**1 x** only the original: tfree | only ours: TKeyFrame::vector-deleting-dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TKeySequence::dtor` | TRenderInterface 0x13d30 | 89 | 2 | calls | regalloc | TRenderInterface.TDBase.txt |

**1 x** only the original: tfree | only ours: TBone::vector-deleting-dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TSkeleton::dtor` | TRenderInterface 0x17f20 | 89 | 2 | calls | regalloc | TRenderInterface.TDImp.txt |

**1 x** only the original: FUN_100057b0, FUN_10005820, FUN_10005900 | only ours: TLString::dtor, ?SetCapacity@?$TArray@VPPropertyValue@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `PPropertyReader::GetValue` | PPropertyParser 0x4e00 | 1590 | 3 | calls | regalloc | PPropertyParser.PPropertyReader.txt |

**1 x** only the original: TPCString::ms_sEmpty

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `PPropertyWriter::PutPropertyName` | PPropertyParser 0x8220 | 172 | 3 | calls | regalloc | PPropertyParser.PPropertyWriterCalls.txt |

**1 x** only the original: TGenericListener::Disconnect

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AVisRideComponent::ConfirmUnitPurchase` | SimJP 0xfbdd0 | 177 | 4 | calls | regalloc | SimJP.AVisRideComponentDialogs.txt |

**1 x** only the original: TFreeList::Delete, TLocalisedString::dtor | only ours: TLocalisedString::vector-deleting-dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TLocalisedString::Delete` | TKernelInterface 0x17970 | 29 | 7 | calls | regalloc | TKernelInterface.TLocalisedStringDelete.txt |

**1 x** only ours: ARANode::dtor

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ARandomAnimations::dtor` | SimJP 0x25a210 | 212 | 8 | calls | regalloc | SimJP.ARandomAnimationsList.txt |

**1 x** only the original: TMemory::Free, TMemory::GetMemManager | only ours: operator delete (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TMemory::dtor` | TKernelInterface 0x1ec30 | 177 | 10 | calls | regalloc | TKernelInterface.TMemory.txt |

**1 x** only the original: AMissionFSMState::Update

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AMissionFSMState::Update` | SimJP 0x2a6450 | 115 | 11 | calls | regalloc | SimJP.AMissionFSM.txt |

**1 x** only the original: FUN_005175c0, FUN_00517600, FUN_00517870 | only ours: ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@2@@Z (no known address), TPCString::dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AInputMap::FindDoodad` | SimJP 0x116f60 | 102 | 12 | calls | shrink-wrap | SimJP.AInputMapLookup.txt |

**1 x** only the original: TPooledCString::Delete | only ours: TPCString::dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `Font::dtor` | PGUIRenderer 0x5b10 | 34 | 13 | calls | regalloc | PGUIRenderer.PGUITRFontFactory.txt |

**1 x** only the original: FUN_00482b50, FUN_00482c30 | only ours: ASaveData::GetValue, TLString::dtor (no known address), TPCString::dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ASaveData::GetValue` | SimJP 0x7fd20 | 369 | 14 | calls | regalloc | SimJP.ASaveDataStrings.txt |

**1 x** only the original: PPropertyValue::Assign | only ours: PPropertyValue::ctor, PPropertyValue::operator=

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `PPropertyValueArray::ctor` | PPropertyParser 0x6f20 | 186 | 16 | calls | regalloc | PPropertyParser.PPropertyValueCalls.txt |

**1 x** only ours: TMaterialLibraryManager::GetMaterial, TRenderInterface::s_Interface

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TDImpMaterial::FileRead` | TRenderInterface 0x16fa0 | 582 | 17 | calls | branch | TRenderInterface.TDImp.txt |

**1 x** only the original: FUN_00674130 | only ours: TLocalisedString::Delete

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AGUIInputContext::UpdateStatusDisplay` | SimJP 0x273c80 | 207 | 21 | calls | regalloc | SimJP.AGUIInputContext.txt |

**1 x** only ours: AType1Trees::dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ATreeDistribution::SwapType1Tree` | SimJP 0x1d89a0 | 171 | 22 | calls | regalloc | SimJP.ATreeDistributionSquares.txt |

**1 x** only the original: FUN_00660be0, FUN_00660c10, TCString::dtor, TWString::dtor | only ours: TCString::vector-deleting-dtor (no known address), TLString::dtor (no known address), TPCString::dtor (no known address), TWString::vector-deleting-dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AParam::Clear` | SimJP 0x25ff20 | 170 | 22 | calls | shrink-wrap | SimJP.AParam.txt |

**1 x** only the original: TTerrainDecalSection::Invalidate

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TTerrainDecalSection::dtor` | TTerrainInterface 0x2950 | 154 | 23 | calls | regalloc | TTerrainInterface.THeightField.txt |

**1 x** only the original: ARoadIntersection::dtor

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ARoadPoint::RemoveIntersectionIfNotNeeded` | SimJP 0x21aac0 | 82 | 25 | calls | shrink-wrap | SimJP.ARoadPointAddons.txt |

**1 x** only the original: FUN_00465e70

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ACheatActivator::TriggerCheatPopup` | SimJP 0x65480 | 228 | 26 | calls | regalloc | SimJP.ACheatActivatorInput.txt |

**1 x** only the original: FUN_005aa690, FUN_005aa6d0 | only ours: TLocalisedString::Delete

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AHeadOfficePerformanceData::GetCurrentMessage` | SimJP 0x1aa280 | 66 | 30 | calls | sched | SimJP.AHeadOfficePerformanceData.txt |

**1 x** only the original: AKinematicsObstructionArray::dtor, AUnitBuilding::dtor, tfree | only ours: AVisibleUnit::dtor, AKinematicsObstructionArray::vector-deleting-dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AUnitRoadBuilding::dtor` | SimJP 0xd4010 | 49 | 39 | calls | regalloc | SimJP.AUnitRoadBuildingDestructor.txt |

**1 x** only the original: FUN_00482c30 | only ours: ASaveData::PutValue, TPCString::dtor (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ASaveData::PutValue` | SimJP 0x80e00 | 491 | 45 | calls | regalloc | SimJP.ASaveDataStrings.txt |

**1 x** only the original: TDImpMaterial::dtor, TSkeleton::dtor, TSkinMesh::dtor | only ours: TBone::dtor, TDImpMaterial::DeleteResources, TSkeleton::DeleteResources, TSkinMesh::DeleteResources, TSubMesh::DeleteResources

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TDImp::dtor` | TRenderInterface 0x142f0 | 342 | 57 | calls | shrink-wrap | TRenderInterface.TDImp.txt |

**1 x** only the original: ?GetDeviceByIndex@ | only ours: TObject::IsA

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TInputDXInterface::EnumerateDeviceCallback` | TInputDXInterface 0x3890 | 688 | 62 | calls | regalloc | TInputDXInterface.TInputDXInterface.txt |

**1 x** only the original: FUN_10018630, TKeySequence::dtor | only ours: TKeyFrame::dtor, TKeySequence::DeleteData, ?Append@?$TNodeList@VTKeySequence@TDBase@Toshi@@@Toshi@@QAEXAAV12@@Z (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TDImp::ReorderAllKeySeqs` | TRenderInterface 0x15730 | 793 | 63 | calls | branch | TRenderInterface.TDImp.txt |

**1 x** only the original: tfree | only ours: ?SetCapacity@?$TArray@PAVTGUIWidget@Toshi@@@Toshi@@QAEXH@Z (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TGUIScreen::ctor` | TGuiInterface 0x13510 | 667 | 96 | calls | regalloc | TGuiInterface.TGUIScreen.txt |

**1 x** only the original: tfree, tmalloc | only ours: ?SetCapacity@?$TArray@H@Toshi@@QAEXH@Z (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TInputDevice::Latch` | TInputInterface 0x12a0 | 423 | 98 | calls | shrink-wrap | TInputInterface.TInputDevice.txt |

**1 x** only ours: TMatrix44::Set

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TRenderInterface::ctor` | TRenderInterface 0xab70 | 690 | 105 | calls | regalloc | TRenderInterface.TRenderInterface.txt |

**1 x** only the original: FUN_100121b0, FUN_100153f0, FUN_100154d0, tfree | only ours: ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TGUIWindow::InitialiseStatic` | TGuiInterface 0x21660 | 3228 | 332 | calls | regalloc | TGuiInterface.TGUIWindowCalls.txt |

**1 x** only the original: FUN_100057e0, FUN_10005820, tfree, tmalloc | only ours: ?SetCapacity@?$TArray@H@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), TPCString::operator= (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `PPropertyReader::LoadProperty` | PPropertyParser 0x3b00 | 2529 | 390 | calls | stack | PPropertyParser.PPropertyReaderCalls2.txt |

**1 x** only the original: FUN_100153f0, FUN_100154d0, FUN_10019e50, FUN_10019ea0, FUN_10019fe0, tfree | only ours: ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXH@Z (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TGUIStyle::InitialiseStatic` | TGuiInterface 0x15da0 | 4316 | 904 | calls | stack | TGuiInterface.TGUIStyle.txt |

**1 x** only the original: FUN_100121b0, FUN_10019e50, FUN_10019ea0, FUN_10019fe0, FUN_10021170, FUN_100212d0, FUN_10021350 | only ours: TGUIWidgetInfo::SetConcrete, TGUIWidgetInfo::SetProperties, TGUIWidgetInfo::SetWidgetLabel, ?Add@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAEXABQAVTGUIPropertySpec@2@@Z (no known address), ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address)

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `TGUIWidget::InitialiseStatic` | TGuiInterface 0x1b510 | 5213 | 996 | calls | stack | TGuiInterface.TGUIWidget.txt |

## 2. Same calls, other logic (160)

Closest first.

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `AFreeCamera::InputRotateUp` | SimJP 0x1148d0 | 26 | 1 | fp | fp | SimJP.AFreeCamera.txt |
| `AFreeCamera::InputRotateRight` | SimJP 0x1148f0 | 26 | 1 | fp | fp | SimJP.AFreeCamera.txt |
| `AUnitBuilding::FillAccessorCollection` | SimJP 0xc5830 | 74 | 1 | branch | regalloc | SimJP.AUnitBuildingParts.txt |
| `AAxon::SetWeight` | SimJP 0x264890 | 22 | 2 | branch | branch | SimJP.AAxon.txt |
| `ATurretComponent::CanFireGun` | SimJP 0x1090b0 | 38 | 2 | branch | branch | SimJP.ATurretComponent.txt |
| `TMemFile::Read` | TKernelInterface 0x1d610 | 63 | 2 | source | regalloc | TKernelInterface.TKernelFiles.txt |
| `ADriveManager::ctor` | SimJP 0x90130 | 68 | 2 | fp | regalloc | SimJP.ADriveManagerSystem.txt |
| `ASaveData::GetValue` | SimJP 0x7f6d0 | 97 | 2 | branch | branch | SimJP.ASaveData.txt |
| `TRenderInterface::DeleteResourceAtomic` | TRenderInterface 0xc120 | 107 | 2 | source | branch | TRenderInterface.TRenderInterfaceCalls.txt |
| `AEnclosureAnalyser::Deserialise` | SimJP 0x26c590 | 303 | 2 | source | regalloc | SimJP.AEnclosureAnalyserPerception.txt |
| `ASaveData::PutValue` | SimJP 0x80ff0 | 488 | 2 | source | branch | SimJP.ASaveDataArrays.txt |
| `ASaveData::PutValue` | SimJP 0x811e0 | 488 | 2 | source | branch | SimJP.ASaveDataArrays.txt |
| `ASaveData::PutValue` | SimJP 0x813d0 | 488 | 2 | source | branch | SimJP.ASaveDataArrays.txt |
| `ASaveData::PutValue` | SimJP 0x815c0 | 500 | 2 | source | branch | SimJP.ASaveDataArrays.txt |
| `AFollowCamera::ConstMaxPitch` | SimJP 0x114320 | 27 | 3 | source | sched | SimJP.AFollowCamera.txt |
| `ACommonBuildingComponent::CanHaveNormalVisitors` | SimJP 0xee760 | 44 | 3 | source | regalloc | SimJP.ACommonBuildingComponent.txt |
| `AGeomRayIntersectResult::Set` | SimJP 0x24c9c0 | 44 | 3 | fp | regalloc | SimJP.AGeomRayIntersectResult.txt |
| `TAtmosphere::SetAtmHGg` | TRenderInterface 0x186f0 | 62 | 3 | fp | fp | TRenderInterface.TEnvironment.txt |
| `ACommonBuildingComponent::CanHaveScaredVisitors` | SimJP 0xee720 | 62 | 3 | source | regalloc | SimJP.ACommonBuildingComponent.txt |
| `AParkInfo::NewVisitorArrival` | SimJP 0x1ca140 | 135 | 3 | fp | fp | SimJP.AParkInfoArrivals.txt |
| `ACorporateInfo::GetCurrentCEO` | SimJP 0x1c5b20 | 26 | 4 | source | sched | SimJP.ACorporateInfo.txt |
| `AAutoLoadingData::FindVariableType` | SimJP 0xebf20 | 32 | 4 | branch | regalloc | SimJP.AAutoLoadingData.txt |
| `TProfilerStarter::ctor` | TKernelInterface 0x22460 | 72 | 4 | source | regalloc | TKernelInterface.TProfiler.txt |
| `AUIDMap::Retrieve` | SimJP 0x98f80 | 119 | 4 | source | regalloc | SimJP.AUIDMapBuckets.txt |
| `TWString::FindReverse` | TKernelInterface 0x28a00 | 171 | 4 | branch | regalloc | TKernelInterface.TCString.txt |
| `ALoadTimeProfiler::ProfileBegin` | SimJP 0x72ef0 | 226 | 4 | source | regalloc | SimJP.ALoadTimeProfiler.txt |
| `ASaveData::PutValue` | SimJP 0x80a00 | 449 | 4 | source | regalloc | SimJP.ASaveDataArrays.txt |
| `ASaveData::PutValue` | SimJP 0x817c0 | 510 | 4 | source | branch | SimJP.ASaveDataArrays.txt |
| `AWeatherHudElement::SetHudVisibility` | SimJP 0x1ba250 | 50 | 5 | source | regalloc | SimJP.AWeatherHudElementMisc.txt |
| `AUnitDinosaur::IsCarnivore` | SimJP 0xcf030 | 54 | 5 | source | sched | SimJP.AUnitDinosaur.txt |
| `AInteriorAnimatingPath::UnitExitedPath` | SimJP 0x21fd60 | 90 | 5 | branch | regalloc | SimJP.AInteriorAnimatingPathUsers.txt |
| `TSun::SetBiasColour` | TRenderInterface 0x18d40 | 93 | 5 | source | regalloc | TRenderInterface.TEnvironment.txt |
| `AParams::SetNumParams` | SimJP 0x2609c0 | 140 | 5 | branch | branch | SimJP.AParam.txt |
| `ASimJPTerrain::IsGrass` | SimJPTerrain 0x18d40 | 214 | 5 | source | branch | SimJPTerrain.ASimJPTerrain.txt |
| `PProperties::GetRequiredProperty` | PPropertyParser 0x15f0 | 69 | 6 | branch | regalloc | PPropertyParser.PPropertiesCalls.txt |
| `TVector3::SetVectorProjection` | TKernelInterface 0x274e0 | 69 | 6 | fp | fp | TKernelInterface.TVector3Calls.txt |
| `AActiveUnit::SetInterpolation` | SimJP 0xb19c0 | 90 | 6 | branch | regalloc | SimJP.AActiveUnit.txt |
| `PProperties::GetRequiredProperty` | PPropertyParser 0x1520 | 96 | 6 | branch | branch | PPropertyParser.PPropertiesCalls.txt |
| `AAttachedTransform::Assign` | SimJP 0x256ff0 | 96 | 6 | branch | branch | SimJP.AAttachedTransform.txt |
| `AUnitBuilding::IsBuildingFull` | SimJP 0xc5210 | 98 | 6 | branch | regalloc | SimJP.AUnitBuildingInside.txt |
| `PProperties::GetRequiredProperty` | PPropertyParser 0x1580 | 101 | 6 | branch | branch | PPropertyParser.PPropertiesCalls.txt |
| `ACreatureSteer::Imp_Command_SetTargetPoint` | SimJP 0x23cc30 | 131 | 6 | branch | regalloc | SimJP.ACreatureSteerTargets.txt |
| `ASecurityCameraComponent::GetRandomLookAtTarget` | SimJP 0xf0ae0 | 218 | 6 | source | regalloc | SimJP.ASecurityCameraComponentTargets.txt |
| `ASaveData::PutValue` | SimJP 0x80bd0 | 553 | 6 | source | branch | SimJP.ASaveDataArrays.txt |
| `ALODRoadSteer::IsDecisionPoint` | SimJP 0x235180 | 65 | 7 | branch | regalloc | SimJP.ALODRoadSteerFollow.txt |
| `TGUIWidget::TransformDeviceToWidget` | TGuiInterface 0x1e3c0 | 80 | 7 | shrink-wrap | shrink-wrap | TGuiInterface.TGUIWidget.txt |
| `TGUIWidget::TransformWidgetToDevice` | TGuiInterface 0x1e410 | 80 | 7 | shrink-wrap | shrink-wrap | TGuiInterface.TGUIWidget.txt |
| `AMiniSafariState::OnAbandonMessage` | SimJP 0x156420 | 103 | 7 | source | regalloc | SimJP.AMiniSafariState.txt |
| `AParkInfo::UpdateFinancialQuarter` | SimJP 0x1ca0c0 | 126 | 7 | branch | branch | SimJP.AParkInfoVisitors.txt |
| `TAnimation::SetTime` | TRenderInterface 0x5360 | 148 | 7 | source | regalloc | TRenderInterface.TAnimation.txt |
| `AInputMap::IsInput` | SimJP 0x116bb0 | 167 | 7 | source | regalloc | SimJP.AInputMapLookup.txt |
| `TGUIElement::Assign` | TGuiInterface 0x27ea0 | 170 | 7 | branch | regalloc | TGuiInterface.TGUIElement.txt |
| `TMaterialLibrary::LoadMaterial` | TRenderInterface 0xd340 | 194 | 7 | branch | regalloc | TRenderInterface.TMaterialLibraryCalls.txt |
| `AGUIInputContext::SetContextCommand` | SimJP 0x273e20 | 240 | 7 | source | regalloc | SimJP.AGUIInputContext.txt |
| `AVisSafariComponent::SpawnDeadJeepInFrontOfDepot` | SimJP 0xfd240 | 263 | 7 | source | regalloc | SimJP.AVisSafariComponentSerialise.txt |
| `ARangerControllerList::IsBadWeather` | SimJP 0xe9f40 | 50 | 8 | shrink-wrap | shrink-wrap | SimJP.ARangerControllerList.txt |
| `ADriveVehicleState::ProcessCommand` | SimJP 0x136240 | 75 | 8 | branch | regalloc | SimJP.ADriveVehicleState.txt |
| `TSphere::ComparePlane` | TKernelInterface 0x25620 | 80 | 8 | branch | regalloc | TKernelInterface.TSphere.txt |
| `ASteerManager::IsPassable` | SimJP 0x95a50 | 101 | 8 | source | regalloc | SimJP.ASteerManagerPaths.txt |
| `TGUIDisplayContext::PushClip` | TGuiInterface 0xa100 | 125 | 8 | source | regalloc | TGuiInterface.TGUIDisplayContext.txt |
| `TMaterialLibrary::LoadTerrainMaterial` | TRenderInterface 0xd550 | 160 | 8 | branch | branch | TRenderInterface.TMaterialLibrary.txt |
| `TGUIStyle::IsCompatibleWith` | TGuiInterface 0x177d0 | 185 | 8 | branch | branch | TGuiInterface.TGUIStyleCalls.txt |
| `TMath::RayVsCircle2D` | TKernelInterface 0x19400 | 252 | 8 | fp | regalloc | TKernelInterface.TMath.txt |
| `PGUIListBox::dtor` | PGUICore 0x9cb0 | 295 | 8 | source | regalloc | PGUICore.PGUIListBox.txt |
| `PGUITableBox::dtor` | PGUICore 0x18e40 | 311 | 8 | source | regalloc | PGUICore.PGUITableBoxCalls.txt |
| `AGameDialog::Create` | SimJP 0x1743c0 | 435 | 8 | source | regalloc | SimJP.AGameDialogFields.txt |
| `ADNAModificationDialog::IsValidDinoType` | SimJP 0x1717f0 | 80 | 9 | shrink-wrap | shrink-wrap | SimJP.ADialogClasses.txt |
| `ASimJPHeightFieldGeneration::IsBuildableArea` | SimJPTerrain 0xbcc0 | 143 | 9 | source | regalloc | SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| `TRenderInterface::FindResource` | TRenderInterface 0xbb70 | 182 | 9 | source | branch | TRenderInterface.TRenderInterface.txt |
| `ACreatureSteer::HardAvoidObject` | SimJP 0x23a2e0 | 217 | 9 | source | regalloc | SimJP.ACreatureSteerCommand.txt |
| `ASimJPHeightFieldGeneration::AveragePoint` | SimJPTerrain 0xdd00 | 243 | 9 | source | regalloc | SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| `TMath::RayVsCircle3D` | TKernelInterface 0x19500 | 259 | 9 | source | regalloc | TKernelInterface.TMath.txt |
| `AMiniSafariState::UpdateShootStateContextButtons` | SimJP 0x154de0 | 55 | 10 | source | regalloc | SimJP.AMiniSafariStateClear.txt |
| `ACameraManager::SetMRUCamera` | SimJP 0x10ccd0 | 120 | 10 | source | regalloc | SimJP.ACameraManager.txt |
| `AMission::IsCurrentResearch` | SimJP 0x29a500 | 152 | 10 | source | regalloc | SimJP.AMission.txt |
| `TSun::SetTheta` | TRenderInterface 0x18b60 | 191 | 10 | source | regalloc | TRenderInterface.TEnvironment.txt |
| `TMath::LineVsLine2D` | TKernelInterface 0x1a090 | 213 | 10 | source | sched | TKernelInterface.TMath.txt |
| `ANeuralNetFile::CreateNetFile` | SimJP 0x265df0 | 220 | 10 | source | regalloc | SimJP.ANeuralNetFileCreate.txt |
| `?SetCapacity@?$TArray@VItem@TResourceNameMap@Toshi@@@Toshi@@QAEXH@Z` | TRenderInterface 0x131b0 | 421 | 10 | shrink-wrap | shrink-wrap | TRenderInterface.TResourceNameMap.txt |
| `ATurretControlState::ProcessCommand` | SimJP 0x168270 | 43 | 11 | source | regalloc | SimJP.AStateClasses.txt |
| `AMission::HasMissionTimerElapsed` | SimJP 0x296960 | 59 | 11 | shrink-wrap | regalloc | SimJP.AMission.txt |
| `AGatePlacementState::CanPlace` | SimJP 0x13b890 | 121 | 11 | branch | regalloc | SimJP.AGatePlacementStateMisc.txt |
| `TKeyframeLibrary::Create` | TRenderInterface 0x55e0 | 170 | 11 | source | regalloc | TRenderInterface.TAnimationCalls.txt |
| `AFoodDispComp::StartReleaseFood` | SimJP 0x1032d0 | 174 | 11 | branch | regalloc | SimJP.AFoodDispCompRelease.txt |
| `TISOFile::ReadUnbuffered` | TKernelInterface 0x13fe0 | 180 | 11 | source | branch | TKernelInterface.TKernelFiles.txt |
| `TSkeletonInstance::GetBoneTransformCurrent` | TRenderInterface 0x5230 | 190 | 11 | branch | regalloc | TRenderInterface.TAnimation.txt |
| `ADinopediaSpeciesListDialog::OnRowChange` | SimJP 0x1a4650 | 227 | 11 | source | sched | SimJP.ADinopediaSpeciesListDialogScrolling.txt |
| `PPropertyWriter::Put` | PPropertyParser 0x8890 | 309 | 11 | source | branch | PPropertyParser.PPropertyWriter.txt |
| `AFoodDispComp::CanDispenseNow` | SimJP 0x102f40 | 87 | 12 | source | regalloc | SimJP.AFoodDispCompRelease.txt |
| `AShootingUnitComponent::ReloadWeapon` | SimJP 0xf2f00 | 131 | 12 | branch | regalloc | SimJP.AShootingUnitComponentWeapon.txt |
| `ASteerManager::IsPassable` | SimJP 0x959c0 | 142 | 12 | source | regalloc | SimJP.ASteerManagerPaths.txt |
| `ADNAItem::CalculateMoneyValue` | SimJP 0x2005e0 | 154 | 12 | branch | regalloc | SimJP.ADNAItemValue.txt |
| `TSkeletonInstance::UpdateTime` | TRenderInterface 0x49c0 | 255 | 12 | shrink-wrap | regalloc | TRenderInterface.TAnimationCalls.txt |
| `TMatrix44::TransformPlane` | TKernelInterface 0x1c640 | 259 | 12 | source | regalloc | TKernelInterface.TMatrix44Calls.txt |
| `AUnitInfoState::OnInsertion` | SimJP 0x168d20 | 157 | 13 | source | regalloc | SimJP.AUnitInfoStateDialog.txt |
| `ASteerManager::IsPassable` | SimJP 0x95ac0 | 92 | 14 | source | branch | SimJP.ASteerManagerPaths.txt |
| `AToolbarHudElement::OnActionEvent` | SimJP 0x1b7350 | 101 | 14 | branch | regalloc | SimJP.AToolbarHudElementCalls.txt |
| `AMission::IsCurrentHunt` | SimJP 0x29a710 | 147 | 14 | stack | regalloc | SimJP.AMission.txt |
| `TSun::Set` | TRenderInterface 0x18c60 | 212 | 14 | shrink-wrap | regalloc | TRenderInterface.TEnvironment.txt |
| `TTerrainInterface::IncreaseVertexCacheTStamp` | TTerrainInterface 0xb5f0 | 75 | 15 | source | source | TTerrainInterface.TTerrainInterface.txt |
| `??PAParam@@QAE_NABV0@@Z` | SimJP 0x2603d0 | 161 | 15 | branch | regalloc | SimJP.AParam.txt |
| `TGUIPropertySpec::operator=` | TGuiInterface 0x129a0 | 352 | 15 | source | regalloc | TGuiInterface.TGUIPropertySpec.txt |
| `AFlock::GetAlphaUnit` | SimJP 0x91380 | 125 | 16 | source | regalloc | SimJP.AFlockUnits.txt |
| `TMaterialLibrary::LoadSpriteMaterial` | TRenderInterface 0xd7a0 | 217 | 16 | branch | branch | TRenderInterface.TMaterialLibrary.txt |
| `ABuildPlacementState::PlaceThing` | SimJP 0x12be40 | 247 | 16 | source | regalloc | SimJP.ABuildPlacementStatePlace.txt |
| `AHatcheryComponent::ForceOpenDoors` | SimJP 0x105e50 | 129 | 17 | source | regalloc | SimJP.AHatcheryComponentRelease.txt |
| `ADNAManager::GetItemIcon` | SimJP 0x201080 | 191 | 17 | branch | regalloc | SimJP.ADNAManagerItems.txt |
| `ASimJPTerrain::PlaceRegion` | SimJPTerrain 0x1b0f0 | 384 | 17 | source | regalloc | SimJPTerrain.ASimJPTerrain.txt |
| `TKeySequence::GenerateKey` | TRenderInterface 0x13560 | 320 | 18 | shrink-wrap | regalloc | TRenderInterface.TDBase.txt |
| `PPropertyWriter::Put` | PPropertyParser 0x8500 | 630 | 18 | source | regalloc | PPropertyParser.PPropertyWriter.txt |
| `TMatrix44::RotateY` | TKernelInterface 0x1c2b0 | 142 | 19 | source | regalloc | TKernelInterface.TMatrix44.txt |
| `TQuaternion::Lerp` | TKernelInterface 0x23a80 | 154 | 19 | branch | branch | TKernelInterface.TQuaternion.txt |
| `ASimJPTerrain::SetUIFlags` | SimJPTerrain 0x18660 | 193 | 19 | source | regalloc | SimJPTerrain.ASimJPTerrain.txt |
| `AMiniRgrAttackState::StartCameraMove` | SimJP 0x151b80 | 238 | 19 | shrink-wrap | shrink-wrap | SimJP.AMiniRgrAttackStateModeState.txt |
| `AMiniGameState::NearestTarget` | SimJP 0x147420 | 108 | 20 | shrink-wrap | shrink-wrap | SimJP.AMiniGameStateTargetList.txt |
| `AMiniGameState::ProcessInput` | SimJP 0x1435c0 | 218 | 20 | branch | regalloc | SimJP.AMiniGameStateCameras.txt |
| `TSkeleton::CreateInstance` | TRenderInterface 0x61f0 | 240 | 20 | source | regalloc | TRenderInterface.TAnimationCalls.txt |
| `PPropertyReader::Load` | PPropertyParser 0x38c0 | 267 | 20 | source | regalloc | PPropertyParser.PPropertyReaderCalls.txt |
| `TInputDXDeviceMouse::ProcessEvents` | TInputDXInterface 0x3040 | 978 | 20 | source | branch | TInputDXInterface.TInputDXDeviceMouse.txt |
| `TInputDevice::ProcessRepeats` | TInputInterface 0x1560 | 265 | 21 | stack | stack | TInputInterface.TInputDevice.txt |
| `TAnimation::UpdateTime` | TRenderInterface 0x54c0 | 282 | 22 | source | regalloc | TRenderInterface.TAnimation.txt |
| `TIndexBlockResource::CanFit` | TRenderD3DInterface 0xb8a0 | 103 | 23 | branch | regalloc | TRenderD3DInterface.TD3DIndexBlockResource.txt |
| `PGUIMenuTree::dtor` | PGUICore 0x10030 | 311 | 23 | source | branch | PGUICore.PGUIMenuTree.txt |
| `TRenderInterface::CreateResourceInPlace` | TRenderInterface 0xb8d0 | 299 | 25 | source | regalloc | TRenderInterface.TRenderInterface.txt |
| `AUnitVaccinationOrderPopup::ProcessCommand` | SimJP 0x1851f0 | 153 | 26 | branch | regalloc | SimJP.AUnitVaccinationOrderPopup.txt |
| `AMiniGameState::SetCameraType` | SimJP 0x146580 | 292 | 26 | branch | regalloc | SimJP.AMiniGameStateCameras.txt |
| `ASafariNetworkManager::CanPlaceGate` | SimJP 0x1d6d10 | 130 | 27 | source | regalloc | SimJP.ASafariNetworkManagerGateOwners.txt |
| `TKeySequence::GenerateCloseKey` | TRenderInterface 0x136a0 | 491 | 29 | source | regalloc | TRenderInterface.TDBase.txt |
| `AUnitSelectionHudElement::OnGuiPaint` | SimJP 0x1b8720 | 161 | 30 | shrink-wrap | regalloc | SimJP.AUnitSelectionHudElementEvents.txt |
| `AUnitManager::InsertTypeLookup` | SimJP 0xa1c10 | 256 | 30 | branch | regalloc | SimJP.AUnitManagerLookups.txt |
| `ASaveData::GetValue` | SimJP 0x7f740 | 303 | 30 | source | branch | SimJP.ASaveDataStrings.txt |
| `ASaveData::PutValue` | SimJP 0x805e0 | 253 | 31 | branch | regalloc | SimJP.ASaveDataStrings.txt |
| `AUnitHelicopterCommon::OnWeatherChanged` | SimJP 0xd2d60 | 208 | 32 | branch | regalloc | SimJP.AUnitHelicopterCommonOrders.txt |
| `TSun::ComputeAttenuation` | TRenderInterface 0x18da0 | 298 | 33 | stack | stack | TRenderInterface.TEnvironment.txt |
| `TTextureFactory::Dump` | TRenderInterface 0xdf10 | 390 | 33 | shrink-wrap | regalloc | TRenderInterface.TTextureFactory.txt |
| `TScheduler::dtor` | TKernelInterface 0x24be0 | 79 | 35 | shrink-wrap | shrink-wrap | TKernelInterface.TScheduler.txt |
| `AActiveUnit::SetTargetPoint` | SimJP 0xaa1c0 | 170 | 37 | source | regalloc | SimJP.AActiveUnitScript.txt |
| `TMatrix44::Determinant4` | TKernelInterface 0x1af80 | 208 | 43 | source | regalloc | TKernelInterface.TMatrix44.txt |
| `TRenderContext::ctor` | TRenderInterface 0x9c90 | 755 | 43 | stack | stack | TRenderInterface.TRenderContext.txt |
| `ASimJPHeightFieldGeneration::HeightBasedSmooth` | SimJPTerrain 0xc9b0 | 527 | 45 | source | regalloc | SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| `PPropertyReader::LoadPropertyName` | PPropertyParser 0x44f0 | 872 | 49 | branch | regalloc | PPropertyParser.PPropertyReaderCalls.txt |
| `??OAParam@@QAE_NABV0@@Z` | SimJP 0x2602c0 | 264 | 53 | branch | regalloc | SimJP.AParam.txt |
| `TRenderInterface::CreateResource` | TRenderInterface 0xb7b0 | 278 | 54 | source | regalloc | TRenderInterface.TRenderInterface.txt |
| `ASimJPHeightFieldGeneration::SobelDualEdgeMask` | SimJPTerrain 0xdfb0 | 307 | 54 | stack | stack | SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| `??NAParam@@QAE_NABV0@@Z` | SimJP 0x2601b0 | 271 | 55 | branch | regalloc | SimJP.AParam.txt |
| `TMatrix44::MatToQuat` | TKernelInterface 0x1c780 | 336 | 57 | source | sched | TKernelInterface.TMatrix44.txt |
| `TRenderInterface::FindDevice` | TRenderInterface 0xb440 | 526 | 57 | shrink-wrap | shrink-wrap | TRenderInterface.TRenderInterface.txt |
| `ASimJPHeightFieldGeneration::CopyRegion` | SimJPTerrain 0xc7d0 | 466 | 73 | source | regalloc | SimJPTerrain.ASimJPHeightFieldGenerationCalls.txt |
| `AParam::operator=` | SimJP 0x25f930 | 463 | 78 | source | regalloc | SimJP.AParam.txt |
| `AUnitBehaviourMgr::LoadBehaviourCallable` | SimJP 0x264170 | 231 | 80 | source | regalloc | SimJP.AUnitBehaviourMgrLoad.txt |
| `AWallManager::ConvertEnumDirToVector` | SimJP 0x1eecc0 | 245 | 81 | shrink-wrap | regalloc | SimJP.AWallManagerPosts.txt |
| `AUnitBehaviourMgr::LoadBehaviour` | SimJP 0x263fe0 | 390 | 89 | source | regalloc | SimJP.AUnitBehaviourMgrLoad.txt |
| `ASimJPHeightFieldGeneration::SetEdgesZero` | SimJPTerrain 0xe0f0 | 874 | 93 | stack | stack | SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| `TRenderInterface::MakeRGBA` | TRenderInterface 0x7110 | 329 | 96 | shrink-wrap | shrink-wrap | TRenderInterface.TAnimation.txt |
| `AMissionController::LoadMission` | SimJP 0x2a5250 | 200 | 102 | source | regalloc | SimJP.AMissionControllerMissions.txt |
| `AMissionController::dtor` | SimJP 0x2a2f10 | 404 | 109 | shrink-wrap | regalloc | SimJP.AMissionControllerConstructors.txt |
| `TRandom::Isaac` | TKernelInterface 0x24370 | 589 | 111 | source | regalloc | TKernelInterface.TRandom.txt |
| `AMissionController::EndCurrentMission` | SimJP 0x2a47b0 | 231 | 112 | shrink-wrap | regalloc | SimJP.AMissionControllerMissions.txt |
| `TDImp::MarkMeshSet` | TRenderInterface 0x16b70 | 1068 | 116 | shrink-wrap | regalloc | TRenderInterface.TDImp.txt |
| `TMatrix44::Invert` | TKernelInterface 0x1b570 | 469 | 137 | shrink-wrap | regalloc | TKernelInterface.TMatrix44Calls.txt |

## 3. Other copies, register saves or block order (103)

Closest first.

| Function | Address | Size | Structure | Diagnosis | Filed as | Source |
|---|---|---:|---:|---|---|---|
| `ASafariLayingState::DestroyDecals` | SimJP 0x15a790 | 175 | 0 | branch | regalloc | SimJP.ASafariLayingStateRoute.txt |
| `AUnitSelection::GetUnitGlobal` | SimJP 0x1272e0 | 70 | 1 | source | regalloc | SimJP.AUnitSelectionSelect.txt |
| `TGenericPool::AllocBlock` | TKernelInterface 0x21990 | 82 | 1 | source | regalloc | TKernelInterface.TPoolCalls.txt |
| `ATarget::ctor` | SimJP 0x1200d0 | 101 | 1 | source | regalloc | SimJP.ATargetConstructor.txt |
| `TRenderContext::GetWorldPlanes` | TRenderInterface 0xa150 | 118 | 1 | source | regalloc | TRenderInterface.TRenderContext.txt |
| `TRenderContext::GetWorldGuardPlanes` | TRenderInterface 0xa1d0 | 121 | 1 | source | regalloc | TRenderInterface.TRenderContext.txt |
| `ARoadPoint::GetSegmentDir` | SimJP 0x21acf0 | 127 | 1 | source | regalloc | SimJP.ARoadPointSegments.txt |
| `TRenderContext::CullSphereToFrustum` | TRenderInterface 0xa6b0 | 139 | 1 | source | regalloc | TRenderInterface.TRenderContext.txt |
| `AResearchDiseaseFoundRequirement::Create` | SimJP 0x20caa0 | 163 | 1 | source | regalloc | SimJP.AResearchDiseaseFoundRequirementMisc.txt |
| `AAnimatableObject::PlayAnim` | SimJP 0x251420 | 167 | 1 | fp | fp | SimJP.AAnimatableObjectPlay.txt |
| `AAnimatableObject::PlayAnim` | SimJP 0x251360 | 183 | 1 | fp | fp | SimJP.AAnimatableObjectPlay.txt |
| `AResearchVaccineFoundEffect::Create` | SimJP 0x208260 | 185 | 1 | source | regalloc | SimJP.AResearchVaccineFoundEffectConstructor.txt |
| `AMiniGameState::SetCurrentTarget` | SimJP 0x147500 | 212 | 1 | source | regalloc | SimJP.AMiniGameStateTargetList.txt |
| `AMission::dtor` | SimJP 0x2929f0 | 290 | 1 | source | source | SimJP.AMission.txt |
| `AFlockManager::dtor` | SimJP 0x929d0 | 295 | 1 | source | branch | SimJP.AFlockManagerConstructor.txt |
| `AUnitDinosaur::ExecuteOrder_Move` | SimJP 0xcb520 | 480 | 1 | source | regalloc | SimJP.AUnitDinosaurOrderDialogs.txt |
| `TGenericPriList::operator=` | TKernelInterface 0x7540 | 19 | 2 | source | regalloc | TKernelInterface.TDList.txt |
| `AVisibleUnit::GetSceneGraphNode` | SimJP 0xdc7d0 | 96 | 2 | source | regalloc | SimJP.AVisibleUnitComponents.txt |
| `AGUISystem::AddHudElement` | SimJP 0x27c550 | 108 | 2 | source | regalloc | SimJP.AGUISystemHud.txt |
| `ASecurityCameraComponent::LookAtTarget` | SimJP 0xf1040 | 114 | 2 | source | regalloc | SimJP.ASecurityCameraComponentTargets.txt |
| `TResource::ctor` | TRenderInterface 0x7d90 | 116 | 2 | source | regalloc | TRenderInterface.TAnimation.txt |
| `TShader::ctor` | TRenderInterface 0x6c40 | 122 | 2 | source | regalloc | TRenderInterface.TAnimation.txt |
| `TNullResource::ctor` | TRenderInterface 0x7cf0 | 122 | 2 | source | regalloc | TRenderInterface.TAnimation.txt |
| `AResearchVaccineFoundEffect::OnReceive` | SimJP 0x208320 | 126 | 2 | source | regalloc | SimJP.AResearchVaccineFoundEffectStrings.txt |
| `TMesh::ctor` | TRenderInterface 0x6a70 | 133 | 2 | source | regalloc | TRenderInterface.TAnimation.txt |
| `TMaterial::ctor` | TRenderInterface 0x6b20 | 145 | 2 | source | regalloc | TRenderInterface.TAnimation.txt |
| `ABuildingSteer::Serialise` | SimJP 0x22ea60 | 147 | 2 | source | source | SimJP.ABuildingSteer.txt |
| `TISOFile::LoadBuffer` | TKernelInterface 0x140a0 | 152 | 2 | source | regalloc | TKernelInterface.TKernelFiles.txt |
| `APhotoAlbum::RunScheduledDeletions` | SimJP 0x1bf5a0 | 155 | 2 | source | regalloc | SimJP.APhotoAlbumPhotos.txt |
| `PProperties::dtor` | PPropertyParser 0x1100 | 210 | 2 | source | regalloc | PPropertyParser.PProperties.txt |
| `AParam::operator=` | SimJP 0x25fcf0 | 229 | 2 | fp | fp | SimJP.AParam.txt |
| `AMission::ShowMissionFailure` | SimJP 0x294d30 | 328 | 2 | source | regalloc | SimJP.AMission.txt |
| `ATreeDistribution::GetType1PointFromUISquare` | SimJP 0x1d87d0 | 71 | 3 | source | regalloc | SimJP.ATreeDistributionRegion.txt |
| `ATreeDistribution::GetType2PointFromUISquare` | SimJP 0x1d8820 | 71 | 3 | source | regalloc | SimJP.ATreeDistributionRegion.txt |
| `ASaveData::GetSubProperty` | SimJP 0x821d0 | 111 | 3 | source | regalloc | SimJP.ASaveDataSections.txt |
| `ASaveData::GetSubProperty` | SimJP 0x82240 | 114 | 3 | source | regalloc | SimJP.ASaveDataSections.txt |
| `TAABox::ComparePlane` | TKernelInterface 0x8210 | 123 | 3 | source | sched | TKernelInterface.TAABox.txt |
| `TGUIComponentInfo::AddElementName` | TGuiInterface 0x261b0 | 126 | 3 | source | regalloc | TGuiInterface.TGUIComponentInfo.txt |
| `TMath::RaySegmentVsLine2D` | TKernelInterface 0x19610 | 152 | 3 | fp | fp | TKernelInterface.TMath.txt |
| `TCString::FindReverse` | TKernelInterface 0x9f20 | 154 | 3 | source | regalloc | TKernelInterface.TCString.txt |
| `AUnitDinosaur::GetDiseaseName` | SimJP 0xcca50 | 281 | 3 | source | regalloc | SimJP.AUnitDinosaurDialogs.txt |
| `AActiveUnit::IsTargetTerritoryScriptRunning` | SimJP 0xae410 | 105 | 4 | source | branch | SimJP.AActiveUnitCalls.txt |
| `AMiniRgrAttackState::SetWeapon` | SimJP 0x14f310 | 124 | 4 | source | regalloc | SimJP.AMiniRgrAttackStateModeState.txt |
| `TTransformObject::ctor` | TRenderInterface 0x119e0 | 213 | 4 | source | regalloc | TRenderInterface.TTransformObject.txt |
| `TRenderInterface::SetAsLastChild` | TRenderInterface 0xba00 | 235 | 4 | source | regalloc | TRenderInterface.TRenderInterface.txt |
| `TBone::ctor` | TRenderInterface 0x8d70 | 247 | 4 | source | regalloc | TRenderInterface.TDImp.txt |
| `ADinoLureComponent::ModifyEmitState` | SimJP 0x101180 | 62 | 5 | source | regalloc | SimJP.ADinoLureComponent.txt |
| `TVector2::Rotate` | TKernelInterface 0x26900 | 75 | 5 | source | sched | TKernelInterface.TVector2.txt |
| `TVector3::RotateY` | TKernelInterface 0x27250 | 75 | 5 | source | sched | TKernelInterface.TVector3.txt |
| `TVector4::RotateY` | TKernelInterface 0x28060 | 75 | 5 | source | sched | TKernelInterface.TVector4.txt |
| `TQuaternion::RotateAroundAxis` | TKernelInterface 0x23840 | 106 | 5 | fp | regalloc | TKernelInterface.TQuaternion.txt |
| `AMusicManager::CreateAmbientLoop` | SimJP 0x28b5c0 | 118 | 5 | source | regalloc | SimJP.AMusicManagerShuffle.txt |
| `TPile::RawAlloc` | TKernelInterface 0x21790 | 197 | 5 | source | regalloc | TKernelInterface.TPile.txt |
| `PGUIMenuBar::dtor` | PGUICore 0xde30 | 212 | 5 | source | sched | PGUICore.PGUIMenuBarCalls.txt |
| `PGUIMenuDialog::dtor` | PGUICore 0xf600 | 212 | 5 | source | sched | PGUICore.PGUIMenuDialog.txt |
| `TGUIStyleRootComponent::FindState` | TGuiInterface 0x15c40 | 60 | 6 | source | regalloc | TGuiInterface.TGUIStyleRootComponent.txt |
| `TTerrainSection::GetDecalWithMaterial` | TTerrainInterface 0x7390 | 71 | 6 | shrink-wrap | shrink-wrap | TTerrainInterface.TTerrainSection.txt |
| `AVisRideComponent::CloseRideStrandVisitors` | SimJP 0xfb900 | 90 | 6 | shrink-wrap | shrink-wrap | SimJP.AVisRideComponentVisitors.txt |
| `AGeomIntersectResult::ctor` | SimJP 0x1214c0 | 105 | 6 | source | regalloc | SimJP.AGeom.txt |
| `TTerrainInterface::SafeGetHeight` | TTerrainInterface 0xb140 | 154 | 6 | source | regalloc | TTerrainInterface.TTerrainInterface.txt |
| `AVisRideComponent::AddStrandedVisitor` | SimJP 0xfb710 | 156 | 6 | source | regalloc | SimJP.AVisRideComponentVisitors.txt |
| `AVisRideComponent::AddVisitor` | SimJP 0xfbc90 | 156 | 6 | source | regalloc | SimJP.AVisRideComponentVisitors.txt |
| `AVisRideComponent::RescueUnit` | SimJP 0xfaf30 | 175 | 6 | source | regalloc | SimJP.AVisRideComponentVisitors.txt |
| `TRenderInterface::CreateSystemResources` | TRenderInterface 0xbce0 | 724 | 6 | source | source | TRenderInterface.TRenderInterfaceCalls.txt |
| `TVector3::RotateX` | TKernelInterface 0x27200 | 75 | 7 | source | regalloc | TKernelInterface.TVector3.txt |
| `TVector4::RotateX` | TKernelInterface 0x28010 | 75 | 7 | source | regalloc | TKernelInterface.TVector4.txt |
| `AStructureSummaryDialog::SelectStructure` | SimJP 0x178a40 | 99 | 7 | shrink-wrap | regalloc | SimJP.AStructureSummaryDialogRows.txt |
| `ADNAInventoryDialog::OnSellItemConfirm` | SimJP 0x170140 | 116 | 7 | shrink-wrap | regalloc | SimJP.ADNAInventoryDialogLists.txt |
| `ABalloonWaypointState::SetAllWaypointsVisible` | SimJP 0x12a8b0 | 126 | 7 | shrink-wrap | regalloc | SimJP.ABalloonWaypointStateVisible.txt |
| `ARoadNetwork::dtor` | SimJP 0x215c50 | 252 | 7 | source | sched | SimJP.ARoadNetworkConstructor.txt |
| `AResearchParkHasOpenedRequirement::IsSatisfied` | SimJP 0x20ca40 | 91 | 8 | shrink-wrap | regalloc | SimJP.AResearchParkHasOpenedRequirement.txt |
| `ARoadIntersection::AddBuilding` | SimJP 0x215720 | 92 | 8 | source | regalloc | SimJP.ARoadIntersectionBuildings.txt |
| `TTerrainInterface::DiscardSectionList` | TTerrainInterface 0x9440 | 100 | 8 | shrink-wrap | regalloc | TTerrainInterface.TTerrainInterface.txt |
| `AMiniGameState::FindTarget` | SimJP 0x1484a0 | 102 | 8 | shrink-wrap | regalloc | SimJP.AMiniGameStateTargetList.txt |
| `ATreeDistribution::GetNextType2PointInRegion` | SimJP 0x1d8750 | 128 | 8 | shrink-wrap | regalloc | SimJP.ATreeDistributionSquares.txt |
| `AMissionController::SetMissionComplete` | SimJP 0x2a3e90 | 156 | 8 | source | regalloc | SimJP.AMissionControllerMissions.txt |
| `TRenderInterface::dtor` | TRenderInterface 0xae30 | 372 | 8 | shrink-wrap | regalloc | TRenderInterface.TRenderInterface.txt |
| `TVector3::SetUnitVectorProjection` | TKernelInterface 0x27490 | 69 | 9 | fp | fp | TKernelInterface.TVectorCalls.txt |
| `ARoadNetwork::RemoveRoadPoint` | SimJP 0x217c40 | 81 | 9 | shrink-wrap | shrink-wrap | SimJP.ARoadNetworkPoints.txt |
| `TRenderInterface::FlushShadersRecurse` | TRenderInterface 0xc190 | 94 | 9 | shrink-wrap | shrink-wrap | TRenderInterface.TRenderInterface.txt |
| `ATreeDistribution::GetNextType1PointInRegion` | SimJP 0x1d8650 | 133 | 9 | shrink-wrap | regalloc | SimJP.ATreeDistributionSquares.txt |
| `AFloraPlacementState::PayForTree` | SimJP 0x137190 | 151 | 9 | shrink-wrap | shrink-wrap | SimJP.AFloraPlacementStateCursor.txt |
| `ACamera::SetPitch` | SimJP 0x10b640 | 218 | 9 | stack | regalloc | SimJP.ACameraMovement.txt |
| `AToshiAnimationSystem::InstantiateNewModel` | SimJP 0x25aac0 | 418 | 10 | shrink-wrap | shrink-wrap | SimJP.AToshiAnimationSystemModels.txt |
| `AHatcheryComponent::NumPopControlDinosRequired` | SimJP 0x105fc0 | 55 | 11 | shrink-wrap | shrink-wrap | SimJP.AHatcheryComponentTypes.txt |
| `AVisRideComponent::DeleteAllContainedVisitors` | SimJP 0xfb5d0 | 128 | 11 | shrink-wrap | regalloc | SimJP.AVisRideComponentVisitors.txt |
| `AAirSteer::GetRelativeToWorld` | SimJP 0x22d7e0 | 245 | 11 | stack | regalloc | SimJP.AAirSteer.txt |
| `ASoundManager::OnUpdate` | SimJP 0x28e150 | 159 | 12 | source | regalloc | SimJP.ASoundManagerSamples.txt |
| `AMiniGameState::AddProxUnitsToRadar` | SimJP 0x145df0 | 208 | 12 | source | regalloc | SimJP.AMiniGameStateTargetList.txt |
| `AParticleSystem::StopParticles` | SimJP 0x2d1880 | 328 | 12 | shrink-wrap | regalloc | SimJP.AParticleSystemStop.txt |
| `ARoadPoint::AddSegment` | SimJP 0x218c20 | 172 | 13 | shrink-wrap | regalloc | SimJP.ARoadPointEditing.txt |
| `TScheduler::DeleteTaskAtomic` | TKernelInterface 0x25040 | 248 | 14 | source | regalloc | TKernelInterface.TSchedulerDelete.txt |
| `AMiniGameState::AddAllProxTargets` | SimJP 0x1471c0 | 138 | 15 | shrink-wrap | regalloc | SimJP.AMiniGameStateTargetList.txt |
| `AVisibleUnit::InitialLoadSteeringObject` | SimJP 0xdfa80 | 198 | 15 | shrink-wrap | regalloc | SimJP.AVisibleUnitComponents.txt |
| `ADinopediaPopularityDialog::ctor` | SimJP 0x19ffd0 | 1899 | 16 | source | regalloc | SimJP.ADinopediaPopularityDialogConstructor.txt |
| `TRenderInterface::DumpStats` | TRenderInterface 0xb030 | 1034 | 22 | stack | stack | TRenderInterface.TRenderInterface.txt |
| `TTerrainInterface::SafeGetHeightPositionSet` | TTerrainInterface 0xb1e0 | 204 | 23 | source | source | TTerrainInterface.TTerrainInterface.txt |
| `TMatrix44::RotateX` | TKernelInterface 0x1c210 | 151 | 33 | source | regalloc | TKernelInterface.TMatrix44.txt |
| `TMatrix44::RotateZ` | TKernelInterface 0x1c340 | 138 | 36 | source | regalloc | TKernelInterface.TMatrix44.txt |
| `TDImp::ImportKey` | TRenderInterface 0x16720 | 821 | 38 | source | branch | TRenderInterface.TDImp.txt |
| `TScheduler::CreateTask` | TKernelInterface 0x24c90 | 233 | 39 | shrink-wrap | shrink-wrap | TKernelInterface.TSchedulerCalls.txt |
| `TMatrix44::SetFromQuaternion` | TKernelInterface 0x1c8d0 | 239 | 40 | fp | fp | TKernelInterface.TMatrix44.txt |
| `TDImp::ImportKeySequence` | TRenderInterface 0x16000 | 1813 | 179 | stack | regalloc | TRenderInterface.TDImp.txt |

## 4. Only registers, order or encoding (123)

`ARootStateController::ctor`, `AUnitManager::ctor`, `TGUIPropertySpec::ctor`, `TSumOfMinterms::ctor`, `SequenceTransition::dtor`, `TInputInterface::dtor`, `AParam::operator=`, `AParam::operator=`, `AParam::operator=`, `AGeomTemplate::AddBoneGeom`, `PPropertyReader::AddDefinitionBlock`, `PPropertyWriter::AddDefinitionBlock`, `ADinoAnalyserComponent::AddDinoScoreInfo`, `AFatalityHudElement::AddFatalityData`, `AFossilHuntManager::AreAllUnlockedSitesExhausted`, `TGUITextureSection::Assign`, `AVisBalloonComponent::AttachVisitorsToRide`, `AVisSafariComponent::AttachVisitorsToRide`, `TTerrainInterface::CacheSectionHeights`, `ASimJPHeightFieldGeneration::CalcPercentageLand`, `TAnimation::ChangeToManaged`, `AVisitorInterface::ChangeVisitorState`, `AFeatureInfo::ClearAll`, `TMath::ClosestPointOnLine2D`, `TMath::ClosestPointOnLineOverTime2D`, `ResourceName::Compare`, `AAnimationState::Create`, `ARoadNetwork::Create`, `TGenericFifo::Create`, `ATreeManager::CreateDensityBuffer`, `TVertexBlockResource::CreateHAL`, `AUnitHash::CreateHashUnitRef`, `AVisBalloonComponent::CreateWaypointUnit`, `ABuildingSteer::Deserialise`, `AUnit::Deserialise`, `TRenderInterface::DestroyDyingResources`, `TRenderInterface::DestroyResourceTypeRecurse`, `AVisBalloonComponent::DetachVisitorsFromRide`, `AVisSafariComponent::DetachVisitorsFromRide`, `TMath::DistancePointToLineSq`, `ASimJPHeightFieldGeneration::EmphasizeCenter`, `ASimJPHeightFieldGeneration::EnableScratchPad`, `PGUIListBox::EnsureVisibleImpl`, `PGUITableBox::EnsureVisibleImpl`, `TInputDXDeviceKeyboard::EnumObjectCallback`, `AUIDMap::Exists`, `ADNAInventoryDialog::FindDNAItem`, `AInputMap::FindDoodad`, `TThreadManager::FindThread`, `AVisRideComponent::FindUserInList`, `AUnitDinosaur::GetActivity`, `TMath::GetCapsuleZone`, `AEnclosureAnalyser::GetClassSpeciesCount`, `TTransformObject::GetLocalMatrix`, `ASimJPSingleTendril::GetNext`, `TGUIHorizontalTripletComponent::GetPreferredSize`, `AUnitDinosaur::GetSpeciesRating`, `ATreeDistribution::GetType1PointInRegion`, `ATreeDistribution::GetType2PointInRegion`, `ASimJPTerrain::GetUIFlags`, `AVisitorInterface::GetVisitorType`, `AVisitorInterface::IncreaseWanderRandomCount`, `AMissionController::IsFossilGroundUnlocked`, `AVisRideComponent::IsUnitRescued`, `TMath::LineVsLine2D`, `TMaterialLibrary::LoadSkinMaterial`, `TMaterialLibrary::LoadTexture`, `TCString::MakeLower`, `TCString::MakeUpper`, `TVector2::Normalise`, `TVector3::Normalise`, `TVector4::Normalise`, `AMiniRgrAttackState::OnActivate`, `AGameMenuState::OnDeactivate`, `ALoadSaveState::OnRemoval`, `AFossilHuntDialog::OnUnlockGroundResponse`, `PGUIDialog::Pack`, `PGUILabel::Pack`, `PGUIListItem::Pack`, `PGUIMenuDialog::Pack`, `PGUIPanel::Pack`, `PGUIPushButton::Pack`, `AMissionParser::ParseAction`, `TMath::PointVsPlane3D`, `TTransformObject::Push`, `PPropertyWriter::Put`, `PPropertyWriter::Put`, `TRandom::RandRaw`, `ATreeManager::ReduceEntireDensity`, `ADNAInventoryDialog::RegenerateQueue`, `TSkeletonInstance::RemoveAnimation`, `AVisRideComponent::RemoveRescuedUnits`, `TLightingNode::Render`, `TTerrainObject::Render`, `TGenericPool::ResetBlock`, `AUnitSelectionHudElement::ResetSelection`, `PGUITRTextureFactory::ResolveMaterials`, `TMatrix44::RotateVector`, `TMatrix44::RotateVector`, `TQuaternion::RotateVector`, `TMemFile::Seek`, `AActualStaffController::Serialise`, `AAwardManager::SerialiseAwardList`, `ARoadNetwork::SerialiseRoadPointPtr`, `?SetCapacity@?$TArray@URepeatInfo@TInputDevice@Toshi@@@Toshi@@QAEXH@Z`, `AUnitBehaviour::SetCurrentState`, `AActiveUnit::SetRageIcon`, `ATurretComponent::SetState_UserControlled`, `AMiniRgrAttackState::ShowHudElements`, `AVisBalloonComponent::SpawnBalloon`, `TInputDevice::StartRepeat`, `TProfiler::Stop`, `TInputDevice::StopRepeat`, `AGameMenuState::ToggleEmergencyMode`, `TMatrix44::TransformVector`, `TMatrix44::TransformVector`, `TIndexBlockResource::Unlock`, `THPTimer::Update`, `TScene::Update`, `AUnitHelicopter::UpdatePassengers`, `TInputDeviceController::UpdateVirtualButtons`, `AVisSafariComponent::UpdateVisitorsOnRide`, `TGUIWidget::ValidatePropertyInfo`
