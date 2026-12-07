Scriptname ETHOS_MCM extends SKI_ConfigBase

Import ETHOS_Statistics
Import ETHOS_Overlays

; =========================================================
; GLOBALS
; =========================================================

GlobalVariable Property ETHOS_Value Auto
GlobalVariable Property ETHOS_StatisticsEnabled Auto
GlobalVariable Property ETHOS_OverlayEnabled Auto
GlobalVariable Property ETHOS_GoodColor Auto
GlobalVariable Property ETHOS_EvilColor Auto
GlobalVariable Property ETHOS_RewardEnabled Auto

Float lastEthosValue

; =========================================================
; VERSION
; =========================================================

Int Function GetVersion()
	return 11
EndFunction

Event OnConfigInit()
	BuildPages()
EndEvent

Event OnVersionUpdate(Int newVersion)
	BuildPages()
	ForcePageReset()
EndEvent

Function BuildPages()
	Pages = new String[4]
	Pages[0] = "Overview"
	Pages[1] = "Statistics"
	Pages[2] = "Settings"
	Pages[3] = "Debug"
EndFunction

; =========================================================
; OPTION IDS
; =========================================================

Int OID_Settings_EnableStats
Int OID_Settings_EnableOverlay
Int OID_Settings_FaceOverlay
Int OID_Settings_EnableReward
Int OID_Settings_ResetStats

Int OID_Color_Good
Int OID_Color_Evil

Int OID_Debug_EthosSlider
Int OID_Debug_ForceUpdate

Int OID_Phase1
Int OID_Phase2
Int OID_Phase3
Int OID_Phase4
Int OID_Phase5
Int OID_Phase6
Int OID_Phase7
Int OID_Phase8

Int OID_Phase9
Int OID_Phase10
Int OID_Phase11
Int OID_Phase12
Int OID_Phase13
Int OID_Phase14
Int OID_Phase15
Int OID_Phase16

; =========================================================
; STAT IDS (ALLE)
; =========================================================

Int Property STAT_TotalKills = 0 AutoReadOnly
Int Property STAT_TheftsCommitted = 1 AutoReadOnly

Int Property STAT_BanditsKilled = 2 AutoReadOnly
Int Property STAT_ForswornKilled = 3 AutoReadOnly
Int Property STAT_VampiresKilled = 4 AutoReadOnly
Int Property STAT_WarlocksKilled = 5 AutoReadOnly
Int Property STAT_NecromancersKilled = 6 AutoReadOnly
Int Property STAT_GuardsKilled = 7 AutoReadOnly
Int Property STAT_CiviliansKilled = 8 AutoReadOnly

Int Property STAT_DraugrKilled = 9 AutoReadOnly
Int Property STAT_SkeletonsKilled = 10 AutoReadOnly
Int Property STAT_DragonPriestsKilled = 11 AutoReadOnly

Int Property STAT_FalmerKilled = 12 AutoReadOnly
Int Property STAT_ChaurusKilled = 13 AutoReadOnly
Int Property STAT_SpidersKilled = 14 AutoReadOnly

Int Property STAT_TrollsKilled = 15 AutoReadOnly
Int Property STAT_GiantsKilled = 16 AutoReadOnly
Int Property STAT_SabreCatsKilled = 17 AutoReadOnly
Int Property STAT_IceWraithsKilled = 18 AutoReadOnly

Int Property STAT_SpriggansKilled = 19 AutoReadOnly
Int Property STAT_HagravensKilled = 20 AutoReadOnly

Int Property STAT_DremoraKilled = 21 AutoReadOnly
Int Property STAT_AtronachsKilled = 22 AutoReadOnly

Int Property STAT_DragonsKilled = 23 AutoReadOnly
Int Property STAT_WerewolvesKilled = 24 AutoReadOnly

Int Property STAT_AnimalsKilled = 25 AutoReadOnly
Int Property STAT_ChickensRabbitsKilled = 26 AutoReadOnly
Int Property STAT_DogsKilled = 27 AutoReadOnly
Int Property STAT_FoxesKilled = 28 AutoReadOnly
Int Property STAT_DeerKilled = 29 AutoReadOnly
Int Property STAT_GoatsKilled = 30 AutoReadOnly
Int Property STAT_CowsKilled = 31 AutoReadOnly
Int Property STAT_HorsesKilled = 32 AutoReadOnly

; =========================================================
; PAGE RESET
; =========================================================

Event OnPageReset(String page)

	SetCursorFillMode(TOP_TO_BOTTOM)
	lastEthosValue = ETHOS_Value.GetValue()

	If page == "" || page == "Overview"
		DrawOverview()
		Return
	EndIf

	If page == "Statistics"
		DrawStatistics()
		Return
	EndIf

	If page == "Settings"
		DrawSettings()
		Return
	EndIf

	If page == "Debug"
		DrawDebug()
		Return
	EndIf

EndEvent

; =========================================================
; OVERVIEW
; =========================================================

Function DrawOverview()

	SetTitleText("ETHOS")

	AddHeaderOption("Overview")

	AddTextOption("Current ETHOS", GetEthosValue())
	AddTextOption("Total kills", GetStat(STAT_TotalKills))
	AddTextOption("Thefts committed", GetStat(STAT_TheftsCommitted))
	AddTextOption("Statistics enabled", GetEnabledText(IsStatsEnabled()))

EndFunction

; =========================================================
; STATISTICS
; =========================================================

Function DrawStatistics()

	SetTitleText("ETHOS")

	AddHeaderOption("Humans")
	AddTextOption("Bandits", GetStat(STAT_BanditsKilled))
	AddTextOption("Forsworn", GetStat(STAT_ForswornKilled))
	AddTextOption("Vampires", GetStat(STAT_VampiresKilled))
	AddTextOption("Warlocks", GetStat(STAT_WarlocksKilled))
	AddTextOption("Necromancers", GetStat(STAT_NecromancersKilled))
	AddTextOption("Guards", GetStat(STAT_GuardsKilled))
	AddTextOption("Civilians", GetStat(STAT_CiviliansKilled))

	AddHeaderOption("Undead")
	AddTextOption("Draugr", GetStat(STAT_DraugrKilled))
	AddTextOption("Skeletons", GetStat(STAT_SkeletonsKilled))
	AddTextOption("Dragon Priests", GetStat(STAT_DragonPriestsKilled))

	AddHeaderOption("Creatures")
	AddTextOption("Falmer", GetStat(STAT_FalmerKilled))
	AddTextOption("Chaurus", GetStat(STAT_ChaurusKilled))
	AddTextOption("Spiders", GetStat(STAT_SpidersKilled))
	AddTextOption("Trolls", GetStat(STAT_TrollsKilled))
	AddTextOption("Giants", GetStat(STAT_GiantsKilled))
	AddTextOption("Sabre Cats", GetStat(STAT_SabreCatsKilled))
	AddTextOption("Ice Wraiths", GetStat(STAT_IceWraithsKilled))
	AddTextOption("Spriggans", GetStat(STAT_SpriggansKilled))
	AddTextOption("Hagravens", GetStat(STAT_HagravensKilled))
	AddTextOption("Dremora", GetStat(STAT_DremoraKilled))
	AddTextOption("Atronachs", GetStat(STAT_AtronachsKilled))
	AddTextOption("Dragons", GetStat(STAT_DragonsKilled))
	AddTextOption("Werewolves", GetStat(STAT_WerewolvesKilled))

	AddHeaderOption("Animals")
	AddTextOption("Animals total", GetStat(STAT_AnimalsKilled))
	AddTextOption("Chickens/Rabbits", GetStat(STAT_ChickensRabbitsKilled))
	AddTextOption("Dogs", GetStat(STAT_DogsKilled))
	AddTextOption("Foxes", GetStat(STAT_FoxesKilled))
	AddTextOption("Deer", GetStat(STAT_DeerKilled))
	AddTextOption("Goats", GetStat(STAT_GoatsKilled))
	AddTextOption("Cows", GetStat(STAT_CowsKilled))
	AddTextOption("Horses", GetStat(STAT_HorsesKilled))

	AddHeaderOption("Crime")
	AddTextOption("Thefts", GetStat(STAT_TheftsCommitted))

EndFunction

; =========================================================
; SETTINGS
; =========================================================

Function DrawSettings()

	SetTitleText("ETHOS")

	AddHeaderOption("Settings")

	OID_Settings_EnableStats = AddToggleOption("Enable statistics", IsStatsEnabled())
	OID_Settings_EnableOverlay = AddToggleOption("Enable overlays", IsOverlayEnabled())
	OID_Settings_FaceOverlay = AddToggleOption("Overlay on the face", IsFaceOverlayEnabled())
	OID_Settings_EnableReward = AddToggleOption("Enable rewards", IsRewardEnabled())

	OID_Settings_ResetStats = AddTextOption("Reset statistics", "Execute")

	Int ethos = ETHOS_Value.GetValue() as Int

	If ethos >= 300
		AddHeaderOption("Good Colors")
		OID_Color_Good = AddMenuOption("Good color", GetGoodColorName())
	EndIf

	If ethos <= -300
		AddHeaderOption("Evil Colors")
		OID_Color_Evil = AddMenuOption("Evil color", GetEvilColorName())
	EndIf

EndFunction

; =========================================================
; DEBUG
; =========================================================

Function DrawDebug()

	SetTitleText("ETHOS DEBUG")

	Int ethos = Math.Floor(ETHOS_Value.GetValue()) as Int

	OID_Debug_EthosSlider = AddSliderOption("Set ETHOS Value", ethos, "{0}")

	AddTextOption("Current Value", "" + ethos)

	OID_Debug_ForceUpdate = AddTextOption("Force Update", "Execute")

	AddHeaderOption("GOOD (1-8)")

	OID_Phase1 = AddTextOption("Phase 1", "Apply")
	OID_Phase2 = AddTextOption("Phase 2", "Apply")
	OID_Phase3 = AddTextOption("Phase 3", "Apply")
	OID_Phase4 = AddTextOption("Phase 4", "Apply")
	OID_Phase5 = AddTextOption("Phase 5", "Apply")
	OID_Phase6 = AddTextOption("Phase 6", "Apply")
	OID_Phase7 = AddTextOption("Phase 7", "Apply")
	OID_Phase8 = AddTextOption("Phase 8", "Apply")

	AddHeaderOption("EVIL (9-16)")

	OID_Phase9  = AddTextOption("Phase 9",  "Apply")
	OID_Phase10 = AddTextOption("Phase 10", "Apply")
	OID_Phase11 = AddTextOption("Phase 11", "Apply")
	OID_Phase12 = AddTextOption("Phase 12", "Apply")
	OID_Phase13 = AddTextOption("Phase 13", "Apply")
	OID_Phase14 = AddTextOption("Phase 14", "Apply")
	OID_Phase15 = AddTextOption("Phase 15", "Apply")
	OID_Phase16 = AddTextOption("Phase 16", "Apply")

EndFunction

; =========================================================
; SLIDER
; =========================================================

Event OnOptionSliderOpen(Int option)

	If option == OID_Debug_EthosSlider
		SetSliderDialogStartValue(ETHOS_Value.GetValue())
		SetSliderDialogDefaultValue(0.0)
		SetSliderDialogRange(-500.0, 500.0)
		SetSliderDialogInterval(1.0)
	EndIf

EndEvent

Event OnOptionSliderAccept(Int option, Float value)

	If option == OID_Debug_EthosSlider
		ETHOS_Value.SetValue(value)
		lastEthosValue = value
		ForceOverlayUpdate()
	EndIf

EndEvent

; =========================================================
; COLOR MENU
; =========================================================

Event OnOptionMenuOpen(Int option)

	If option == OID_Color_Good
		SetMenuDialogOptions(GetGoodColors())
		SetMenuDialogStartIndex((ETHOS_GoodColor.GetValue() as Int) - 1)
	EndIf

	If option == OID_Color_Evil
		SetMenuDialogOptions(GetEvilColors())
		SetMenuDialogStartIndex((ETHOS_EvilColor.GetValue() as Int) - 5)
	EndIf

EndEvent

Event OnOptionMenuAccept(Int option, Int index)

	If option == OID_Color_Good
		ETHOS_GoodColor.SetValue(index + 1)
		ForceOverlayUpdate()
	EndIf

	If option == OID_Color_Evil
		ETHOS_EvilColor.SetValue(index + 5)
		ForceOverlayUpdate()
	EndIf

EndEvent

; =========================================================
; OPTION SELECT
; =========================================================

Event OnOptionSelect(Int option)

	If option == OID_Settings_EnableStats
		ToggleStatistics()
	EndIf

	If option == OID_Settings_EnableOverlay
		ToggleOverlay()
	EndIf

	If option == OID_Settings_FaceOverlay
		GlobalVariable face = Game.GetFormFromFile(0x816, "ETHOS.esp") as GlobalVariable
		If face
			face.SetValue((!IsFaceOverlayEnabled()) as Int)
			SetToggleOptionValue(OID_Settings_FaceOverlay, IsFaceOverlayEnabled())
			ForceOverlayUpdate()
		EndIf
	EndIf

	If option == OID_Settings_EnableReward
		ToggleReward()
	EndIf

	If option == OID_Settings_ResetStats
		ETHOS_Statistics.ResetStats()
	EndIf

	If option == OID_Debug_ForceUpdate
		ForceOverlayUpdate()
	EndIf

	If option == OID_Phase1
		ApplyPhase(1)
	EndIf

	If option == OID_Phase2
		ApplyPhase(2)
	EndIf

	If option == OID_Phase3
		ApplyPhase(3)
	EndIf

	If option == OID_Phase4
		ApplyPhase(4)
	EndIf

	If option == OID_Phase5
		ApplyPhase(5)
	EndIf

	If option == OID_Phase6
		ApplyPhase(6)
	EndIf

	If option == OID_Phase7
		ApplyPhase(7)
	EndIf

	If option == OID_Phase8
		ApplyPhase(8)
	EndIf

	If option == OID_Phase9
		ApplyPhase(9)
	EndIf

	If option == OID_Phase10
		ApplyPhase(10)
	EndIf

	If option == OID_Phase11
		ApplyPhase(11)
	EndIf

	If option == OID_Phase12
		ApplyPhase(12)
	EndIf

	If option == OID_Phase13
		ApplyPhase(13)
	EndIf

	If option == OID_Phase14
		ApplyPhase(14)
	EndIf

	If option == OID_Phase15
		ApplyPhase(15)
	EndIf

	If option == OID_Phase16
		ApplyPhase(16)
	EndIf

EndEvent

; =========================================================
; OVERLAY CORE
; =========================================================

Function ApplyPhase(Int phase)
	; debug preview: jumps the ETHOS value into the middle of the chosen step (1-8 good, 9-16 evil) and applies it
	Float v = 75.0 + 50.0 * phase
	If phase > 8
		v = -(75.0 + 50.0 * (phase - 8))
	EndIf
	ETHOS_Value.SetValue(v)
	ETHOS_Overlays.Apply()
	Debug.Notification("ETHOS preview: " + (v as Int))
EndFunction

Function ForceOverlayUpdate()
	ETHOS_Overlays.Apply()
EndFunction

Int Function GetPhaseFromValue(Int val)

	Int absVal

	If val < 0
		absVal = -val
	Else
		absVal = val
	EndIf

	If absVal < 100
		Return 0
	EndIf

	Int phase = absVal / 100

	If phase > 16
		phase = 16
	EndIf

	Return phase

EndFunction

Int Function GetCurrentColor()

	If ETHOS_Value.GetValue() >= 0
		Return ETHOS_GoodColor.GetValue() as Int
	Else
		Return ETHOS_EvilColor.GetValue() as Int
	EndIf

EndFunction

; =========================================================
; HELPERS
; =========================================================

Bool Function IsStatsEnabled()
	Return ETHOS_StatisticsEnabled.GetValue() > 0
EndFunction

; face overlay switch (ETHOS_FaceOverlay 0x816); off = only body, hands and feet
Bool Function IsFaceOverlayEnabled()
	GlobalVariable face = Game.GetFormFromFile(0x816, "ETHOS.esp") as GlobalVariable
	Return !face || face.GetValue() != 0.0
EndFunction

Bool Function IsOverlayEnabled()
	Return ETHOS_OverlayEnabled.GetValue() > 0
EndFunction

Bool Function IsRewardEnabled()
	Return ETHOS_RewardEnabled.GetValue() > 0
EndFunction

Function ToggleStatistics()
	If IsStatsEnabled()
		ETHOS_StatisticsEnabled.SetValue(0)
	Else
		ETHOS_StatisticsEnabled.SetValue(1)
	EndIf
EndFunction

Function ToggleOverlay()
	If IsOverlayEnabled()
		ETHOS_OverlayEnabled.SetValue(0)
	Else
		ETHOS_OverlayEnabled.SetValue(1)
	EndIf

	ForceOverlayUpdate()

EndFunction

Function ToggleReward()
	If IsRewardEnabled()
		ETHOS_RewardEnabled.SetValue(0)
	Else
		ETHOS_RewardEnabled.SetValue(1)
	EndIf
EndFunction

String Function GetEnabledText(Bool enabled)
	If enabled
		Return "Enabled"
	EndIf
	Return "Disabled"
EndFunction

String Function GetEthosValue()
	Return "" + (ETHOS_Value.GetValue() as Int)
EndFunction

String Function GetStat(Int id)
	Return "" + ETHOS_Statistics.GetStat(id)
EndFunction

; =========================================================
; COLORS
; =========================================================

String[] Function GetGoodColors()
	String[] c = new String[4]
	c[0] = "White"
	c[1] = "Gold"
	c[2] = "Blue"
	c[3] = "Green"
	Return c
EndFunction

String[] Function GetEvilColors()
	String[] c = new String[4]
	c[0] = "Red"
	c[1] = "Purple"
	c[2] = "Black"
	c[3] = "Orange"
	Return c
EndFunction

String Function GetGoodColorName()
	Int i = ETHOS_GoodColor.GetValue() as Int
	String[] c = GetGoodColors()
	If i > 0 && i <= c.Length
		Return c[i - 1]
	EndIf
	Return "Unknown"
EndFunction

String Function GetEvilColorName()
	Int i = ETHOS_EvilColor.GetValue() as Int - 4
	String[] c = GetEvilColors()
	If i > 0 && i <= c.Length
		Return c[i - 1]
	EndIf
	Return "Unknown"
EndFunction