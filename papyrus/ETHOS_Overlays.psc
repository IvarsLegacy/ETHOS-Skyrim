Scriptname ETHOS_Overlays Hidden
{ETHOS overlays (rewritten by Claude 2026-12-07). One full, ordered apply from the current ETHOS value.
The DLL still calls Remove/SetTexture/SetColor/SetPhase separately and in no fixed order - each of them now runs the
same complete Apply(), so the last one always leaves the right result. ETHOS uses a fixed overlay slot (the last one
of each body part) instead of searching for a free slot, so overlapping calls can't grab two slots.}

String Function TexGood() Global
	Return "textures\\ethos overlays\\symbol.dds"
EndFunction

String Function TexEvil() Global
	Return "textures\\ethos overlays\\vains.dds"
EndFunction

String Function TexDefault() Global
	Return "actors\\character\\overlays\\default.dds"
EndFunction

GlobalVariable Function G(Int id) Global
	Return Game.GetFormFromFile(id, "ETHOS.esp") as GlobalVariable
EndFunction

Float Function Value() Global
	GlobalVariable g = G(0x800)
	If g
		Return g.GetValue()
	EndIf
	Return 0.0
EndFunction

; ---------------------------------------------------------------- old entry points (DLL, MCM)
; The DLL fires SetTexture/SetColor/SetPhase at the same time (or only Remove in the neutral range). All of them redo
; the overlays; only SetPhase and Remove - which never come together - also handle horns and halo, so two calls can't
; add or remove the item against each other.
Function Remove() Global
	ApplyAll(True)
EndFunction

Function SetTexture(Int textureCode) Global
	ApplyAll(False)
EndFunction

Function SetColor(Int colorCode) Global
	ApplyAll(False)
EndFunction

Function SetPhase(Int phaseCode) Global
	ApplyAll(True)
EndFunction

; ---------------------------------------------------------------- levels
; 0 below 100 (neutral, no overlay); 1..8 in steps of 50 up to 450+ (ETHOS range is -500..500)
Int Function Level(Float v) Global
	Float a = v
	If a < 0.0
		a = -a
	EndIf
	If a < 100.0
		Return 0
	EndIf
	Int lvl = 1 + Math.Floor((a - 100.0) / 50.0)
	If lvl > 8
		lvl = 8
	EndIf
	Return lvl
EndFunction

; every 50 points something changes and it only peaks at the maximum: levels 1-4 (100/150/200/250) fade in
; 25/50/75/100 %, levels 5-8 (300/350/400/450) then glow brighter 0.5/1.0/1.5/2.0. Going back reverses it.
Float Function LevelAlpha(Int lvl) Global
	If lvl <= 0
		Return 0.0
	ElseIf lvl >= 4
		Return 1.0
	EndIf
	Return lvl * 0.25
EndFunction

Float Function LevelGlow(Int lvl) Global
	If lvl <= 4
		Return 0.0
	EndIf
	Return (lvl - 4) * 0.5
EndFunction

; colour numbers as the MCM menus store them: good 1 White, 2 Gold, 3 Blue, 4 Green; evil 5 Red, 6 Purple, 7 Black, 8 Orange
Int Function ColorFor(Int code, Bool good) Global
	If code == 1
		Return 0xFFF4E0
	ElseIf code == 2
		Return 0xFF9800
	ElseIf code == 3
		Return 0x0099FF
	ElseIf code == 4
		Return 0x00FF66
	ElseIf code == 5
		Return 0xFF0000
	ElseIf code == 6
		Return 0x9900FF
	ElseIf code == 7
		Return 0x000000
	ElseIf code == 8
		Return 0xFF6600
	EndIf
	; nothing chosen in the MCM yet: good ends white, evil ends red
	If good
		Return 0xFFF4E0
	EndIf
	Return 0xFF0000
EndFunction

; colour of a level: good starts yellow, evil starts black, both move step by step to the end colour
Int Function Blend(Int c1, Int c2, Float f) Global
	Int r1 = Math.RightShift(c1, 16) % 256
	Int g1 = Math.RightShift(c1, 8) % 256
	Int b1 = c1 % 256
	Int r2 = Math.RightShift(c2, 16) % 256
	Int g2 = Math.RightShift(c2, 8) % 256
	Int b2 = c2 % 256
	Int r = (r1 + ((r2 - r1) * f)) as Int
	; green follows more slowly, so gold turns into warm cream and white instead of passing a lime yellow
	Int g = (g1 + ((g2 - g1) * f * f)) as Int
	Int b = (b1 + ((b2 - b1) * f)) as Int
	Return r * 65536 + g * 256 + b
EndFunction

Int Function LevelColor(Int lvl, Bool good, Int endColor) Global
	Int startColor = 0x000000
	If good
		startColor = 0xFF9800
	EndIf
	If lvl <= 1
		Return startColor
	ElseIf lvl >= 8
		Return endColor
	EndIf
	Return Blend(startColor, endColor, (lvl - 1) / 7.0)
EndFunction

Int Function GetNumSlots(String region) Global
	If region == "Body"
		Return NiOverride.GetNumBodyOverlays()
	ElseIf region == "Hands"
		Return NiOverride.GetNumHandOverlays()
	ElseIf region == "Feet"
		Return NiOverride.GetNumFeetOverlays()
	ElseIf region == "Face"
		Return NiOverride.GetNumFaceOverlays()
	EndIf
	Return 0
EndFunction

Bool Function IsEthosTexture(String tex) Global
	Return tex == TexGood() || tex == TexEvil() || ETHOS_Statistics.IsOverlayTexture(tex)
EndFunction

String Function RegionTex(String region, Bool good, Bool show) Global
	If !show
		Return ""
	EndIf
	String tex = ETHOS_Statistics.GetOverlayTexture(region, good)
	If tex == ""
		If good
			Return TexGood()
		EndIf
		Return TexEvil()
	EndIf
	Return tex
EndFunction

Function ClearNode(Actor akTarget, Bool female, String node) Global
	NiOverride.AddNodeOverrideString(akTarget, female, node, 9, 0, TexDefault(), True)
	NiOverride.RemoveNodeOverride(akTarget, female, node, 0, -1)
	NiOverride.RemoveNodeOverride(akTarget, female, node, 1, -1)
	NiOverride.RemoveNodeOverride(akTarget, female, node, 2, -1)
	NiOverride.RemoveNodeOverride(akTarget, female, node, 3, -1)
	NiOverride.RemoveNodeOverride(akTarget, female, node, 7, -1)
	NiOverride.RemoveNodeOverride(akTarget, female, node, 8, -1)
EndFunction

; old versions put ETHOS into any free slot - clean those up so only the fixed slot is used
Function ClearOldSlots(Actor akTarget, Bool female, String region, Int keep) Global
	Int n = GetNumSlots(region)
	Int i = 0
	While i < n
		If i != keep
			String node = region + " [ovl" + i + "]"
			If IsEthosTexture(NiOverride.GetNodeOverrideString(akTarget, female, node, 9, 0))
				ClearNode(akTarget, female, node)
			EndIf
		EndIf
		i += 1
	EndWhile
EndFunction

Function ApplyRegion(Actor akTarget, Bool female, String region, String tex, Int color, Float alpha, Float glow) Global
	Int n = GetNumSlots(region)
	If n <= 0
		Return
	EndIf
	Int slot = n - 1
	ClearOldSlots(akTarget, female, region, slot)
	String node = region + " [ovl" + slot + "]"
	If tex == ""
		ClearNode(akTarget, female, node)
		Return
	EndIf
	NiOverride.AddNodeOverrideString(akTarget, female, node, 9, 0, tex, True)
	NiOverride.AddNodeOverrideInt(akTarget, female, node, 7, -1, color, True)
	NiOverride.AddNodeOverrideInt(akTarget, female, node, 0, -1, color, True)
	NiOverride.AddNodeOverrideFloat(akTarget, female, node, 2, -1, 0.0, True)
	NiOverride.AddNodeOverrideFloat(akTarget, female, node, 3, -1, 0.0, True)
	NiOverride.AddNodeOverrideFloat(akTarget, female, node, 1, -1, glow, True)
	NiOverride.AddNodeOverrideFloat(akTarget, female, node, 8, -1, alpha, True)
EndFunction

; 0..1 between lo and hi
Float Function Ramp(Float a, Float lo, Float hi) Global
	If a <= lo
		Return 0.0
	ElseIf a >= hi
		Return 1.0
	EndIf
	Return (a - lo) / (hi - lo)
EndFunction

; Smooth transformation, changes with every single point (ETHOS -500..500):
;  100-250  the mark slowly becomes visible (good: yellow, evil: black)
;  250-400  good: yellow turns into white (or the MCM colour)   250-350  evil: black turns into red (or the MCM colour)
;  300-480  it starts to glow and gets brighter up to the maximum
;  from 480 halo / horns
Function ApplyValue(Actor player, Float v, Bool withHead) Global
	If withHead
		HeadVisuals(player, v)
	EndIf
	Bool female = player.GetLeveledActorBase().GetSex() == 1
	Float a = v
	If a < 0.0
		a = -a
	EndIf
	GlobalVariable enabled = G(0x805)
	Bool show = False
	Bool good = v > 0.0
	Int color = 0
	Float alpha = Ramp(a, 100.0, 250.0)
	Float glow = 2.0 * Ramp(a, 300.0, 480.0)
	If a > 100.0 && (!enabled || enabled.GetValue() != 0.0)
		show = True
		If good
			color = Blend(0xFF9800, ColorFor(Math.Floor(G(0x803).GetValue()), True), Ramp(a, 250.0, 400.0))
		Else
			color = Blend(0x000000, ColorFor(Math.Floor(G(0x804).GetValue()), False), Ramp(a, 250.0, 350.0))
		EndIf
	EndIf
	; the face can be switched off in the MCM / SKSE Menu Framework (body, hands and feet stay)
	; every region can have its own texture (see Overlays.ini); colour, alpha and glow are shared
	GlobalVariable face = G(0x816)
	Bool faceOn = show && (!face || face.GetValue() != 0.0)
	ApplyRegion(player, female, "Face", RegionTex("Face", good, faceOn), color, alpha, glow)
	ApplyRegion(player, female, "Body", RegionTex("Body", good, show), color, alpha, glow)
	ApplyRegion(player, female, "Hands", RegionTex("Hands", good, show), color, alpha, glow)
	ApplyRegion(player, female, "Feet", RegionTex("Feet", good, show), color, alpha, glow)
	NiOverride.ApplyNodeOverrides(player)
EndFunction

; ---------------------------------------------------------------- horns and halo (Morality.esp)
; Shortly before the maximum (500): from +480 the Angelic Halo, from -480 the Demonic Horns. They go away as soon
; as the value drops below that again.
Float Function HeadThreshold() Global
	Return 480.0
EndFunction

Function SetWorn(Actor akTarget, Armor item, Bool wear) Global
	If !item
		Return
	EndIf
	Int have = akTarget.GetItemCount(item)
	If wear
		If have == 0
			akTarget.AddItem(item, 1, True)
		EndIf
		If !akTarget.IsEquipped(item)
			akTarget.EquipItem(item, False, True)
		EndIf
		; overlapping calls may have added more than one
		Int extra = akTarget.GetItemCount(item) - 1
		If extra > 0
			akTarget.RemoveItem(item, extra, True)
		EndIf
	ElseIf have > 0
		akTarget.UnequipItem(item, False, True)
		akTarget.RemoveItem(item, have, True)
	EndIf
EndFunction

Function WakeWatch() Global
	Quest q = Game.GetFormFromFile(0x809, "ETHOS.esp") as Quest
	If !q
		Return
	EndIf
	If !q.IsRunning()
		q.Start()
	EndIf
	ETHOS_OutcastWatch w = q as ETHOS_OutcastWatch
	If w
		w.Kick()
	EndIf
EndFunction

Function HeadVisuals(Actor akTarget, Float v) Global
	Armor horns = Game.GetFormFromFile(0x810, "ETHOS.esp") as Armor
	Armor halo = Game.GetFormFromFile(0x814, "ETHOS.esp") as Armor
	GlobalVariable system = G(0x802)
	Bool on = !system || system.GetValue() != 0.0
	SetWorn(akTarget, halo, on && v >= HeadThreshold())
	SetWorn(akTarget, horns, on && v <= -HeadThreshold())
	Outcast(akTarget, v, on)
	If on && (v >= HeadThreshold() || v <= -HeadThreshold())
		WakeWatch()
	EndIf
EndFunction

; ---------------------------------------------------------------- outcast (very evil players)
; From -400 the player joins the ETHOS outcast faction, which is an enemy of every hold's crime faction, the Imperial
; Legion, the Stormcloaks and Raven Rock: guards attack, citizens flee. Above -350 the player is forgiven again.
Float Function OutcastJoin() Global
	Return -400.0
EndFunction

Float Function OutcastLeave() Global
	Return -350.0
EndFunction

Function MakeEnemy(Faction outcast, Int id, String file) Global
	Faction other = Game.GetFormFromFile(id, file) as Faction
	If other
		outcast.SetEnemy(other)
	EndIf
EndFunction

Function SetOutcastEnemies(Faction f) Global
	MakeEnemy(f, 0x0267EA, "Skyrim.esm")  ; Whiterun
	MakeEnemy(f, 0x0267E3, "Skyrim.esm")  ; Eastmarch
	MakeEnemy(f, 0x02816B, "Skyrim.esm")  ; Rift
	MakeEnemy(f, 0x02816C, "Skyrim.esm")  ; Reach
	MakeEnemy(f, 0x02816D, "Skyrim.esm")  ; Hjaalmarch
	MakeEnemy(f, 0x02816E, "Skyrim.esm")  ; Pale
	MakeEnemy(f, 0x02816F, "Skyrim.esm")  ; Winterhold
	MakeEnemy(f, 0x028170, "Skyrim.esm")  ; Falkreath
	MakeEnemy(f, 0x029DB0, "Skyrim.esm")  ; Haafingar
	MakeEnemy(f, 0x028848, "Skyrim.esm")  ; Imperial
	MakeEnemy(f, 0x028849, "Skyrim.esm")  ; Stormcloaks
	MakeEnemy(f, 0x018279, "Dragonborn.esm")  ; Raven Rock
EndFunction

; Evil factions the outcast joins, so bandits & co. leave the player alone (Draugr / Silver Hand on purpose not)
Faction Function EvilFaction(Int i) Global
	Int[] ids = new Int[5]
	ids[0] = 0x01BCC0  ; Bandit
	ids[1] = 0x043599  ; Forsworn
	ids[2] = 0x034B74  ; Necromancer
	ids[3] = 0x026724  ; Warlock
	ids[4] = 0x027242  ; Vampire
	Return Game.GetFormFromFile(ids[i], "Skyrim.esm") as Faction
EndFunction

; joins the evil factions the player is not already in; the outcast rank remembers which ones ETHOS added
Function JoinEvil(Actor player, Faction outcast) Global
	Int mask = 0
	Int bit = 1
	Int i = 0
	While i < 5
		Faction f = EvilFaction(i)
		If f && !player.IsInFaction(f)
			player.AddToFaction(f)
			mask += bit
		EndIf
		bit *= 2
		i += 1
	EndWhile
	player.SetFactionRank(outcast, mask)
EndFunction

; leaves only the evil factions ETHOS added itself
Function LeaveEvil(Actor player, Faction outcast) Global
	Int mask = player.GetFactionRank(outcast)
	Int bit = 1
	Int i = 0
	While i < 5
		If mask >= 0 && Math.LogicalAnd(mask, bit) != 0
			Faction f = EvilFaction(i)
			If f
				player.RemoveFromFaction(f)
			EndIf
		EndIf
		bit *= 2
		i += 1
	EndWhile
EndFunction

Function Outcast(Actor player, Float v, Bool on) Global
	Faction f = Game.GetFormFromFile(0x808, "ETHOS.esp") as Faction
	If !f
		Return
	EndIf
	Bool member = player.IsInFaction(f)
	If on && v <= OutcastJoin()
		SetOutcastEnemies(f)

		If !member
			player.AddToFaction(f)
			JoinEvil(player, f)
			Debug.Notification("Your evil is known everywhere. The holds see you as an enemy - bandits and their kind as one of their own.")
			Quest q = Game.GetFormFromFile(0x809, "ETHOS.esp") as Quest
			If q && !q.IsRunning()
				q.Start()
			EndIf
			ETHOS_OutcastWatch w = q as ETHOS_OutcastWatch
			If w
				w.ProvokeWatchers()
			EndIf
		EndIf
	ElseIf member && (!on || v > OutcastLeave())
		LeaveEvil(player, f)
		player.RemoveFromFaction(f)
		player.StopCombatAlarm()
		Debug.Notification("People no longer see you as an outcast.")
	EndIf
EndFunction

; Applies the current ETHOS value. If the value changes while applying, it runs again (latest value wins).
Function Apply() Global
	ApplyAll(True)
EndFunction

Function ApplyAll(Bool withHead) Global
	Actor player = Game.GetPlayer()
	If !player
		Return
	EndIf
	Int tries = 0
	Float v = Value()
	While tries < 3
		ApplyValue(player, v, withHead)
		Float now = Value()
		If now == v
			Return
		EndIf
		v = now
		tries += 1
	EndWhile
EndFunction
