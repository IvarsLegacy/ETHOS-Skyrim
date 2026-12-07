Scriptname ETHOS_Statistics Hidden

Int Function GetStat(Int statID) native global

Int Function GetTotalKills() native global

Function ResetStats() native global

; per-region overlay textures (Overlays.ini / good_face.dds ... / symbol.dds, vains.dds)
String Function GetOverlayTexture(String region, Bool good) native global

Bool Function IsOverlayTexture(String tex) native global
