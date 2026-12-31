# SimJP functions that are written but show a sign of -Op

Made 2026-12-30 by following each function's code from its entry point. 276 open and 108 filed as limited. None of the 11,219 matched SimJP functions has one of
these signs, except ConstMinPitch (`fchs; fadd` from a real minus). Leave them out of mismatch sessions until `-Op` is decided.

| Status | RVA | Function | Signs |
|---|---|---|---|
| mismatch | 0x666a0 | `?HasFuelLeft@ASafariSteer@@QAE_NXZ` | jcc over jmp |
| mismatch | 0x69250 | `?GetBuyValue@ADNAItem@@QBEHXZ` | fistp dword |
| mismatch | 0x6af50 | `?GetVisitorDriveThresholded@AVisitorInterface@@QBEMW4VisitorDrive@1@M@Z` | jcc over jmp |
| mismatch | 0x6bd80 | `?SetSpeedModifier@ASteer@@QAE_NM@Z` | jcc over jmp |
| mismatch | 0x6c280 | `?GetValueCapped@AQualities@@QBEMH@Z` | jcc over jmp |
| mismatch | 0x6c2c0 | `?GetValueCapped@AQualities@@QBEMW4QualityTypes@1@@Z` | jcc over jmp |
| mismatch | 0x6d8b0 | `?UpdateControl@AUnitComponent@@QAEXM@Z` | jcc over jmp |
| mismatch | 0x6da50 | `?GetVariableAsInt@AAutoLoadingData@@QBEHH@Z` | fistp dword |
| mismatch | 0x83430 | `?InputPushForwards@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| mismatch | 0x83490 | `?InputPushBackwards@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| mismatch | 0x834f0 | `?InputPushRight@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| mismatch | 0x83550 | `?InputPushLeft@ATacMapCamera@@UAEXM@Z` | fchs+fadd, jcc over jmp |
| mismatch | 0x8fe30 | `?Hysteresis@ADriveGroup@@IAE?AUADriveValue@@AAVADrive@@MM@Z` | jcc over jmp |
| mismatch | 0x8fe80 | `?Max@ADriveGroup@@IAA?AUADriveValue@@IZZ` | jcc over jmp |
| mismatch | 0x8ffd0 | `?Clamp@ADriveGroup@@IAE?AUADriveValue@@ABU2@M@Z` | jcc over jmp |
| mismatch | 0x90010 | `?Threshold@ADriveGroup@@IAE?AUADriveValue@@ABU2@M@Z` | jcc over jmp |
| mismatch | 0x908f0 | `?Subsume@ADriveSystem@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x92650 | `?Update@AFlockManager@@QAEXM@Z` | jcc over jmp |
| mismatch | 0x9d920 | `?UnitHashCompareExplicit@AUnitHash@@AAEXABVTVector3@Toshi@@MAAI_NIP6G_NPAVAUnit@@@Z@Z` | jcc over jmp |
| mismatch | 0xa07c0 | `?SetTerritoryDecalUpdate@AUnitManager@@QAEXAAVAUnitTerritory@@M@Z` | jcc over jmp |
| mismatch | 0xa0940 | `?UpdateTerritoryDecals@AUnitManager@@QAEXM@Z` | jcc over jmp |
| mismatch | 0xa3530 | `?Learn@AUnitNNPerception@@QAEXABVAUnit@@@Z` | jcc over jmp |
| mismatch | 0xa51d0 | `?InsertFactorSorted@AUnitTerritory@@AAEXPAUATerritoryFactor@1@@Z` | jcc over jmp |
| mismatch | 0xa5a10 | `?IsValidPosition@AUnitTerritory@@AAE_NABVTVector3@Toshi@@@Z` | jcc over jmp, store+reload |
| mismatch | 0xa8290 | `?SquashUnit@AActiveUnit@@UAE_NXZ` | jcc over jmp |
| mismatch | 0xa9510 | `?SetIsNearLure@AActiveUnit@@QAEXABV?$TManagedPtr@VAUnitProxy@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0xadc10 | `?IsTargetOnLeft@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | jcc over jmp |
| mismatch | 0xb1b70 | `?SetVehicleInterpolation@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| mismatch | 0xbe420 | `?FoodPreferredCompare@AActiveUnit@@SG_NABVAUnit@@0PBV2@AA_N@Z` | jcc over jmp |
| mismatch | 0xbe4d0 | `?IsCannibalFoodTargetCompare@AActiveUnit@@SG_NABVAUnit@@0PBV2@AA_N@Z` | jcc over jmp, store+reload |
| mismatch | 0xc06e0 | `?EatUnit@AActiveUnit@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0xc47a0 | `?Deserialise@AUnitBuilding@@UAE_NAAVASaveData@@@Z` | fdiv const |
| mismatch | 0xcbe90 | `?Deserialise@AUnitDinosaur@@UAE_NAAVASaveData@@@Z` | jcc over jmp, store+reload |
| mismatch | 0xcd0e0 | `?IsComatose@AUnitDinosaur@@QBE_NXZ` | jcc over jmp |
| mismatch | 0xcf110 | `?GetAgeInYears@AUnitDinosaur@@QBEMXZ` | store+reload |
| mismatch | 0xcffa0 | `??0AUnitHelicopter@@QAE@XZ` | fdiv const |
| mismatch | 0xd03f0 | `?SetRender@AUnitHelicopter@@UAEX_N@Z` | fdiv const |
| mismatch | 0xd0670 | `?ShowPlayerCost@AUnitHelicopter@@UAEXH@Z` | fchs+fadd |
| mismatch | 0xd3650 | `?GetTerrainHeight@AUnitHelicopter@@IBEMABVTVector3@Toshi@@@Z` | store+reload |
| mismatch | 0xd3700 | `?SetDefaultFuelTankSize@AUnitHelicopter@@QAEXXZ` | jcc over jmp |
| mismatch | 0xd3730 | `?SetFuelTankSize@AUnitHelicopter@@QAEXM@Z` | jcc over jmp |
| mismatch | 0xd6190 | `?SetRender@AUnitVehicle@@UAEX_N@Z` | fdiv const |
| mismatch | 0xd6630 | `?IsOrderAllowed_Move@AUnitVehicle@@QAE_NXZ` | store+reload |
| mismatch | 0xd6f30 | `?IsJeepInactive@AUnitVehicle@@QAE_NXZ` | jcc over jmp |
| mismatch | 0xd7480 | `?Imp_UpdateAesthetics@AUnitVehicle@@MAEXM@Z` | fchs+fadd |
| mismatch | 0xd9550 | `?GetNormalisedFuelLeft@AUnitVehicle@@QAEMXZ` | jcc over jmp, store+reload |
| mismatch | 0xd9780 | `?GetDinoQuality@AVisSafariComponent@@ABEMW4QualityTypes@AQualities@@@Z` | jcc over jmp |
| mismatch | 0xda040 | `?LoadBaseWalkSpeedScale@AVisibleUnit@@QAEMXZ` | jcc over jmp, store+reload |
| mismatch | 0xda150 | `?LoadBaseRunSpeedScale@AVisibleUnit@@QAEMXZ` | jcc over jmp, store+reload |
| mismatch | 0xdf8a0 | `?Imp_UpdateControl@AVisibleUnit@@MAEXM@Z` | jcc over jmp |
| mismatch | 0xdf8f0 | `?Imp_UpdateMovement@AVisibleUnit@@MAE_NM@Z` | jcc over jmp |
| mismatch | 0xe1c60 | `?AddBuilding@ABuildingAnimationSystem@@QAEXPAVAUnitBuilding@@W4BUILDINGANIM@1@@Z` | jcc over jmp |
| mismatch | 0xe1d50 | `?RemoveAllAnims@ABuildingAnimationSystem@@QAEXXZ` | jcc over jmp |
| mismatch | 0xe6cc0 | `?Update@ASeparateAnimation@@UAEXM@Z` | jcc over jmp |
| mismatch | 0xeafc0 | `?GetModifiedPriority@AServiceTarget@@QAEMH@Z` | store+reload |
| mismatch | 0xee210 | `?GetPathExitDelay@ACommonBuildingComponent@@UAEMABVAUnit@@H@Z` | jcc over jmp |
| mismatch | 0xefe70 | `?Initialise@ASecurityCameraComponent@@UAEXAAVAUnit@@PBVPProperties@@@Z` | fdiv const |
| mismatch | 0xf2390 | `?SetWeapon@AShootingUnitComponent@@QAEXW4Weapon@1@@Z` | 10-byte spill |
| mismatch | 0xf4d90 | `?Imp_UpdateControl@AParkEntranceComponent@@MAEXM@Z` | jcc over jmp |
| mismatch | 0xf6860 | `?ReturnToDepot@AVisBalloonComponent@@AAEXXZ` | jcc over jmp |
| mismatch | 0xf69c0 | `?CommenceRide@AVisBalloonComponent@@EAE_NXZ` | jcc over jmp |
| mismatch | 0xf6b90 | `?UpdateVisitorsOnRide@AVisBalloonComponent@@EAE_NM@Z` | jcc over jmp |
| mismatch | 0xf7480 | `?GetEnvironmentExperience@AVisBalloonComponent@@AAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0xf74e0 | `?GetViolentExperience@AVisBalloonComponent@@AAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0xf7540 | `?GetNonviolentExperience@AVisBalloonComponent@@AAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0xf7630 | `?UpdateCrashProbability@AVisBalloonComponent@@AAE_NM@Z` | fchs+fadd, store+reload |
| mismatch | 0xf7e60 | `?Imp_UpdateControl@AVisComponent@@MAEXM@Z` | 10-byte spill |
| mismatch | 0xf9170 | `?UnitExitedPath@AVisFoodComponent@@UAEXAAVAUnit@@H@Z` | 10-byte spill |
| mismatch | 0xfcd30 | `?CreatePath@AVisSafariComponent@@QAEXABVPPropertyValue@@@Z` | fdiv const |
| mismatch | 0xfda80 | `?SpawnJeep@AVisSafariComponent@@AAEXXZ` | fdiv const |
| mismatch | 0xfe640 | `?GetEnvironmentExperience@AVisSafariComponent@@QAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0xfe6a0 | `?GetViolentExperience@AVisSafariComponent@@QAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0xfe700 | `?GetNonviolentExperience@AVisSafariComponent@@QAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0xfffc0 | `?GetUserAestheticState@AVisViewingComponent@@UAE?AW4AUserAestheticState@AUnitComponent@@AAVAUnit@@H@Z` | 10-byte spill, jcc over jmp, store+reload |
| mismatch | 0x1000e0 | `?GetServiceQuality@AVisViewingComponent@@UBEMXZ` | 10-byte spill, fchs+fadd, jcc over jmp, store+reload |
| mismatch | 0x1004a0 | `?SetUpgradeBinoculars@AVisViewingComponent@@QAEXABVPPropertyValue@@@Z` | store+reload |
| mismatch | 0x100890 | `?GetEnvironmentExperience@AVisViewingComponent@@QAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0x1008f0 | `?GetViolentExperience@AVisViewingComponent@@QAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0x100950 | `?GetNonviolentExperience@AVisViewingComponent@@QAEXAAVPPropertyValue@@@Z` | jcc over jmp |
| mismatch | 0x1009b0 | `?ModifyDuration@AVisViewingComponent@@QAEXABVPPropertyValue@@@Z` | fchs+fadd, jcc over jmp, store+reload |
| mismatch | 0x100b60 | `?GetDinoQuality@AVisViewingComponent@@QBEMW4QualityTypes@AQualities@@@Z` | jcc over jmp |
| mismatch | 0x100d30 | `?UnitExitedPath@AVisWasteComponent@@UAEXAAVAUnit@@H@Z` | 10-byte spill |
| mismatch | 0x101640 | `?Deserialise@ADinoLureComponent@@MAE_NAAVASaveData@@@Z` | 10-byte spill |
| mismatch | 0x107280 | `?Imp_UpdateControl@ATurretComponent@@MAEXM@Z` | jcc over jmp |
| mismatch | 0x108240 | `?DoGunEmergingState@ATurretComponent@@MAEXMABM@Z` | jcc over jmp |
| mismatch | 0x10b180 | `?GetOrientation@ACamera@@UBEABVTQuaternion@Toshi@@XZ` | store+reload |
| mismatch | 0x10b340 | `?SetProjectionCentre@ACamera@@QAEXMM_N@Z` | jcc over jmp |
| mismatch | 0x10b5f0 | `?SetAltitude@ACamera@@QAEXM_N@Z` | 10-byte spill |
| mismatch | 0x10bfb0 | `?MoveUp@ACamera@@IAEXM@Z` | fchs+fadd |
| mismatch | 0x10c630 | `?GetWideScreenMarginInGuiCoords@ACamera@@QBEMXZ` | fdiv const |
| mismatch | 0x10c670 | `?GetWideScreenMargin@ACamera@@QBEMXZ` | fdiv const |
| mismatch | 0x10d740 | `?Interpolate@Camera@ACameraMove@@QAEXABV12@0M@Z` | fchs+fadd |
| mismatch | 0x10dde0 | `?AddKeyToFront@HermiteTransition@ACameraMove@@QAEXABVCamera@2@M@Z` | jcc over jmp |
| mismatch | 0x10e600 | `?QuatSquad@HermiteTransition@ACameraMove@@AAE?AVTQuaternion@Toshi@@ABV34@000M@Z` | fchs+fadd |
| mismatch | 0x10eda0 | `?Set@BlendTransition@ACameraMove@@QAEXPAVTransition@2@0MM@Z` | jcc over jmp |
| mismatch | 0x10fbf0 | `?Set@TimeScaleTransition@ACameraMove@@QAEXPAVTransition@2@M@Z` | jcc over jmp |
| mismatch | 0x10fc20 | `?GetFrameData@TimeScaleTransition@ACameraMove@@UAEXMAAVCamera@2@@Z` | jcc over jmp |
| mismatch | 0x110f40 | `?SetTimeScale@TimeScaleTransition@ACameraMove@@AAEXM@Z` | jcc over jmp |
| mismatch | 0x111e00 | `?GetFrameData@ReverseTransition@ACameraMove@@UAEXMAAVCamera@2@@Z` | fchs+fadd |
| mismatch | 0x113e50 | `?SetFollowDistance@AFollowCamera@@UAEXXZ` | 10-byte spill |
| mismatch | 0x113ec0 | `?LockHorizAngle@AFollowCamera@@UAEXMM_N@Z` | jcc over jmp |
| mismatch | 0x114790 | `?InputPushBackwards@AFreeCamera@@UAEXM@Z` | store+reload |
| mismatch | 0x126d10 | `?OnUpdate@AUnitSelection@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x128090 | `??4AWorldCamera@@UAEABVACamera@@ABV1@@Z` | 10-byte spill |
| mismatch | 0x128ce0 | `?SetRotationFromDirection@AWorldCamera@@AAEX_N@Z` | fchs+fadd, fdiv const |
| mismatch | 0x129bb0 | `??0ABalloonWaypointState@@QAE@AAVAUnit@@AAV?$TNodeList@V?$TNodeWrapper@VAUnit@@@Toshi@@@Toshi@@@Z` | const op const, fdiv const, fistp dword |
| mismatch | 0x12ab30 | `?BalloonRideTooFar@ABalloonWaypointState@@AAE_NXZ` | store+reload |
| mismatch | 0x12ae00 | `?OnActivate@ABuildingCamState@@UAEXXZ` | fdiv const |
| mismatch | 0x12b630 | `?ProcessCommand@ABuildPlacementState@@UAE_NW4eSimJPCommandEnum@AGUICommands@@PAVTGUIWidget@Toshi@@@Z` | store+reload |
| mismatch | 0x1398c0 | `?DoMenuChange@AGameMenuState@@MAEXPAVAGUIMenuItem@@@Z` | fdiv const |
| mismatch | 0x13e250 | `?StartProgress@ALoadSaveState@@SGXM@Z` | jcc over jmp |
| mismatch | 0x13e340 | `?UpdateProgress@ALoadSaveState@@SGXM@Z` | fchs+fadd, jcc over jmp, store+reload |
| mismatch | 0x13e420 | `?FinishProgress@ALoadSaveState@@SGXXZ` | jcc over jmp |
| mismatch | 0x145210 | `?ProcessInput_UserDriveVehicle@AMiniGameState@@MAE_NPBVInputEvent@TInputInterface@Toshi@@PAVAInputMap@@@Z` | 10-byte spill |
| mismatch | 0x145960 | `?DoScopeCameraZoom@AMiniGameState@@IAEXMAAVAScopeCamera@@@Z` | 10-byte spill |
| mismatch | 0x146460 | `?SetScopeZoomLevel@AMiniGameState@@IAEXM_N0@Z` | jcc over jmp |
| mismatch | 0x1467d0 | `?ShootWeapon@AMiniGameState@@MAE_NXZ` | 10-byte spill |
| mismatch | 0x146a20 | `?ReloadWeapon@AMiniGameState@@MAEXXZ` | 10-byte spill |
| mismatch | 0x14c440 | `?GetTimeLeft@AMiniGameState@@IBEMXZ` | fchs+fadd, jcc over jmp |
| mismatch | 0x154e20 | `?IsJeepStationary@AMiniSafariState@@AAE_NXZ` | store+reload |
| mismatch | 0x1557b0 | `?SetState_TakePhoto@AMiniSafariState@@EAEXXZ` | fdiv const |
| mismatch | 0x15b020 | `?ComputePathLength@ASafariLayingState@@QAEMXZ` | 10-byte spill |
| mismatch | 0x15ba50 | `?OnDissolved@AScriptMoveState@@QAE_NPAVADissolveState@@PAVADissolveEvent@2@@Z` | 10-byte spill |
| mismatch | 0x15d610 | `?AttachScopeCamera@ASecurityCameraState@@MAEXXZ` | jcc over jmp |
| mismatch | 0x15da20 | `??0ASelectState@@QAE@V?$TManagedPtr@VAUnitProxy@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x168090 | `??0ATurretControlState@@QAE@V?$TManagedPtr@VAUnitProxy@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x16ca30 | `?GetCurSelectedWallNode@AWallLayingState@@AAEXXZ` | fistp dword, jcc over jmp |
| mismatch | 0x175830 | `?SetSliderField@AGameDialog@@IAEXPAVTGUIWidget@Toshi@@M@Z` | jcc over jmp |
| mismatch | 0x17a6c0 | `?OnUpdate@AUnitBuildingDialog@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x17c130 | `?OnHungerValueChange@AUnitDinosaurDebugDialog@@SG_NPAV1@PAVPGUISliderBar@@PAVTGUIValueChangeEvent@Toshi@@@Z` | fchs+fadd |
| mismatch | 0x17c170 | `?OnThirstValueChange@AUnitDinosaurDebugDialog@@SG_NPAV1@PAVPGUISliderBar@@PAVTGUIValueChangeEvent@Toshi@@@Z` | fchs+fadd |
| mismatch | 0x17f9d0 | `?OnAmbientVolumeValueChange@AWindowsSoundOptionsDialog@@KG_NPAV1@PAVPGUISliderBar@@PAVTGUIValueChangeEvent@Toshi@@@Z` | 10-byte spill |
| mismatch | 0x187250 | `?OnUpdate@AWeatherForecastPopup@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x187930 | `?Connect@ADialogCycleField@@UAEXPAVAGameDialog@@@Z` | jcc over jmp |
| mismatch | 0x187b00 | `?OnValueChange@ADialogCycleField@@SG_NPAV1@PAVPGUISliderBar@@PAVTGUIValueChangeEvent@Toshi@@@Z` | jcc over jmp, store+reload |
| mismatch | 0x188a40 | `?TranslateFloatToInt@ADialogFieldManager@@SGXABVPPropertyValue@@AAV2@@Z` | fistp dword |
| mismatch | 0x1895d0 | `?UpdateImpl@ADialogLabelField@@MAEXABVPPropertyValue@@_N1@Z` | store+reload |
| mismatch | 0x18a540 | `?Connect@ADialogSliderField@@UAEXPAVAGameDialog@@@Z` | jcc over jmp |
| mismatch | 0x18a800 | `?UpdateImpl@ADialogSliderField@@MAEXABVPPropertyValue@@_N1@Z` | jcc over jmp, store+reload |
| mismatch | 0x18f680 | `?OnUpdate@AFossilHuntDialog@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x197a00 | `?OnUpdate@AFossilHuntManager@@MAE_NM@Z` | jcc over jmp |
| mismatch | 0x1a09c0 | `?PrevPage@ADinopediaPopularityDialog@@UAEXXZ` | jcc over jmp |
| mismatch | 0x1a0b10 | `?NextPage@ADinopediaPopularityDialog@@UAEXXZ` | jcc over jmp |
| mismatch | 0x1aabf0 | `?OnUpdate@AHeadOfficePerformanceDialog@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x1abf80 | `?AddTimedFloat@AFloatHudElement@@QAE_NABVTLString@Toshi@@ABVTGUIColour@3@ABVTVector3@3@MM@Z` | jcc over jmp |
| mismatch | 0x1ac080 | `?GUIPaintHandler@AFloatHudElement@@AAE_NPAVTGUIScreen@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x1b31b0 | `?OnTrigger@APopupHudElement@@MAEXM@Z` | jcc over jmp |
| mismatch | 0x1bd280 | `?AdjustPenalty@APhotoAlbum@@QAEXABM_N@Z` | fchs+fadd |
| mismatch | 0x1c0800 | `?GetAccumlatedWeights@APhotoAnalyser@@QAEMXZ` | store+reload |
| mismatch | 0x1c1f10 | `?OnUpdate@APhotoAlbumDialog@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x1c3ad0 | `?SetNewWeather@AAmbientSoundManager@@QAEXW4ESOUNDWEATHER@1@M@Z` | jcc over jmp |
| mismatch | 0x1c3ef0 | `?LoadTerrainSubGroup@AAmbientSoundManager@@AAE_NAAVASoundSetting@1@PAVPProperties@@@Z` | fdiv const |
| mismatch | 0x1c4d00 | `?UpdateLightRainSound@AAmbientSoundManager@@AAEXM@Z` | 10-byte spill, store+reload |
| mismatch | 0x1c5b50 | `?TimeUpdate@ACorporateInfo@@QAEXMM@Z` | jcc over jmp |
| mismatch | 0x1c9b10 | `?GetBreakoutsTotal@AParkInfo@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| mismatch | 0x1c9b60 | `?GetBreakoutsRecent@AParkInfo@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| mismatch | 0x1c9bb0 | `?GetVisFatalityTotal@AParkInfo@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| mismatch | 0x1c9c00 | `?GetVisFatalityRecent@AParkInfo@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| mismatch | 0x1c9c50 | `?GetStaffFatalityTotal@AParkInfo@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| mismatch | 0x1c9ca0 | `?GetStaffFatalityRecent@AParkInfo@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| mismatch | 0x1cb6d0 | `?CanHaveVisitorFatalityMailTime@AParkInfo@@QAE_NM@Z` | store+reload |
| mismatch | 0x1d2550 | `?CheckForNewInteraction@ASteerInteractionManager@@QAE_NPAVASteer@@@Z` | jcc over jmp |
| mismatch | 0x1d4b20 | `?TimeUpdate@AParkStatistics@@QAEXM@Z` | jcc over jmp |
| mismatch | 0x1e1340 | `?RenderTreeList@ATreeManager@@AAEXAAV?$TQList@VATreeNode@ATreeManager@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x1e2a30 | `?SetPosition@AWallUnitNode@@QAEXABVTVector3@Toshi@@@Z` | fistp dword |
| mismatch | 0x1e2ac0 | `?SetFacing@AWallUnitNode@@QAEXABVTVector3@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x1e2c00 | `?SetHealth@AWallUnitNode@@QAEXM@Z` | jcc over jmp |
| mismatch | 0x1e2c40 | `?DecrHealth@AWallUnitNode@@QAEXM@Z` | fchs+fadd, jcc over jmp, store+reload |
| mismatch | 0x1f8320 | `?GetMonth@AWeatherManager@@AAEHM@Z` | fchs+fadd |
| mismatch | 0x1f8c60 | `?InitHeavyRain@AWeatherManager@@AAEXXZ` | fchs+fadd |
| mismatch | 0x1f9eb0 | `?UpdateLightRain@AWeatherManager@@AAEXMW4WEATHERFADE@1@@Z` | fchs+fadd |
| mismatch | 0x1fcca0 | `?RenderLightning@AWeatherManager@@QAEXAAVTPlane@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x200310 | `?Create@ADNAItem@@QAEXABVADinoList@@@Z` | 10-byte spill, jcc over jmp, store+reload |
| mismatch | 0x200530 | `?GetQuality@ADNAItem@@QBE?AW4ItemScore@ADinoConstants@@XZ` | fistp dword, store+reload |
| mismatch | 0x201400 | `?Purchase@ADNAManager@@QAE_NPAVADNAItem@@@Z` | fistp dword |
| mismatch | 0x201750 | `?GetSellPriceDescription@ADNAManager@@QAE?AVTLString@Toshi@@PAVADNAItem@@@Z` | jcc over jmp |
| mismatch | 0x201810 | `?GetSequencingProgress@ADNAManager@@QBEMXZ` | fchs+fadd |
| mismatch | 0x201e90 | `?RemoveOldestItem@ADNAManager@@AAEXAAV?$TNodeList@VADNAItem@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x204b20 | `?AddUnitEvent@AParkEventSystem@@QAEXHV?$TManagedPtr@VAUnitProxy@@@Toshi@@PBVPPropertyValue@@H@Z` | jcc over jmp |
| mismatch | 0x205540 | `?AddEventToFolder@AParkEventSystem@@AAEXPAVAParkEvent@@PAVFolder@1@@Z` | jcc over jmp |
| mismatch | 0x20a1e0 | `?SerialiseResearchList@AResearchManager@@QAE_NAAVASaveData@@PBDAAV?$TNodeList@VAResearchItem@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x21a8e0 | `?SetAddonPosition@ARoadPoint@@AAEXQBHABVTVector3@Toshi@@@Z` | store+reload |
| mismatch | 0x21ddb0 | `?CompareAxis@ASafariNetwork@@AAE_NPAVASafariPoint@@0_N@Z` | jcc over jmp |
| mismatch | 0x21fdc0 | `?GetUserPosition@AInteriorAnimatingPath@@MAEXAAVAUnitBuilding@@AAVAUnit@@AAVAUserData@AInteriorPath@@AAVTVector3@Toshi@@3@Z` | jcc over jmp |
| mismatch | 0x227020 | `?InsertIntoOpenList@ABlockPath@@IAEXPAVABlockPathNode@@@Z` | jcc over jmp |
| mismatch | 0x227900 | `?Initialise@ARoadPath@@QAE_NABVARoadPoint@@E@Z` | 10-byte spill, store+reload |
| mismatch | 0x227d80 | `?Initialise@ARoadPath@@QAE_NABVARoadPoint@@0@Z` | 10-byte spill, store+reload |
| mismatch | 0x228360 | `?InsertIntoOpenList@ARoadPath@@AAEXPAVARoadPathNode@@AAV?$TNodeList@VARoadPathNode@@@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x22be70 | `?CalcAirResistance@AAirSteer@@IAE?AVTVector3@Toshi@@ABV23@MM@Z` | fdiv const |
| mismatch | 0x22d250 | `?AttachRotationArrival@AAirSteer@@IAEXABVTVector3@Toshi@@M@Z` | jcc over jmp |
| mismatch | 0x22fdd0 | `?Imp_Update@ADynamicsSteer@@MAE_NM@Z` | jcc over jmp |
| mismatch | 0x230020 | `?SetVelocity@ADynamicsSteer@@UAEXABVTVector3@Toshi@@@Z` | jcc over jmp, store+reload |
| mismatch | 0x2301b0 | `??0AHelicopterSteer@@QAE@XZ` | fdiv const |
| mismatch | 0x2309c0 | `?Command_Translate@AHelicopterSteer@@UAEXABVTVector2@Toshi@@@Z` | jcc over jmp, store+reload |
| mismatch | 0x231060 | `?GetDistToWaypoint2d@AHelicopterSteer@@IBEMXZ` | fchs+fadd |
| mismatch | 0x231090 | `?AtFlightHeight@AHelicopterSteer@@IBE_NXZ` | jcc over jmp, store+reload |
| mismatch | 0x231120 | `?AngleBetween@AHelicopterSteer@@IBEMABVTVector2@Toshi@@0@Z` | 10-byte spill, store+reload |
| mismatch | 0x233030 | `?DoState_PreTakeoff@AHelicopterSteer@@IAE_NM@Z` | jcc over jmp, store+reload |
| mismatch | 0x233250 | `?ExecCurrState@AHelicopterSteer@@IAEXM@Z` | jcc over jmp |
| mismatch | 0x233b10 | `?GetFlyingHeight@AHelicopterSteer@@QBEMABVTVector3@Toshi@@@Z` | fdiv const, jcc over jmp, store+reload |
| mismatch | 0x233d00 | `?Command_Rotate@AHelicopterSteer@@UAEXM@Z` | jcc over jmp, store+reload |
| mismatch | 0x233d40 | `?Command_Elevate@AHelicopterSteer@@UAEXM@Z` | jcc over jmp, store+reload |
| mismatch | 0x238e00 | `?GetCommandDir@ACreatureSteer@@AAEXAAVTVector3@Toshi@@M@Z` | jcc over jmp |
| mismatch | 0x23d1f0 | `?Imp_Command_SetPushed@ACreatureSteer@@MAE_NABVTVector3@Toshi@@M@Z` | 10-byte spill |
| mismatch | 0x23fc30 | `?ManualSteer@ASafariSteer@@AAEXM@Z` | jcc over jmp |
| mismatch | 0x245290 | `?UpdateTumbleEffect_Integrate@ADynamics@@MAE_NM@Z` | jcc over jmp |
| mismatch | 0x245a40 | `?GetEarlyStopRadius@AKinematicsObstructionArray@@QAEMABVTVector3@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x247210 | `?IsFacingAtDesiredFacing@ASteerKinematics2D@@UAE_NXZ` | store+reload |
| mismatch | 0x248ef0 | `??0ARoadRestAddonInteraction@@QAE@PAVASteerInteractionNode@@PAVASteer@@PAVARoadPoint@@VANamedAnimation@@_NM@Z` | fchs+fadd |
| mismatch | 0x249df0 | `?IsFinished@ASingleAnimInteraction@@UAE_NPAVASteer@@@Z` | jcc over jmp |
| mismatch | 0x24a7f0 | `?Update@ASteerInteractionManager@@QAEXM@Z` | jcc over jmp |
| mismatch | 0x24af70 | `?Imp_FindRayIntersect@AGeom@@UBE_NABVATransform@@ABVTVector3@Toshi@@1MAAVAGeomRayIntersectResult@@@Z` | jcc over jmp |
| mismatch | 0x24fe30 | `??0APrimWallManagerPlugin@@QAE@PAVAWallManager@@@Z` | fchs+fadd |
| mismatch | 0x251660 | `?PlayAnimExplicit@AAnimatableObject@@QAEPBVAAnimationRef@@W4OBJECT_ANIM_STATES@@IMMM_NMMMMM@Z` | jcc over jmp |
| mismatch | 0x2516e0 | `?PlayAnimExplicitInstant@AAnimatableObject@@QAEPBVAAnimationRef@@W4OBJECT_ANIM_STATES@@IMMM_NMMMMM1@Z` | jcc over jmp |
| mismatch | 0x253200 | `?PlayAnims@AAnimatableObject@@AAEHPAVAVisibleUnit@@AAV?$TNodeList@VAAnimationRef@@@Toshi@@H@Z` | jcc over jmp |
| mismatch | 0x253dd0 | `?SetStationaryAnim@AAnimatableObject@@AAEXMAAM@Z` | jcc over jmp |
| mismatch | 0x254090 | `?SetWalkInjuredAnim@AAnimatableObject@@AAEXMAAM@Z` | jcc over jmp |
| mismatch | 0x2564b0 | `?AddAnimBreakpoint@AAnimationState@@QAE_NABVTCString@Toshi@@PAVAAnimBreakpoint@@@Z` | jcc over jmp |
| mismatch | 0x259ec0 | `?Update@ARandomAnimations@@QAEXM@Z` | jcc over jmp |
| mismatch | 0x25afa0 | `?ModifyAnimationParams@AToshiAnimationSystem@@UAE_NAAVAAnimationRef@@PAUAModelInstanceData@@@Z` | jcc over jmp |
| mismatch | 0x25b110 | `?SetAnimTime@AToshiAnimationSystem@@UAE_NPAUAModelInstanceData@@AAVAAnimationRef@@M@Z` | jcc over jmp |
| mismatch | 0x25b320 | `?SetFacingDirect@AToshiAnimationSystem@@UAEXPAUAModelInstanceData@@ABVTVector3@Toshi@@@Z` | store+reload |
| mismatch | 0x265490 | `?SWAF@ANeuralNet@@AAEMM@Z` | jcc over jmp |
| mismatch | 0x266aa0 | `?StoreInputWeights@ASoma@@QAEPAMPAM@Z` | jcc over jmp |
| mismatch | 0x266c30 | `?ComputeDeltaError@ASoma@@QAEMM@Z` | fchs+fadd, store+reload |
| mismatch | 0x2686b0 | `?RemoveAllVibrations@AVibrationManager@@QAEXXZ` | jcc over jmp |
| mismatch | 0x269270 | `?Deserialise@ADinoPerception@@UAE_NAAVASaveData@@@Z` | fchs+fadd |
| mismatch | 0x26e7a0 | `?IsValidDirection@AEnclosureAnalyser@@ABE_NABVTVector3@Toshi@@@Z` | store+reload |
| mismatch | 0x272cd0 | `?OnActivate@AGUIGameHUD@@QAEXXZ` | jcc over jmp |
| mismatch | 0x2789d0 | `?OnUpdate@AGUIRenderObject@@UAE_NM@Z` | jcc over jmp |
| mismatch | 0x278a30 | `?OnRender@AGUIRenderObject@@UAEXM@Z` | jcc over jmp |
| mismatch | 0x2790b0 | `?AddLight@AGUIRenderObject@@QAEHABVTVector3@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x279430 | `?AddLight@AGUIRenderObject@@QAEHABVTVector3@Toshi@@0@Z` | jcc over jmp |
| mismatch | 0x279cd0 | `??0AGUIRenderModel@@QAE@_N0@Z` | fdiv const |
| mismatch | 0x281dc0 | `?Create@AVisitorAllTypes@@AAEXXZ` | jcc over jmp |
| mismatch | 0x284470 | `?StaticUpdate@AVisitorInterface@@SGXM@Z` | fchs+fadd, jcc over jmp |
| mismatch | 0x2846a0 | `?ChooseUnitToDie@AVisitorInterface@@UAE_NPAVAUnit@@@Z` | jcc over jmp |
| mismatch | 0x284a40 | `?StopPanic@AVisitorInterface@@UAEXXZ` | jcc over jmp, store+reload |
| mismatch | 0x285070 | `?GetIconType@AVisitorInterface@@UAE_NAAIAAVTVector3@Toshi@@AAH2AAUAUnitIconNode@@@Z` | fchs+fadd, fdiv const, jcc over jmp, store+reload |
| mismatch | 0x2851a0 | `?GetStats@AVisitorInterface@@UBEXPAW4Statistic@AUnit@@PAMPAIH@Z` | jcc over jmp |
| mismatch | 0x2852b0 | `?GetVisitorSouvenirDesire@AVisitorInterface@@QAEMXZ` | jcc over jmp, store+reload |
| mismatch | 0x2853a0 | `?IsAnyDriveVeryHigh@AVisitorInterface@@QBE_NXZ` | jcc over jmp |
| mismatch | 0x2853f0 | `?VisitorSeenNewDinoEffect@AVisitorInterface@@QAEXXZ` | jcc over jmp |
| mismatch | 0x285570 | `?ApplyAestheticBoost@AVisitorInterface@@QAEXM@Z` | store+reload |
| mismatch | 0x285c70 | `?ConsiderBuildingAttraction@AVisitorInterface@@QAEMAAVAVisComponent@@@Z` | 10-byte spill, jcc over jmp, store+reload |
| mismatch | 0x285df0 | `?VisitorAcceptsDriveBuildingAttraction@AVisitorInterface@@QAEMAAVAVisComponent@@W4VisitorDrive@1@M@Z` | 10-byte spill, fdiv const, jcc over jmp, store+reload |
| mismatch | 0x286020 | `?GetShortTimeInParkModifier@AVisitorInterface@@QAEMXZ` | fchs+fadd, jcc over jmp, store+reload |
| mismatch | 0x286ce0 | `?UnitHasExitedBuilding@AVisitorInterface@@UAEXAAVAUnit@@W4LeaveBuildingReason@2@@Z` | jcc over jmp, store+reload |
| mismatch | 0x286da0 | `?GetCrowdNoiseScore@AVisitorInterface@@SGMXZ` | fdiv const, jcc over jmp, store+reload |
| mismatch | 0x2879f0 | `?GetAutoWalkSpeedModifier@AVisitorInterface@@MAEMXZ` | 10-byte spill, store+reload |
| mismatch | 0x287a70 | `?GetAutoRunSpeedModifier@AVisitorInterface@@MAEMXZ` | 10-byte spill, store+reload |
| mismatch | 0x288ef0 | `?GetDriveStateThought@AVisitorInterface@@AAE?AW4VisitorThoughts@AVisitorData@@W423@@Z` | jcc over jmp |
| mismatch | 0x28c690 | `?SetVolume@AServoMotor@@QAEXABM@Z` | jcc over jmp |
| mismatch | 0x28e280 | `?SetVolume@ASoundManager@@QAE_NHM@Z` | jcc over jmp |
| mismatch | 0x295360 | `?ShowObjectiveMessage@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x297b20 | `?SetupRequiredSpecies@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x298240 | `?SetDinoDNA@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x2982e0 | `?SetAllSpeciesDinoDNA@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x298ce0 | `?SetRandomDinosToState@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x299410 | `?GetCurrentProfit@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x299dc0 | `?GetElapsedTime@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x29a860 | `?AccumulateStatistic@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword, store+reload |
| mismatch | 0x29a8f0 | `?SetStatistic@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword, store+reload |
| mismatch | 0x29b420 | `?FindUnitType@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x29b780 | `?StartMiniGame@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x29dda0 | `?SetObjectiveScore@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x29e470 | `?SysInternalGetParamVarFn@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| mismatch | 0x29ef80 | `?ParamToString@AMission@@ABEXABVAParam@@AAVTWString@Toshi@@@Z` | fistp dword, store+reload |
| mismatch | 0x2a7e30 | `?ParseAssignment@AMissionParser@@IAE_NPAPAUAMissionFSMAction@@@Z` | fistp dword |
| mismatch | 0x2d01c0 | `?CreateMistParticles@AParticleSystem@@QAEPAVAMistParticles@@ABVTVector3@Toshi@@MMM@Z` | jcc over jmp |
| mismatch | 0x2d0350 | `?CreateClouds@AParticleSystem@@QAEPAVACloudParticles@@ABVTVector3@Toshi@@MM@Z` | jcc over jmp |
| mismatch | 0x2d0430 | `?CreateDebris@AParticleSystem@@QAEPAVADebrisParticles@@ABVTVector3@Toshi@@00W4DEBRIS@1@0M@Z` | jcc over jmp |
| mismatch | 0x2d0980 | `?CreatePuffCloudParticles@AParticleSystem@@QAEPAVAPuffCloudParticles@@ABVTVector3@Toshi@@M_N@Z` | jcc over jmp |
| mismatch | 0x2d0ca0 | `?CreateFireDisaster@AParticleSystem@@QAEPAVAFireDisasterParticles@@ABVTVector3@Toshi@@@Z` | jcc over jmp |
| mismatch | 0x2d5840 | `?Update@ABINKMoviePlayer@Toshi@@UAE_NM@Z` | jcc over jmp |
| limited | 0x66640 | `?GetNormalisedFuelLeft@ASafariSteer@@QAEMXZ` | jcc over jmp, store+reload |
| limited | 0x68540 | `?GetMaxSpeed@AAirSteer@@IAEMXZ` | 10-byte spill |
| limited | 0x695b0 | `?GetCommonRatingFromWorth@ADinoInfo@@QBEMXZ` | fchs+fadd, fdiv const, store+reload |
| limited | 0x6da20 | `?GetVariableAsFloat@AAutoLoadingData@@QBEMH@Z` | store+reload |
| limited | 0x6dc00 | `?GetInt32@AParam@@QBEHXZ` | fistp dword |
| limited | 0x72ef0 | `?ProfileBegin@ALoadTimeProfiler@@QAEXABVTCString@Toshi@@0@Z` | jcc over jmp |
| limited | 0x72fe0 | `?ProfileEnd@ALoadTimeProfiler@@QAEXXZ` | fchs+fadd |
| limited | 0x7f6d0 | `?GetValue@ASaveData@@QAE_NPBDAAM@Z` | jcc over jmp |
| limited | 0x838b0 | `?InputRotateDown@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| limited | 0x838f0 | `?InputRotateUp@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| limited | 0x83930 | `?InputRotateRight@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| limited | 0x83970 | `?InputRotateLeft@ATacMapCamera@@UAEXM@Z` | jcc over jmp |
| limited | 0x8d620 | `?ConstDefaultPitch@ADebugCamera@@UBEMXZ` | fdiv const |
| limited | 0x9c460 | `?GetLengthDiv2@APrimCapsule@@QBEMXZ` | fdiv const |
| limited | 0xa9850 | `?IsAwayFromFlock@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xa9900 | `?CanFlock@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | jcc over jmp, store+reload |
| limited | 0xaa2c0 | `?PushTarget@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | fchs+fadd |
| limited | 0xab930 | `?SetSpeedDirect@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xab9a0 | `?SetSpeedModifier@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xab9f0 | `?SetSpeedModifierWalk@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xabce0 | `?SeekRandomPointInsideTerritory@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xacfb0 | `?SetMass@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xada40 | `?StopLoopingSound@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | fistp dword |
| limited | 0xadd00 | `?IsFacingTarget@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xadfe0 | `?IsFacingOppositeTargetsFacing@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xae200 | `?IsUnitInsideTerritory@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xaedb0 | `?SetVisibility@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xb1eb0 | `?SetLookSpeed@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | store+reload |
| limited | 0xb2760 | `?SetVariable@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | 10-byte spill, store+reload |
| limited | 0xb9010 | `?IAmLarge@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | jcc over jmp, store+reload |
| limited | 0xb9070 | `?IAmSmall@AActiveUnit@@QAE?AVAParam@@ABVAParams@@@Z` | jcc over jmp, store+reload |
| limited | 0xc9000 | `?GetHealthRatio@AUnitBuilding@@QAEMXZ` | store+reload |
| limited | 0xceb60 | `?DecreaseRampageTime@AUnitDinosaur@@QAE_NM@Z` | fchs+fadd, jcc over jmp, store+reload |
| limited | 0xd3ad0 | `?GetWagesPerMonth@AStaffController@@QAEHXZ` | fistp dword |
| limited | 0xd3c00 | `?Serialise@AUnitRoadBuilding@@UAE_NAAVASaveData@@@Z` | fdiv const |
| limited | 0xd3c70 | `?Deserialise@AUnitRoadBuilding@@UAE_NAAVASaveData@@@Z` | fdiv const |
| limited | 0xebbf0 | `?GetMonthlyCost@AStaffController@@QAEXAAVPPropertyValue@@@Z` | fistp dword |
| limited | 0xef140 | `?AddSatChange@ACommonBuildingComponent@@QAEXM@Z` | fchs+fadd |
| limited | 0xfcbf0 | `?SetInitialJeepOrientation@AVisSafariComponent@@QAEXXZ` | fdiv const |
| limited | 0xffc40 | `?Initialise@AVisViewingComponent@@UAEXAAVAUnit@@PBVPProperties@@@Z` | fdiv const |
| limited | 0x1090b0 | `?CanFireGun@ATurretComponent@@IAE_NXZ` | jcc over jmp |
| limited | 0x10b260 | `?SetFocalPoint@ACamera@@QAEXABVTVector3@Toshi@@_N@Z` | fchs+fadd |
| limited | 0x10b640 | `?SetPitch@ACamera@@QAEXM_N@Z` | 10-byte spill |
| limited | 0x10c6f0 | `?SetFieldOfViewDegrees@ACamera@@QAEXM@Z` | fdiv const |
| limited | 0x114320 | `?ConstMaxPitch@AFollowCamera@@UBEMXZ` | jcc over jmp |
| limited | 0x114410 | `?InputRotateRight@AFollowCamera@@UAEXM@Z` | jcc over jmp |
| limited | 0x114470 | `?InputPushLeft@AFollowCamera@@UAEXM@Z` | jcc over jmp |
| limited | 0x120140 | `?OnUpdate@ATarget@@UAE_NM@Z` | jcc over jmp |
| limited | 0x122ec0 | `?AddUIFootPrint@ATerrainSelection@@QAEXIIW4eUIRot@1@MABVTVector3@Toshi@@PAVTMaterial@4@@Z` | jcc over jmp |
| limited | 0x147420 | `?NearestTarget@AMiniGameState@@IBEPAVTarget@1@XZ` | jcc over jmp |
| limited | 0x14c3e0 | `?TimePenalty@AMiniGameState@@MAEXM@Z` | fchs+fadd |
| limited | 0x1558e0 | `?SetState_Shoot@AMiniSafariState@@EAEXXZ` | fdiv const |
| limited | 0x1c5b20 | `?GetCurrentCEO@ACorporateInfo@@QBE?AW4INGENCEO@1@XZ` | jcc over jmp |
| limited | 0x1d5960 | `?Deserialise@AParkTime@@QAE_NAAVASaveData@@@Z` | fchs+fadd, jcc over jmp, store+reload |
| limited | 0x1eecc0 | `?ConvertEnumDirToVector@AWallManager@@AAEXW4eWallDirEnum@@AAVTVector3@Toshi@@@Z` | jcc over jmp |
| limited | 0x1fcce0 | `?GetWindStrengthAsMag@AWeatherManager@@QAEMXZ` | jcc over jmp |
| limited | 0x1fcd40 | `?GetWeatherInterp@AWeatherManager@@QAEMXZ` | jcc over jmp |
| limited | 0x2052d0 | `?AddEvent@AParkEventSystem@@AAEXPAVAParkEvent@@@Z` | jcc over jmp |
| limited | 0x21d050 | `?GetRoadPoint@ASafariNetwork@@QAEPAVASafariPoint@@VTVector2@Toshi@@_N@Z` | fchs+fadd, jcc over jmp, store+reload |
| limited | 0x2234d0 | `?GetPathEndPosition@AInteriorPath@@QAEXAAVAUnitBuilding@@AAVTVector3@Toshi@@1@Z` | fchs+fadd |
| limited | 0x224240 | `?GetTimeToEnd@AInteriorPath@@QAEMAAVAUserData@1@@Z` | fchs+fadd |
| limited | 0x231ba0 | `?SetState_FlyToTarget_Strafe@AHelicopterSteer@@IAEXXZ` | fdiv const, jcc over jmp, store+reload |
| limited | 0x231c70 | `?SetState_FlyToOffsetTarget@AHelicopterSteer@@IAEXXZ` | fdiv const, jcc over jmp, store+reload |
| limited | 0x231d40 | `?SetState_Takeoff@AHelicopterSteer@@IAEXXZ` | fdiv const, jcc over jmp, store+reload |
| limited | 0x231e10 | `?SetState_FlyToWaypoint@AHelicopterSteer@@IAEXXZ` | fdiv const, jcc over jmp, store+reload |
| limited | 0x231fd0 | `?SetState_FlyToFlightHeight@AHelicopterSteer@@IAEXXZ` | fdiv const, jcc over jmp, store+reload |
| limited | 0x233910 | `?OverWaypoint@AHelicopterSteer@@IBE_NXZ` | store+reload |
| limited | 0x244210 | `?GetSpeedFromModifier@ASteer@@UAEMM@Z` | store+reload |
| limited | 0x245570 | `?SetFriction@ADynamics@@QAEXABM@Z` | fchs+fadd |
| limited | 0x24c9c0 | `?Set@AGeomRayIntersectResult@@QAEXPBVAGeom@@M@Z` | jcc over jmp |
| limited | 0x25d190 | `?UpdateDefecate@ADinoBehaviourLOD@@AAEXPAVAActiveUnit@@@Z` | fchs+fadd |
| limited | 0x25fcf0 | `??4AParam@@QAEAAV0@ABVPPropertyValue@@@Z` | 10-byte spill |
| limited | 0x264890 | `?SetWeight@AAxon@@QAEMM@Z` | jcc over jmp |
| limited | 0x2652c0 | `?Compute@ANeuralNet@@QAEXPAM0@Z` | jcc over jmp |
| limited | 0x272d90 | `?SetHintMessage@AGUIGameHUD@@QAEXVTLString@Toshi@@M@Z` | 10-byte spill, jcc over jmp, store+reload |
| limited | 0x2861a0 | `?CanCheckForSteerInteraction@AVisitorInterface@@UAE_NXZ` | jcc over jmp |
| limited | 0x295450 | `?ShowObjectiveTip@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x295870 | `?SetObjectiveStatus@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x2958e0 | `?GetObjectiveStatus@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x295fe0 | `?SetHintFlag@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x296040 | `?ClearHintFlag@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x2967d0 | `?StartTimer@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword, store+reload |
| limited | 0x296850 | `?HasTimerElapsed@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x296910 | `?StartMissionTimer@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | store+reload |
| limited | 0x2969a0 | `?GetStatistic@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword, jcc over jmp |
| limited | 0x296b80 | `?SendWeather@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x298740 | `?GetDinoTypeCount@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x299180 | `?GetVisitorSatisfaction@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x299340 | `?SetAllVisitorFlags@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x299ce0 | `?GetParkMode@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x299e70 | `?SetCPHIL@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | store+reload |
| limited | 0x29b100 | `?SetBuildingArrowTop@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29b320 | `?IsUnitDead@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29b8b0 | `?TriggerConditionMet@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29b9b0 | `?SetCurrentMiniGameParamList@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29ba10 | `?SetDefaultMiniGameParamList@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c100 | `?GetDinoTypeCountInArea@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c1b0 | `?SetAreaTriggerColour@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c570 | `?IsUnitBeingRescued@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c660 | `?IsUnitRescued@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c750 | `?ForceLeavePark@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c830 | `?IsJeepAtDepot@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29c920 | `?IsJeepDestroyed@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29cdd0 | `?SetUnitUserControlEnable@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29d370 | `?SetJeepsAvailable@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29d4c0 | `?SetJeepsRemaining@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29dd40 | `?SetMaximumPhotos@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
| limited | 0x29e3e0 | `?SysInternalSystemActiveFn@AMission@@QAE?AVAParam@@ABVAParams@@AAV3@@Z` | fistp dword |
