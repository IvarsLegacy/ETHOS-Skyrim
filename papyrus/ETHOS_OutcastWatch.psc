Scriptname ETHOS_OutcastWatch extends Quest
{ETHOS watch (Claude 2026-12-07).
Hostility itself is left to the engine: the outcast faction is an enemy of every hold, so guards attack and citizens
flee when they see the player, like in any hostile town. Only at the moment the player becomes an outcast, people
who are already looking at the player get one nudge (they would not re-judge the player otherwise). No polling.
The only timer: while halo or horns are earned (+-480) they are put back on every 30 s if something took them off.}

Function Provoke(Actor a, Actor player)
	If a && a != player && !a.IsDead() && !a.IsInCombat() && !a.IsPlayerTeammate() && a.GetFactionReaction(player) == 1
		Float d = a.GetDistance(player)
		If d < 4000.0 && (d < 800.0 || a.HasLOS(player))
			a.StartCombat(player)
		EndIf
	EndIf
EndFunction

; one pass when the player has just become an outcast
Function ProvokeWatchers()
	Actor player = Game.GetPlayer()
	Actor[] list = PO3_SKSEFunctions.GetActorsByProcessingLevel(0)
	If list
		Int i = 0
		While i < list.Length
			Provoke(list[i], player)
			i += 1
		EndWhile
	EndIf
EndFunction

Function Kick()
	RegisterForSingleUpdate(1.0)
EndFunction

Event OnInit()
	RegisterForSingleUpdate(3.0)
EndEvent

Event OnUpdate()
	Actor player = Game.GetPlayer()
	If !player
		Return
	EndIf
	Float v = ETHOS_Overlays.Value()
	If v >= ETHOS_Overlays.HeadThreshold() || v <= -ETHOS_Overlays.HeadThreshold()
		ETHOS_Overlays.HeadVisuals(player, v)
		RegisterForSingleUpdate(30.0)
	EndIf
EndEvent
