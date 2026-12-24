#!/bin/sh
# Build the Diablo II 1.08 modules byte-identical to the originals into out/, and check each sha256.
set -e
cd "$(dirname "$0")"
T="sh $(pwd)/tools/msvc.sh"
# proprietary inputs (the tables compiled into Bnclient, D2CMP and Storm, Storm's key and palette, the icons of Game and Diablo II.exe): downloaded fresh from the d2hausos-assets
# repository on every build (tools/fetch-assets.sh); PROP=<dir> uses a local copy instead
if [ -z "$PROP" ]; then sh tools/fetch-assets.sh out/assets; PROP=$(pwd)/out/assets; fi
case "$PROP" in /*) ;; *) PROP=$(pwd)/$PROP ;; esac
mkdir -p out/D2Net out/D2Lang out/D2MCPClient out/D2Gdi out/D2DDraw out/D2sound out/D2Launch out/D2Multi out/D2Glide out/D2Direct3D out/D2Game out/D2Common out/Bnclient out/Fog out/D2gfx out/D2Win out/D2CMP out/Storm out/D2VidTst out/Game out/DiabloII out/D2Client

# D2Net.dll
cd D2Net
O=../out/D2Net
export D2_TOOLSET=sp4
$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I../include /Fo$O/ Client.cpp D2Net.cpp Server.cpp STANDIN/Empty01.cpp STANDIN/Empty02.cpp STANDIN/Empty03.cpp STANDIN/Empty04.cpp
for m in Fog Storm; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
PDB="$($T pdbdir)/D2Net.pdb"; rm -f "$PDB" $O/D2Net.dll
LINK_TIME="2001-06-19 02:03:18" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Net.pdb /BASE:0x6fc30000 /MACHINE:IX86 /DEF:D2Net.def \
	/OUT:$O/D2Net.dll $O/Client.obj $O/D2Net.obj $O/Server.obj $O/Empty01.obj $O/Empty02.obj $O/Empty03.obj $O/Empty04.obj $O/Fog.lib $O/Storm.lib kernel32.lib libcmt.lib wsock32.lib
cp $O/D2Net.dll ../out/D2Net.dll
cd ..

# D2Lang.dll
cd D2Lang
O=../out/D2Lang
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I../include /Fo$O/"
$C /O2 /Ob2 D2Lang.cpp Memory.cpp STRSUP.CPP TEXTSUP.CPP strtable.cpp
$C /O2 UNICASE.CPP UNISYS.CPP UNIUTF.CPP
$C /O1 /Ob2 Archive.cpp
for m in Fog Storm; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/Archive.obj >/dev/null
PDB="$($T pdbdir)/D2Lang.pdb"; rm -f "$PDB" $O/D2Lang.dll
LINK_TIME="2001-06-19 02:01:43" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Lang.pdb /BASE:0x6fc40000 /MACHINE:IX86 /DEF:D2Lang.def \
	/OUT:$O/D2Lang.dll $O/D2Lang.obj $O/Memory.obj $O/STRSUP.obj $O/TEXTSUP.obj $O/UNICASE.obj $O/UNISYS.obj \
	$O/UNIUTF.obj $O/strtable.obj $O/Storm.lib $O/D2Hell.lib $O/Fog.lib advapi32.lib kernel32.lib libcmt.lib
cp $O/D2Lang.dll ../out/D2Lang.dll
cd ..

# D2MCPClient.dll
cd D2MCPClient
O=../out/D2MCPClient
export D2_TOOLSET=sp4
$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ \
	D2MCPClientMain.cpp D2MCPClientRecv.cpp D2MCPClientConn.cpp McpConnect.cpp ToMCP.cpp
for m in Fog Storm; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
PDB="$($T pdbdir)/D2MCPClient.pdb"; rm -f "$PDB" $O/D2MCPClient.dll
LINK_TIME="2001-06-19 02:05:22" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2MCPClient.pdb /BASE:0x6fa50000 /MACHINE:IX86 \
	/DEF:D2MCPClient.def /MAP:$O/D2MCPClient.map /OUT:$O/D2MCPClient.dll $O/D2MCPClientMain.obj $O/D2MCPClientRecv.obj \
	$O/D2MCPClientConn.obj $O/McpConnect.obj $O/ToMCP.obj $O/Fog.lib $O/Storm.lib kernel32.lib
cp $O/D2MCPClient.dll ../out/D2MCPClient.dll
cd ..

# D2Gdi.dll
cd D2Gdi
O=../out/D2Gdi
export D2_TOOLSET=sp4
$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ \
	D2Gdi.cpp DllMain.cpp Memory.cpp gdiCore.cpp gdiEngine.cpp gdiSmack.cpp gdiSpCel.cpp gdiSprite.cpp
for m in Storm D2CMP Fog; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
python3 lib/mklonglib.py smackw32.dll $O/smackw32.lib $(awk '{print $1":"$2}' lib/smackw32.exports)
PDB="$($T pdbdir)/D2Gdi.pdb"; rm -f "$PDB" $O/D2Gdi.dll
LINK_TIME="2001-06-19 02:09:28" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Gdi.pdb /BASE:0x6f890000 /MACHINE:IX86 \
	/DEF:D2Gdi.def /OUT:$O/D2Gdi.dll $O/D2Gdi.obj $O/DllMain.obj $O/Memory.obj $O/gdiCore.obj \
	$O/gdiEngine.obj $O/gdiSmack.obj $O/gdiSpCel.obj $O/gdiSprite.obj \
	$O/D2CMP.lib $O/Fog.lib $O/Storm.lib gdi32.lib kernel32.lib libcmt.lib $O/smackw32.lib user32.lib
cp $O/D2Gdi.dll ../out/D2Gdi.dll
cd ..

# D2DDraw.dll
cd D2DDraw
O=../out/D2DDraw
export D2_TOOLSET=sp4
$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ \
	D2DDraw.cpp DllMain.cpp ddBink.cpp ddCore.cpp ddDebugFont.cpp ddEngine.cpp ddSmack.cpp ddSpCel.cpp ddSprite.cpp
for m in Storm D2CMP Fog D2Sound; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
python3 lib/mklonglib.py smackw32.dll $O/smackw32.lib $(awk '{print $1":"$2}' lib/smackw32.exports)
python3 lib/mklonglib.py --compid 0x420ff binkw32.dll $O/binkw32.lib $(awk '{print $1":"$2}' lib/binkw32.exports)
PDB="$($T pdbdir)/D2DDraw.pdb"; rm -f "$PDB" $O/D2DDraw.dll
D2_DXSDK=1 LINK_TIME="2001-06-19 02:09:16" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2DDraw.pdb /BASE:0x6f8e0000 /MACHINE:IX86 \
	/DEF:D2DDraw.def /OUT:$O/D2DDraw.dll $O/D2DDraw.obj $O/DllMain.obj $O/ddBink.obj $O/ddCore.obj \
	$O/ddDebugFont.obj $O/ddEngine.obj $O/ddSmack.obj $O/ddSpCel.obj $O/ddSprite.obj \
	$O/D2CMP.lib $O/D2Sound.lib $O/Fog.lib $O/Storm.lib $O/binkw32.lib ddraw.lib gdi32.lib kernel32.lib \
	libcmt.lib $O/smackw32.lib user32.lib
cp $O/D2DDraw.dll ../out/D2DDraw.dll
cd ..

# D2sound.dll
cd D2sound
O=../out/D2sound
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/"
$C /O2 /Ob2 D2DllName.cpp D2Sound.cpp D2SoundFast.cpp D2SoundSmp.cpp \
	D2SoundStrm.cpp D2SoundUtil.cpp
D2_TOOLSET=rtm $C /O2 /Ob2 EaxGuid.cpp
$C /O1 /Ob2 Archive.cpp
for m in Storm Fog D2gfx; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -f $O/D2Hell.lib $O/EaxGuid.lib
$T lib /nologo /out:$O/D2Hell.lib $O/Archive.obj >/dev/null
$T lib /nologo /out:$O/EaxGuid.lib $O/EaxGuid.obj >/dev/null
PDB="$($T pdbdir)/D2Sound.pdb"; rm -f "$PDB" $O/D2sound.dll
D2_DXSDK=1 LINK_TIME="2001-06-19 02:05:26" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Sound.pdb /BASE:0x6f9e0000 /MACHINE:IX86 \
	/DEF:D2Sound.def /OUT:$O/D2sound.dll $O/D2DllName.obj $O/D2Sound.obj $O/D2SoundFast.obj \
	$O/D2SoundSmp.obj $O/D2SoundStrm.obj $O/D2SoundUtil.obj $O/D2gfx.lib $O/D2Hell.lib $O/Fog.lib \
	$O/Storm.lib dsound.lib dxguid.lib $O/EaxGuid.lib kernel32.lib libcmt.lib version.lib user32.lib
cp $O/D2sound.dll ../out/D2sound.dll
cd ..

# D2Launch.dll
cd D2Launch
O=../out/D2Launch
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /FI D2LaunchLinkNames.h /I. /I../include /Fo$O/"
$C /O2 /Ob2 BNet.cpp BNetBox.cpp CharSel.cpp DllMain.cpp MainMenus.cpp D2LaunchEmpty2.cpp SaveLoad.cpp Title.cpp
for m in Bnclient Storm D2Sound D2gfx D2Lang Fog D2MCPClient D2Net; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
$T cl /nologo /c /Fo$O/D2WinSyms.obj lib/D2WinSyms.c >/dev/null
$T lib /nologo /def:lib/D2Win.def /machine:ix86 /out:$O/D2Win.lib $O/D2WinSyms.obj >/dev/null
PDB="$($T pdbdir)/D2Launch.pdb"; rm -f "$PDB" $O/D2Launch.dll
LINK_TIME="2001-06-19 02:09:49" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Launch.pdb /BASE:0x6fa70000 /MACHINE:IX86 \
	/DEF:D2Launch.def /OUT:$O/D2Launch.dll $O/BNet.obj $O/BNetBox.obj $O/CharSel.obj $O/D2LaunchEmpty2.obj $O/DllMain.obj \
	$O/MainMenus.obj $O/SaveLoad.obj $O/Title.obj $O/Bnclient.lib $O/D2gfx.lib $O/D2Lang.lib \
	$O/D2MCPClient.lib $O/D2Net.lib $O/D2Sound.lib $O/D2Win.lib $O/Fog.lib $O/Storm.lib kernel32.lib libcmt.lib user32.lib
cp $O/D2Launch.dll ../out/D2Launch.dll
cd ..

# D2Multi.dll
cd D2Multi
O=../out/D2Multi
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/"
$C /O2 /Ob2 ChatDlg.cpp ComCallback.cpp D2MultiMisc.cpp Gate.cpp
for m in Storm D2CMP D2Win D2Lang Fog D2MCPClient D2Sound; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
PDB="$($T pdbdir)/D2Multi.pdb"; rm -f "$PDB" $O/D2Multi.dll
LINK_TIME="2001-06-19 02:10:00" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Multi.pdb /BASE:0x6fa00000 /MACHINE:IX86 \
	/DEF:D2Multi.def /MAP:$O/D2Multi.map /OUT:$O/D2Multi.dll $O/ChatDlg.obj $O/ComCallback.obj $O/D2MultiMisc.obj $O/Gate.obj \
	$O/D2CMP.lib $O/D2Lang.lib $O/D2MCPClient.lib $O/D2Sound.lib $O/D2Win.lib $O/Fog.lib $O/Storm.lib advapi32.lib kernel32.lib \
	user32.lib
cp $O/D2Multi.dll ../out/D2Multi.dll
cd ..

# D2Glide.dll
cd D2Glide
O=../out/D2Glide
export D2_TOOLSET=sp4
$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ \
	D2Glide.cpp glBink.cpp glBlocks.cpp glCore.cpp glDebugFont.cpp glEngine.cpp glFloor.cpp glFloorCache.cpp \
	glPerspective.cpp glSmack.cpp glSprite.cpp glSubtileCache.cpp glTextureCache.cpp glVertex.cpp glWall.cpp
for m in Storm D2CMP Fog D2Sound; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
python3 lib/mklonglib.py glide3x.dll $O/glide3x.lib $(awk '{print $1":"$2}' lib/glide3x.exports)
python3 lib/mklonglib.py smackw32.dll $O/smackw32.lib $(awk '{print $1":"$2}' lib/smackw32.exports)
python3 lib/mklonglib.py --compid 0x420ff binkw32.dll $O/binkw32.lib $(awk '{print $1":"$2}' lib/binkw32.exports)
PDB="$($T pdbdir)/D2Glide.pdb"; rm -f "$PDB" $O/D2Glide.dll
glink() { LINK_TIME="$1" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Glide.pdb /BASE:0x6f870000 /MACHINE:IX86 \
	/DEF:D2Glide.def /OUT:$O/D2Glide.dll $O/D2Glide.obj $O/glBink.obj $O/glBlocks.obj $O/glCore.obj \
	$O/glDebugFont.obj $O/glEngine.obj $O/glFloor.obj $O/glFloorCache.obj $O/glPerspective.obj $O/glSmack.obj \
	$O/glSprite.obj $O/glSubtileCache.obj $O/glTextureCache.obj $O/glVertex.obj $O/glWall.obj \
	$O/D2CMP.lib $O/D2Sound.lib $O/Fog.lib $O/Storm.lib $O/binkw32.lib gdi32.lib $O/glide3x.lib \
	kernel32.lib libcmt.lib $O/smackw32.lib user32.lib
}
glink "2001-06-19 02:09:34"
cp $O/D2Glide.dll ../out/D2Glide.dll
cd ..

# D2Direct3D.dll
cd D2Direct3D
O=../out/D2Direct3D
export D2_TOOLSET=sp4
D2_TOOLSET=sp4c2 $T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ d3dBlocks.cpp
$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ \
	D2Direct3D.cpp d3dBink.cpp d3dCore.cpp d3dDebugFont.cpp d3dEngine.cpp d3dFloor.cpp \
	d3dFloorCache.cpp d3dPerspective.cpp d3dSmack.cpp d3dSprite.cpp d3dSubtileCache.cpp d3dTextureCache.cpp \
	d3dVertex.cpp d3dWall.cpp
for m in Storm D2CMP Fog D2Sound; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
python3 lib/mklonglib.py smackw32.dll $O/smackw32.lib $(awk '{print $1":"$2}' lib/smackw32.exports)
python3 lib/mklonglib.py --compid 0x420ff binkw32.dll $O/binkw32.lib $(awk '{print $1":"$2}' lib/binkw32.exports)
PDB="$($T pdbdir)/D2Direct3D.pdb"; rm -f "$PDB" $O/D2Direct3D.dll
D2_DXSDK=1 LINK_TIME="2001-06-19 02:09:23" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Direct3D.pdb /BASE:0x6f8a0000 /MACHINE:IX86 \
	/DEF:D2Direct3D.def /OUT:$O/D2Direct3D.dll $O/D2Direct3D.obj $O/d3dBink.obj $O/d3dBlocks.obj \
	$O/d3dCore.obj $O/d3dDebugFont.obj $O/d3dEngine.obj $O/d3dFloor.obj $O/d3dFloorCache.obj \
	$O/d3dPerspective.obj $O/d3dSmack.obj $O/d3dSprite.obj $O/d3dSubtileCache.obj $O/d3dTextureCache.obj \
	$O/d3dVertex.obj $O/d3dWall.obj \
	$O/D2CMP.lib $O/D2Sound.lib $O/Fog.lib $O/Storm.lib $O/binkw32.lib ddraw.lib dxguid.lib gdi32.lib \
	kernel32.lib libcmt.lib $O/smackw32.lib user32.lib
cp $O/D2Direct3D.dll ../out/D2Direct3D.dll
cd ..

# D2Game.dll
cd D2Game
O=../out/D2Game
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Ox /Gr /Oy /Gf /MT /W3 /I. /Iinc /Fo$O/"
$C /Ob2 AI/AiThink.cpp UNIT/SUNITNPC.cpp GAME/DllMain.cpp GAME/Arena.cpp GAME/CCmd.cpp GAME/Clients.cpp GAME/Event.cpp GAME/Level.cpp GAME/SCmd.cpp \
	GAME/Targets.cpp INVENTORY/InvMode.cpp ITEMS/Items.cpp MISSILES/Missiles.cpp \
	MISSILES/MissMode.cpp MONSTER/Monster.cpp MONSTER/MonsterAI.cpp MONSTER/MonsterEval.cpp \
	MONSTER/MonsterMsg.cpp OBJECTS/Objects.cpp OBJECTS/OBJEVAL.cpp OBJECTS/ObjMode.cpp OBJECTS/objrgn.cpp \
	PLAYER/PartyScreen.cpp PLAYER/Player.cpp PLAYER/PlayerPets.cpp PLAYER/PlrEval.cpp PLAYER/PlrIntro.cpp \
	PLAYER/PlrModes.cpp PLAYER/PlrSave.cpp \
	UNIT/Friendly.cpp UNIT/Party.cpp UNIT/PlayerList.cpp \
	UNIT/SUnit.cpp UNIT/SUnitDmg.cpp UNIT/SUnitInactive.cpp UNIT/SUnitMsg.cpp UNIT/sunitproxy.cpp \
	DEBUG/Debug.cpp AI/AiBaal.cpp AI/AiGeneral.cpp AI/AiTatics.cpp AI/AiUtil.cpp \
	SKILLS/SkillAma.cpp SKILLS/SkillAss.cpp SKILLS/SkillDruid.cpp SKILLS/SkillEMonst.cpp SKILLS/SkillItem.cpp SKILLS/SkillItemEffect.cpp \
	SKILLS/SkillSor.cpp SKILLS/SkilPal.cpp STANDIN/Empty01.cpp STANDIN/Empty02.cpp \
	STANDIN/Empty03.cpp STANDIN/Empty04.cpp STANDIN/Empty05.cpp STANDIN/Empty06.cpp STANDIN/Empty07.cpp \
	STANDIN/Empty08.cpp
D2_TOOLSET=sp4c2 $C /Ob2 SKILLS/Skills.cpp
$C /Ob2 /GX GAME/Game.cpp GAME/GameTable.cpp GAME/Task.cpp
$C /Ob1 MONSTER/MonsterRegion.cpp MONSTER/MonsterSpawn.cpp
$C /Ob1 MONSTER/MonsterUnique.cpp
$C /Ob2 PLAYER/PlrTrade.cpp
$C /Ob2 /Gy MONSTER/MonsterMode.cpp QUESTS/act2.cpp GUILDS/Guilds.cpp SKILLS/SkillMonst.cpp SKILLS/SkillNec.cpp ITEMS/ItemMode.cpp QUESTS/QUESTS.cpp SKILLS/SkillBar.cpp QUESTS/act3.cpp QUESTS/act4.cpp QUESTS/act1.cpp QUESTS/act5.cpp
$C /Ob2 /Gy ITEMS/ItemsMagic.cpp
$C /Ob2 /Gy PLAYER/PlrMsg.cpp
$C /O1 /Ob2 /ID2HELL D2HELL/CRC.cpp
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/CRC.obj >/dev/null
for m in D2CMP D2Net D2Common D2Lang Fog Storm; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -f $O/D2Game.dll
PDB="$($T pdbdir)/D2Game.pdb"; rm -f "$PDB"
LINK_TIME="2001-06-19 02:05:07" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Game.pdb /BASE:0x6fc60000 /MACHINE:IX86 \
	/DEF:D2Game.def /OUT:$O/D2Game.dll $O/DllMain.obj $O/Arena.obj $O/CCmd.obj $O/Clients.obj $O/Event.obj \
	$O/Game.obj $O/GameTable.obj $O/Level.obj $O/SCmd.obj $O/Targets.obj $O/Task.obj $O/InvMode.obj \
	$O/ItemMode.obj $O/Items.obj $O/ItemsMagic.obj $O/Missiles.obj $O/MissMode.obj $O/Monster.obj $O/MonsterAI.obj \
	$O/MonsterEval.obj $O/MonsterMode.obj $O/MonsterMsg.obj $O/MonsterRegion.obj $O/MonsterSpawn.obj $O/MonsterUnique.obj \
	$O/Objects.obj $O/OBJEVAL.obj $O/ObjMode.obj $O/objrgn.obj $O/PartyScreen.obj $O/Player.obj \
	$O/PlayerPets.obj $O/PlrEval.obj $O/PlrIntro.obj $O/PlrModes.obj $O/PlrMsg.obj $O/PlrSave.obj \
	$O/PlrTrade.obj $O/QUESTS.obj $O/act1.obj $O/act2.obj $O/act3.obj $O/act4.obj $O/act5.obj $O/Friendly.obj \
	$O/Party.obj $O/PlayerList.obj $O/SUnit.obj $O/SUnitDmg.obj $O/SUnitInactive.obj $O/SUnitMsg.obj \
	$O/SUNITNPC.obj $O/sunitproxy.obj $O/Debug.obj $O/AiBaal.obj $O/AiGeneral.obj $O/AiTatics.obj $O/AiThink.obj \
	$O/AiUtil.obj $O/Guilds.obj $O/SkillAma.obj $O/SkillAss.obj $O/SkillBar.obj $O/SkillDruid.obj $O/SkillEMonst.obj $O/SkillItem.obj $O/SkillItemEffect.obj $O/SkillMonst.obj \
	$O/SkillNec.obj $O/Skills.obj $O/SkillSor.obj $O/SkilPal.obj $O/Empty01.obj $O/Empty02.obj \
	$O/Empty03.obj $O/Empty04.obj $O/Empty05.obj $O/Empty06.obj $O/Empty07.obj $O/Empty08.obj \
	$O/D2CMP.lib $O/D2Common.lib $O/D2Net.lib $O/Fog.lib $O/Storm.lib kernel32.lib user32.lib \
	winmm.lib libcmt.lib $O/D2Hell.lib
cp $O/D2Game.dll ../out/D2Game.dll
cd ..

# D2Common.dll
cd D2Common
O=../out/D2Common
export D2_TOOLSET=sp4c2
C="$T cl /nologo /c /O2 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/"
$C COLLISN/Collisn.cpp COMPOSIT/Composit.cpp DATATBLS/AnimTbls.cpp DATATBLS/Arena.cpp DATATBLS/BeltTbls.cpp \
	DATATBLS/DataTbls.cpp DATATBLS/FieldTbls.cpp DATATBLS/HoradricCube.cpp DATATBLS/InvTbls.cpp DATATBLS/ItemTbls.cpp DATATBLS/LvlTbls.cpp \
	DATATBLS/MissileTbls.cpp DATATBLS/MonsterTbls.cpp DATATBLS/ObjTbls.cpp DATATBLS/OverlayTbls.cpp \
	DATATBLS/Sequence.cpp DATATBLS/TokTbls.cpp DATATBLS/TransformTbls.cpp DRLG/Activate.cpp DRLG/Drlg.cpp \
	DRLG/DrlgAnim.cpp DRLG/DrlgGrid.cpp DRLG/DrlgRoom.cpp DRLG/DrlgVer.cpp DRLG/DrlgWarp.cpp \
	DRLG/Maze.cpp DRLG/OutDesr.cpp DRLG/Outdoors.cpp DRLG/OutRoads.cpp DRLG/OutMesa.cpp DRLG/OutJung.cpp \
	DRLG/OutEntry.cpp DRLG/OutPlace.cpp DRLG/OutRoom.cpp DRLG/OutSiege.cpp DRLG/OutWild.cpp DRLG/Preset.cpp \
	DRLG/TileSub.cpp DUNGEON/Dungeon.cpp DUNGEON/Coords.cpp ENVIRONMENT/Env.cpp EXCEL/Excel.cpp INVENTORY/Inventory.cpp \
	INVENTORY/InvList.cpp ITEMS/ItemMods.cpp ITEMS/Items.cpp ITEMS/ItemsMagic.cpp LOGGING/ProfCore.cpp \
	MONSTERS/Hireling.cpp MONSTERS/MonsterKillsLog.cpp MONSTERS/MonsterRand.cpp MONSTERS/MonsterRegion.cpp MONSTERS/MONSTERS.cpp \
	PATH/AStar.cpp PATH/IDAstar.cpp PATH/Path.cpp PATH/PathMisc.cpp PATH/PathUtil.cpp PATH/PathWF.cpp \
	PATH/Step.cpp QUESTRECORD/QuestRecord.cpp RANDOM/Random.cpp SKILLS/Skills.cpp STATS/States.cpp \
	STATS/Stats.cpp UNITS/Missile.cpp UNITS/MisStream.cpp UNITS/UnitFinds.cpp UNITS/Units.cpp UNITS/UnitUtil.cpp \
	TEXT/Text.cpp CHAT/Chat.cpp WAYPOINT/Waypoint.cpp GUILDS/Guilds.cpp SAVELOAD/saveload.cpp STANDIN/Empty01.cpp \
	STANDIN/Empty02.cpp STANDIN/Empty03.cpp
$C /Ob1 DRLG/DrlgLogic.cpp
D2_TOOLSET=sp4 $C DRLG/RoomTile.cpp LOGGING/Logging.cpp UNITS/UnitRoom.cpp
OBJ="$O/Collisn.obj $O/Composit.obj $O/AnimTbls.obj $O/Arena.obj $O/BeltTbls.obj $O/DataTbls.obj
	$O/FieldTbls.obj $O/HoradricCube.obj $O/InvTbls.obj $O/ItemTbls.obj $O/LvlTbls.obj $O/MissileTbls.obj $O/MonsterTbls.obj
	$O/ObjTbls.obj $O/OverlayTbls.obj $O/Sequence.obj $O/TokTbls.obj $O/TransformTbls.obj $O/Activate.obj
	$O/Drlg.obj $O/DrlgAnim.obj $O/DrlgGrid.obj $O/DrlgLogic.obj $O/DrlgRoom.obj $O/DrlgVer.obj
	$O/DrlgWarp.obj $O/Maze.obj $O/OutDesr.obj $O/Outdoors.obj $O/OutRoads.obj $O/OutMesa.obj
	$O/OutJung.obj $O/OutEntry.obj $O/OutPlace.obj $O/OutRoom.obj $O/OutSiege.obj $O/OutWild.obj $O/Preset.obj
	$O/RoomTile.obj $O/TileSub.obj $O/Dungeon.obj $O/Coords.obj $O/Env.obj $O/Excel.obj $O/Inventory.obj $O/InvList.obj
	$O/ItemMods.obj $O/Items.obj $O/ItemsMagic.obj $O/Logging.obj $O/ProfCore.obj $O/Hireling.obj $O/MonsterKillsLog.obj $O/MonsterRand.obj
	$O/MonsterRegion.obj $O/MONSTERS.obj $O/AStar.obj $O/IDAstar.obj $O/Path.obj $O/PathMisc.obj
	$O/PathUtil.obj $O/PathWF.obj $O/Step.obj $O/QuestRecord.obj $O/Random.obj $O/Skills.obj $O/States.obj
	$O/Stats.obj $O/Missile.obj $O/MisStream.obj $O/UnitFinds.obj $O/UnitRoom.obj $O/Units.obj $O/UnitUtil.obj $O/Text.obj
	$O/Chat.obj $O/Waypoint.obj $O/Guilds.obj $O/saveload.obj $O/Empty01.obj $O/Empty02.obj $O/Empty03.obj"
$T cl /nologo /c /O1 /Ob2 /Gr /Oy /Gy /Gf /MT /W3 /Ihell /I. /I../include /Fo$O/ hell/Archive.cpp hell/HellString.cpp
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/Archive.obj $O/HellString.obj >/dev/null
for m in Storm D2CMP D2Lang Fog; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -rf $O/ren
python3 lib/renobj.py lib/selfnames.txt $O/ren $OBJ
REN=$(for o in $OBJ; do printf '%s/ren/%s ' $O ${o#$O/}; done)
PDB="$($T pdbdir)/D2Common.pdb"; rm -f "$PDB" $O/D2Common.dll
LINK_TIME="2001-06-19 02:03:09" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Common.pdb /BASE:0x6fd60000 /MACHINE:IX86 \
	/DEF:D2Common.def /OUT:$O/D2Common.dll $REN \
	$O/D2CMP.lib $O/D2Hell.lib $O/D2Lang.lib $O/Fog.lib $O/Storm.lib kernel32.lib user32.lib
cp $O/D2Common.dll ../out/D2Common.dll
cd ..

# Bnclient.dll
cd Bnclient
O=../out/Bnclient
export D2_TOOLSET=sp4
[ -f "$PROP/Bnclient/rdata/0x1001c000.bin" ] || { echo "build.sh: no $PROP/Bnclient/rdata/0x1001c000.bin (PROP: a copy of d2hausos-assets)" >&2; exit 1; }
python3 ../tools/bin2inc.py "$PROP/Bnclient/rdata/0x1001c000.bin" i8 $O/BnCDKeyDigits.inc
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /I$O /Fo$O/"
$C /O2 /Ob2 BnChatName.cpp BnclientMisc.cpp BnMessQueue.cpp BNetGW.cpp BnDownload.cpp grid.cpp BnSend.cpp \
	BnConnect.cpp GridCrypt.cpp BnCDKey.cpp BnRegister.cpp CACHE.cpp BnName.cpp
$C /O2 /Ob1 BnConnMsg.cpp GridSha.cpp
for m in Storm D2Lang Fog; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
$T rc /fo $O/Bnclient.res Bnclient.rc >/dev/null
PDB="$($T pdbdir)/Bnclient.pdb"; rm -f "$PDB" $O/Bnclient.dll
LINK_TIME="2001-06-19 02:01:50" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\Bnclient.pdb /BASE:0x6ff20000 /MACHINE:IX86 \
	/DEF:Bnclient.def /MAP:$O/Bnclient.map /OUT:$O/Bnclient.dll $O/BnChatName.obj $O/BnConnect.obj $O/BnConnMsg.obj \
	$O/BnDownload.obj $O/BNetGW.obj $O/BnMessQueue.obj $O/BnCDKey.obj $O/BnRegister.obj $O/BnSend.obj \
	$O/CACHE.obj $O/BnName.obj $O/BnclientMisc.obj $O/grid.obj $O/GridCrypt.obj $O/GridSha.obj \
	$O/D2Lang.lib $O/Fog.lib $O/Storm.lib kernel32.lib user32.lib wsock32.lib $O/Bnclient.res
cp $O/Bnclient.dll ../out/Bnclient.dll
cd ..

# Fog.dll
cd Fog
O=../out/Fog
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/"
$C /O2 /Ob2 String/FogString.cpp BitManip/StringPack.cpp BitManip/StringHash.cpp FogMain.cpp D2QSQueue.cpp Gamma.cpp Excel/Excel.cpp \
	DataArrays.cpp BitManip/BitManip.cpp FogTime.cpp FogSystem.cpp AsyncData.cpp FogCpu.cpp Expansion.cpp D2QSSocket.cpp \
	FogTrig.cpp QServer/QServer98.cpp QServer/QServerNT.cpp Huffman.cpp Mem/MemStub.cpp Mem/Performance.cpp FogStubs.cpp SafesockFile.cpp IFF.cpp Safesock.cpp \
	QServer/QServer.cpp STANDIN/Empty01.cpp
$C /O2 /Ob2 Mem/mem.cpp
$C /O2 /Ob1 ErrorManager.cpp Exceptions.cpp
$C /O2 /Ob2 /GX LogManager.cpp
$T lib /nologo /def:lib/Storm.def /machine:ix86 /out:$O/Storm.lib >/dev/null
PDB="$($T pdbdir)/Fog.pdb"; rm -f "$PDB" $O/Fog.dll
LINK_TIME="2001-06-19 02:01:27" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\Fog.pdb /BASE:0x6ff60000 /MACHINE:IX86 \
	/DEF:Fog.def /OUT:$O/Fog.dll $O/FogMain.obj $O/D2QSQueue.obj $O/D2QSSocket.obj $O/Gamma.obj $O/FogTrig.obj \
	$O/BitManip.obj $O/StringPack.obj $O/StringHash.obj $O/FogString.obj $O/QServer.obj $O/QServer98.obj \
	$O/QServerNT.obj $O/MemStub.obj $O/mem.obj $O/Performance.obj $O/FogStubs.obj $O/FogTime.obj $O/FogSystem.obj \
	$O/Excel.obj $O/AsyncData.obj $O/Huffman.obj $O/FogCpu.obj $O/Expansion.obj $O/DataArrays.obj $O/ErrorManager.obj $O/Exceptions.obj $O/SafesockFile.obj $O/IFF.obj $O/LogManager.obj $O/Safesock.obj $O/Empty01.obj \
	$O/Storm.lib advapi32.lib kernel32.lib user32.lib libcmt.lib wsock32.lib
cp $O/Fog.dll ../out/Fog.dll
cd ..

# D2gfx.dll
cd D2gfx
O=../out/D2gfx
export D2_TOOLSET=sp4c2
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/"
$C /O2 /Ob2 CmnInfo.cpp CmnSubtile.cpp D2gfxName.cpp D2gfx.cpp ScaleDraw.cpp ScalePalette.cpp ScaleText.cpp \
	ScaleZoom.cpp Scale.cpp ScaleCel.cpp ScaleWall.cpp
D2_TOOLSET=sp4 $C /O2 /Ob2 Window.cpp
$C /O1 /Ob2 /GX D2gfxMisc.cpp
$C /O1 /Ob2 HellDebug.cpp
for m in Storm Fog; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/HellDebug.obj $O/D2gfxMisc.obj >/dev/null
PDB="$($T pdbdir)/D2gfx.pdb"; rm -f "$PDB" $O/D2gfx.dll
LINK_TIME="2001-06-19 02:05:19" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2gfx.pdb /BASE:0x6faa0000 /MACHINE:IX86 \
	/DEF:D2gfx.def /OUT:$O/D2gfx.dll $O/CmnInfo.obj $O/CmnSubtile.obj $O/D2gfxName.obj $O/D2gfx.obj \
	$O/ScaleDraw.obj $O/ScalePalette.obj $O/ScaleText.obj $O/ScaleZoom.obj $O/Scale.obj $O/ScaleCel.obj \
	$O/ScaleWall.obj $O/Window.obj $O/D2Hell.lib $O/Fog.lib $O/Storm.lib gdi32.lib kernel32.lib shell32.lib user32.lib
cp $O/D2gfx.dll ../out/D2gfx.dll
cd ..

# D2Win.dll
cd D2Win
O=../out/D2Win
export D2_TOOLSET=sp4
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/"
$C /O2 /Ob2 D2WinProgressBar.cpp D2WRegister.cpp D2WinTimer.cpp D2WinPopup.cpp D2WinSmack.cpp D2WinAccountList.cpp \
	D2WinImage.cpp D2WinPalette.cpp D2WinScrollbar.cpp D2WinArchive.cpp D2WinButton.cpp D2WinDll.cpp D2WinList.cpp \
	D2WinTextBox.cpp D2WinFont.cpp D2WinMain.cpp D2WinAnimImage.cpp
D2_TOOLSET=sp4c2 $C /O2 /Ob2 D2WinEditBox.cpp
$C /O2 /Ob2 D2Comp.cpp
$C /O1 /Ob2 Archive.cpp HellBits.cpp
$T cl /nologo /c /Fo$O/D2gfxSyms.obj lib/D2gfxSyms.c >/dev/null
for m in Storm D2CMP D2gfx D2Lang Fog D2Sound; do
	S=; [ $m = D2gfx ] && S=$O/D2gfxSyms.obj
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib $S >/dev/null
done
rm -f $O/ijl11.lib; cp ../toolchain/ijl11/ijl11.lib $O/ijl11.lib
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/Archive.obj $O/HellBits.obj >/dev/null
PDB="$($T pdbdir)/D2Win.pdb"; rm -f "$PDB" $O/D2Win.dll
LINK_TIME="2001-06-19 02:05:44" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Win.pdb /BASE:0x6f900000 /MACHINE:IX86 \
	/DEF:D2Win.def /MAP:$O/D2Win.map /OUT:$O/D2Win.dll $O/D2Comp.obj $O/D2WinAccountList.obj $O/D2WinAnimImage.obj \
	$O/D2WinArchive.obj $O/D2WinButton.obj $O/D2WinDll.obj $O/D2WinEditBox.obj $O/D2WinFont.obj \
	$O/D2WinImage.obj $O/D2WinList.obj $O/D2WinMain.obj $O/D2WinPalette.obj $O/D2WinPopup.obj \
	$O/D2WinProgressBar.obj $O/D2WinScrollbar.obj $O/D2WinSmack.obj $O/D2WinTextBox.obj $O/D2WinTimer.obj \
	$O/D2WRegister.obj $O/D2CMP.lib $O/D2gfx.lib $O/D2Hell.lib $O/D2Lang.lib $O/Fog.lib \
	$O/Storm.lib $O/ijl11.lib kernel32.lib libcmt.lib user32.lib $O/D2Sound.lib
cp $O/D2Win.dll ../out/D2Win.dll
cd ..

# D2CMP.dll
cd D2CMP
O=../out/D2CMP
export D2_TOOLSET=sp4
[ -f "$PROP/D2CMP/data/0x1002f97c.bin" ] || { echo "build.sh: no $PROP/D2CMP/data/0x1002f97c.bin (PROP: a copy of d2hausos-assets)" >&2; exit 1; }
python3 ../tools/bin2inc.py "$PROP/D2CMP/data/0x1002f97c.bin" u32 $O/PaletteRamps.inc
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /I$O /Fo$O/"
$C /O2 /Ob2 /GX CelCmp.cpp
$C /O2 /Ob2 CelDataHash.cpp Codec.cpp Count.cpp D2CMP.cpp DrwCntxt.cpp FastCmp.cpp FindTiles.cpp GfxHash.cpp \
	LRUCache.cpp Palette.cpp PalShift.cpp Raw.cpp SpriteCache.cpp SubTile.cpp TileCache.cpp Tilecmp.cpp TileLib.cpp \
	TileProjects.cpp
$C /O1 /Ob2 Archive.cpp D2CmpMisc.cpp
$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /W3 /O2 /Ob2 /Fo$O/ lib/ImageFit1.cpp lib/ImageFit2.cpp
for m in Fog Storm; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/D2CmpMisc.obj $O/Archive.obj >/dev/null
PDB="$($T pdbdir)/D2CMP.pdb"; rm -f "$PDB" $O/D2CMP.dll
LINK_TIME="2001-06-19 02:01:37" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2CMP.pdb /BASE:0x6fe10000 /MACHINE:IX86 \
	/DEF:D2CMP.def /OUT:$O/D2CMP.dll $O/CelCmp.obj $O/CelDataHash.obj $O/Codec.obj $O/Count.obj $O/D2CMP.obj \
	$O/DrwCntxt.obj $O/FastCmp.obj $O/FindTiles.obj $O/GfxHash.obj $O/LRUCache.obj $O/Palette.obj \
	$O/PalShift.obj $O/Raw.obj $O/SpriteCache.obj $O/SubTile.obj $O/TileCache.obj $O/Tilecmp.obj \
	$O/TileLib.obj $O/TileProjects.obj $O/ImageFit1.obj $O/ImageFit2.obj $O/D2Hell.lib $O/Fog.lib \
	$O/Storm.lib kernel32.lib libcmt.lib user32.lib
cp $O/D2CMP.dll ../out/D2CMP.dll
cd ..

# Storm.dll
cd Storm
O=../out/Storm
export D2_TOOLSET=sp4c2
mkdir -p $O/inc $O/mc
for f in rdata/0x10030750.bin rsrc/BLIZZARDKEY.bin rsrc/SYSTEMPALETTE.pcx; do
	[ -f "$PROP/Storm/$f" ] || { echo "build.sh: no $PROP/Storm/$f (PROP: a copy of d2hausos-assets)" >&2; exit 1; }
done
python3 ../tools/bin2inc.py "$PROP/Storm/rdata/0x10030750.bin" u8 $O/inc/HuffWeight.inc
C="$T cl /nologo /c /Gr /Oy /Gy /MT /W3 /I. /I$O/inc /Fo$O/"
$C /Ox /YcStorm.h /Fp$O/Storm.pch Pch.cpp
$C /Ox Crc32.cpp SBLT.CPP SSTR.CPP SEVT.CPP SGDI.CPP SVID.CPP SDRAW.CPP SCODE.CPP SFILE.CPP SERR.CPP SLOG.CPP SMEM.CPP \
	SMSG.CPP SREG.CPP SRGN.CPP SRTL.CPP STORM.CPP
$C /Og /Ot /Ob1 /Gs SBMP.CPP SCMD.CPP SCOMP.CPP STRANS.CPP SDLG.CPP
$C /O2 SBig.cpp
CL_TIME="2001-06-04 14:18:54" $C /Ox SNET.CPP
python3 lib/arextract.py ../toolchain/vc20/MSVCRT.LIB __fltused $O/dllsupp.obj
cp ../toolchain/vc20/CHKSTK.OBJ $O/CHKSTK.OBJ
cp lib/CRTDLL.def $O/CRTDLL.def
(cd $O && $T lib20 /nologo /def:CRTDLL.def /machine:i386 /out:crtimp.lib >/dev/null &&
	$T lib20 /nologo /out:CRTDLL.lib crtimp.lib CHKSTK.OBJ dllsupp.obj >/dev/null)
rm -f $O/implode.lib; cp ../toolchain/pkware/IMPLODE.LIB $O/implode.lib
cp "$PROP/Storm/rsrc/BLIZZARDKEY.bin" $O/BLIZZARDKEY.bin; cp "$PROP/Storm/rsrc/SYSTEMPALETTE.pcx" $O/syspal.pcx
cp Storm.mc $O/mc/Storm.mc
(cd $O/mc && $T mc Storm.mc >/dev/null)
$T rc /i $O /i $O/mc /fo $O/Storm.res Storm.rc >/dev/null
PDB="$($T pdbdir)/Storm.pdb"; rm -f "$PDB" $O/Storm.dll
LINK_TIME="@2001-06-04 21:18:59.65 i0.0037" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF /OPT:ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\Storm.pdb /BASE:0x6ffb0000 /MACHINE:IX86 \
	/ENTRY:StormDllEntry /NODEFAULTLIB /DEF:Storm.def /OUT:$O/Storm.dll /IMPLIB:$O/Storm.lib $O/Crc32.obj $O/Pch.obj \
	$O/SBig.obj $O/SBLT.obj $O/SBMP.obj $O/SCMD.obj $O/SCODE.obj $O/SCOMP.obj $O/SDLG.obj $O/SDRAW.obj \
	$O/SERR.obj $O/SEVT.obj $O/SFILE.obj $O/SGDI.obj $O/SLOG.obj $O/SMEM.obj $O/SMSG.obj $O/SNET.obj \
	$O/SREG.obj $O/SRGN.obj $O/SRTL.obj $O/SSTR.obj $O/STORM.obj $O/STRANS.obj $O/SVID.obj $O/Storm.res \
	$O/CRTDLL.lib kernel32.lib user32.lib gdi32.lib advapi32.lib comdlg32.lib version.lib $O/implode.lib msvcrt.lib
cp $O/Storm.dll ../out/Storm.dll
cd ..

# D2VidTst.exe
cd D2VidTst
O=../out/D2VidTst
export D2_TOOLSET=sp5pp D2_DXSDK=1
[ -f "$PROP/D2VidTst/rsrc/104.ico" ] || { echo "build.sh: no $PROP/D2VidTst/rsrc/104.ico (PROP: a copy of d2hausos-assets)" >&2; exit 1; }
LOC=$PROP/D2VidTst/rsrc
LANGS="1028 1031 1034 1036 1040 1041 1042 1045"
for l in $LANGS; do
	[ -f "$LOC/$l/STRING-3.bin" ] || { echo "build.sh: no $LOC/$l/STRING-3.bin (PROP: a copy of d2hausos-assets, branch v1.08)" >&2; exit 1; }
done
FLAGS="/nologo /c /Gr /Oy /Gy /Gf /MT /GX /W3 /I. /I../include /Fo$O/"
D2_TOOLSET=sp3c2 $T cl $FLAGS /O1 /Ob2 D2Hell/SRC/HellDebug.cpp
$T cl $FLAGS /DWINVER=0x0500 /O2 VidTstNew.cpp D2VidTstMisc.cpp VidTstD3D.cpp VidTstDDraw.cpp VidTstGlide.cpp VidTstLocale.cpp
D2_TOOLSET=sp3c2 $T cl $FLAGS /O1 /Ob2 D2Hell/SRC/Fault.cpp
for m in Storm Fog; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
rm -f $O/ddraw.lib; cp ../toolchain/dx8sdk/ddraw.lib $O/ddraw.lib
rm -f $O/dxguid.lib; cp ../toolchain/dx8sdk/dxguid.lib $O/dxguid.lib
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/HellDebug.obj $O/Fault.obj >/dev/null
cp "$PROP/D2VidTst/rsrc/104.ico" $O/D2VidTst104.ico
rm -rf $O/rsrc; mkdir $O/rsrc
for l in $LANGS; do cp -r "$LOC/$l" $O/rsrc/; done
$T rc /i $O /i $O/rsrc /fo $O/D2VidTstRaw.res D2VidTst.rc >/dev/null
$T rc /i $O/rsrc /fo $O/D2VidTstLang.res D2VidTstLang.rc >/dev/null
python3 ../tools/restype.py $O/D2VidTst.res $O/D2VidTstRaw.res $O/D2VidTstLang.res DIALOGBIN=5 >/dev/null
$T cvtres /nologo /readonly /machine:ix86 /out:$O/D2VidTst.rbj $O/D2VidTst.res >/dev/null
rm -f $O/D2VidTst.exe
LINK_TIME="2001-06-12 04:10:35" $T link /nologo /INCREMENTAL:NO /SUBSYSTEM:WINDOWS /MACHINE:IX86 \
	/OUT:$O/D2VidTst.exe $O/VidTstNew.obj $O/D2VidTstMisc.obj $O/VidTstD3D.obj $O/VidTstDDraw.obj $O/VidTstGlide.obj $O/VidTstLocale.obj \
	$O/Storm.lib $O/D2Hell.lib $O/dxguid.lib $O/Fog.lib $O/ddraw.lib user32.lib libcmt.lib \
	gdi32.lib kernel32.lib advapi32.lib $O/D2VidTst.rbj
cp $O/D2VidTst.exe ../out/D2VidTst.exe
unset D2_DXSDK
cd ..

# Game.exe (the program as its linker wrote it: the shipped file is that program wrapped by SecuROM 4.49.00, see README)
cd Game
O=../out/Game
export D2_TOOLSET=sp4
for i in 101 102; do
	[ -f "$PROP/Game/rsrc/$i.ico" ] || { echo "build.sh: no $PROP/Game/rsrc/$i.ico (PROP: a copy of d2hausos-assets)" >&2; exit 1; }
	cp "$PROP/Game/rsrc/$i.ico" $O/Game$i.ico
done
[ "$(sha256sum "$PROP/Game/rsrc/103.ico" 2>/dev/null | cut -d' ' -f1)" = 2ab6ef057937188ac210415c6ab467ab122c762310b1c458412abf3a7d0f6879 ] || { echo "build.sh: no 1.07 $PROP/Game/rsrc/103.ico (sha256 2ab6ef05...; PROP: a copy of d2hausos-assets, branch v1.08)" >&2; exit 1; }
cp "$PROP/Game/rsrc/103.ico" $O/Game103.ico
$T cl /nologo /c /O2 /Gr /Oy /Gy /Gf /MT /W3 /I. /I../include /Fo$O/ GameOptions.cpp GameRunLoop.cpp Main.cpp
for m in Storm D2Sound D2Win D2gfx Fog D2MCPClient; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
$T rc /i $O /fo $O/Game.res Game.rc >/dev/null
PDB="$($T pdbdir)/Game.pdb"; rm -f "$PDB" $O/Game.exe
LINK_TIME="2001-06-19 02:10:06" $T link /nologo /INCREMENTAL:NO /FIXED:NO /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\Game.pdb /SUBSYSTEM:WINDOWS /MACHINE:IX86 \
	/OUT:$O/Game.exe $O/GameOptions.obj $O/GameRunLoop.obj $O/Main.obj $O/Storm.lib $O/D2gfx.lib $O/D2MCPClient.lib \
	$O/D2Sound.lib $O/D2Win.lib $O/Fog.lib advapi32.lib kernel32.lib libcmt.lib user32.lib $O/Game.res
cp $O/Game.exe ../out/Game.exe
cd ..

# Diablo II.exe (the launcher)
cd DiabloII
O=../out/DiabloII
export D2_TOOLSET=rtm
[ "$(sha256sum "$PROP/DiabloII/rsrc/101.ico" 2>/dev/null | cut -d' ' -f1)" = f0fd4d770e00f5d6dc16ab98e2c5c318f91297453027a9e360bd9757884fd972 ] || { echo "build.sh: no 1.07 $PROP/DiabloII/rsrc/101.ico (sha256 f0fd4d77...; PROP: a copy of d2hausos-assets, branch v1.08)" >&2; exit 1; }
cp "$PROP/DiabloII/rsrc/101.ico" $O/DiabloII101.ico
D2_TOOLSET=sp3c2 $T cl /nologo /c /O2 /Gr /Oy /Gy /Gf /ML /W3 /I. /Fo$O/ DiabloIIMisc.cpp DiabloIIData.cpp
$T rc /i $O /fo $O/DiabloII.res DiabloII.rc >/dev/null
D2_TOOLSET=sp3c2 $T cvtres /nologo /readonly /machine:ix86 /out:$O/DiabloII.rbj $O/DiabloII.res >/dev/null
rm -f "../out/Diablo II.exe"
D2_VCLIB=1 LINK_TIME="2001-05-01 00:33:24" $T link /nologo /INCREMENTAL:NO /SUBSYSTEM:WINDOWS /MACHINE:IX86 \
	"/OUT:$O/Diablo II.exe" $O/DiabloIIMisc.obj $O/DiabloIIData.obj kernel32.lib user32.lib $O/DiabloII.rbj
cp "$O/Diablo II.exe" "../out/Diablo II.exe"
cd ..

# D2Client.dll
cd D2Client
O=../out/D2Client
export D2_TOOLSET=sp4
[ -f "$PROP/D2Client/rsrc/102.ico" ] || { echo "build.sh: no $PROP/D2Client/rsrc/102.ico (PROP: a copy of d2hausos-assets)" >&2; exit 1; }
C="$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /GX /W3 /I. /I../include /Fo$O/"
$C /O2 /Ob2 CORE/ARCHIVE.cpp CORE/Caption.cpp CORE/Lng.cpp CORE/MemoryPartitions.cpp CORE/Video.cpp CORE/WINMAIN.cpp \
	CORE/WNDPROC.cpp CREATE/Create.cpp DEBUG/ClientSpotTiming.cpp DEBUG/ClientDisplay.cpp DRAW/dFloor.cpp \
	DRAW/dLightMap.cpp DRAW/dWall.cpp GAME/EnvFlags.cpp GAME/Env.cpp GAME/Game.cpp \
	GAME/Msg.cpp GAME/MsgConn.cpp GAME/PalShift.cpp GAME/Record.cpp GAME/Roster.cpp GAME/RosterPets.cpp GAME/SCmd.cpp \
	GAME/scroll.cpp GAME/Select.cpp GAME/View.cpp GAME/Wall2.cpp MISC/MiscProf.cpp QUEST/Quests.cpp \
	QUEST/QuestsFX.cpp SKILLS/SkillItem.cpp SKILLS/Skills.cpp SKILLS/SkillsAma.cpp SKILLS/SkillsAss.cpp SKILLS/SkillsBar.cpp SKILLS/SkillsDruid.cpp SKILLS/SkillsEMon.cpp \
	SKILLS/SkillsMon.cpp SKILLS/SkillsNec.cpp SKILLS/SkillsPal.cpp SKILLS/SkillsSor.cpp MISC/MiscScreen.cpp \
	UI/charbutton.cpp UI/char.cpp UI/chat.cpp UI/CmdTbl.cpp UI/dialog.cpp UI/editbox.cpp UI/GuildStone.cpp UI/Hireables.cpp \
	MISC/MiscCmdKeys.cpp MISC/MiscHelp.cpp MISC/MiscDisc.cpp MISC/MiscLevelUp.cpp UI/LISTBOX.cpp \
	UI/mods.cpp UI/npcmenu.cpp UI/panel.cpp UI/Party.cpp UI/QuestLog.cpp UI/showitems.cpp UI/SkillDesc.cpp \
	UI/spellsel.cpp MISC/MiscSpinner.cpp UI/text.cpp UI/trade.cpp UI/ui.cpp UI/useitem.cpp MISC/MiscWaypoint.cpp \
	UNIT/Friendly.cpp UNIT/Item.cpp UNIT/MonRegion.cpp UNIT/Monster.cpp \
	UNIT/MonUnique.cpp MISC/MiscNpcSpeech.cpp UNIT/Object.cpp UNIT/PlayerList.cpp UNIT/PlrSkills.cpp \
	UNIT/UnitGfx.cpp UNIT/UnitMode.cpp UNIT/UnitSnd.cpp SOUND/SoundChan.cpp SOUND/SoundEnv.cpp \
	SOUND/SoundHdr.cpp SOUND/SoundInst.cpp SOUND/SoundSong.cpp MISC/MiscClientMath.cpp MISC/MiscGuild.cpp \
	ENGINE/CapAVI.cpp ENGINE/Cursor.cpp ENGINE/Gfx.cpp ENGINE/GfxUtil.cpp ENGINE/Particle.cpp \
	MISC/MiscSmallNumber.cpp STANDIN/Empty01.cpp STANDIN/Empty02.cpp STANDIN/Empty03.cpp STANDIN/Empty04.cpp \
	STANDIN/Empty05.cpp STANDIN/Empty06.cpp STANDIN/Empty07.cpp STANDIN/Empty08.cpp STANDIN/Empty09.cpp \
	STANDIN/Empty10.cpp STANDIN/Empty11.cpp
D2_TOOLSET=sp4c2 $C /O2 /Ob2 UNIT/CUnit.cpp UNIT/Missile.cpp UI/inv.cpp
$C /O2 /Ob1 UI/automap.cpp MISC/MiscGuildEmblem.cpp UI/Restart.cpp UI/skillstree.cpp \
	MISC/MiscCritter.cpp UNIT/Player.cpp
OBJ="$O/ARCHIVE.obj $O/Caption.obj $O/Lng.obj $O/MemoryPartitions.obj $O/Video.obj $O/WINMAIN.obj
	$O/WNDPROC.obj $O/Create.obj $O/ClientSpotTiming.obj $O/ClientDisplay.obj $O/dFloor.obj
	$O/dLightMap.obj $O/dWall.obj $O/EnvFlags.obj $O/Env.obj $O/Game.obj $O/Msg.obj $O/MsgConn.obj
	$O/PalShift.obj $O/Record.obj $O/Roster.obj $O/RosterPets.obj $O/SCmd.obj $O/scroll.obj $O/Select.obj
	$O/View.obj $O/Wall2.obj $O/MiscProf.obj $O/Quests.obj $O/QuestsFX.obj $O/SkillItem.obj $O/Skills.obj
	$O/SkillsAma.obj $O/SkillsAss.obj $O/SkillsBar.obj $O/SkillsDruid.obj $O/SkillsEMon.obj $O/SkillsMon.obj $O/SkillsNec.obj $O/SkillsPal.obj $O/SkillsSor.obj
	$O/MiscScreen.obj $O/automap.obj $O/charbutton.obj $O/char.obj $O/chat.obj $O/CmdTbl.obj
	$O/dialog.obj $O/editbox.obj $O/MiscGuildEmblem.obj $O/GuildStone.obj $O/MiscHelp.obj $O/Hireables.obj
	$O/MiscDisc.obj $O/inv.obj $O/MiscLevelUp.obj $O/LISTBOX.obj $O/mods.obj $O/npcmenu.obj
	$O/MiscCmdKeys.obj $O/panel.obj $O/Party.obj $O/QuestLog.obj $O/Restart.obj $O/showitems.obj
	$O/SkillDesc.obj $O/skillstree.obj $O/spellsel.obj $O/MiscSpinner.obj $O/text.obj $O/trade.obj
	$O/ui.obj $O/useitem.obj $O/MiscWaypoint.obj $O/CUnit.obj $O/Friendly.obj $O/Item.obj $O/Missile.obj
	$O/MiscCritter.obj $O/MonRegion.obj $O/Monster.obj $O/MonUnique.obj $O/MiscNpcSpeech.obj $O/Object.obj
	$O/Player.obj $O/PlayerList.obj $O/PlrSkills.obj $O/UnitGfx.obj $O/UnitMode.obj $O/UnitSnd.obj
	$O/SoundChan.obj $O/SoundEnv.obj $O/SoundHdr.obj $O/SoundInst.obj $O/SoundSong.obj
	$O/MiscClientMath.obj $O/MiscGuild.obj $O/Cursor.obj $O/Gfx.obj $O/GfxUtil.obj
	$O/Particle.obj $O/MiscSmallNumber.obj $O/Empty01.obj $O/Empty02.obj $O/Empty03.obj $O/Empty04.obj
	$O/Empty05.obj $O/Empty06.obj $O/Empty07.obj $O/Empty08.obj $O/Empty09.obj $O/Empty10.obj
	$O/Empty11.obj"
$C /O1 /Ob2 HellFault.cpp HellReport.cpp HellMem.cpp
mkdir -p $O/D2Hell
$T cl /nologo /c /Gr /Oy /Gy /Gf /MT /GX /W3 /I. /I../include /Fo$O/D2Hell/ /O1 /Ob2 D2Hell/SRC/Archive.cpp
rm -f $O/D2Hell.lib
$T lib /nologo /out:$O/D2Hell.lib $O/D2Hell/Archive.obj $O/HellFault.obj $O/HellReport.obj $O/HellMem.obj >/dev/null
for m in Storm D2CMP D2Common D2MCPClient D2Sound D2gfx D2Lang D2Win Fog D2Net D2Game; do
	$T lib /nologo /def:lib/$m.def /machine:ix86 /out:$O/$m.lib >/dev/null
done
cp "$PROP/D2Client/rsrc/102.ico" $O/D2Client102.ico
$T rc /i $O /fo $O/D2Client.res D2Client.rc >/dev/null
PDB="$($T pdbdir)/D2Client.pdb"; rm -f "$PDB" $O/D2Client.dll
LINK_TIME="2001-06-19 02:08:55" $T link /nologo /DLL /INCREMENTAL:NO /OPT:REF,ICF /DEBUG /PDB:C:\\Projects\\Diablo2\\Release\\D2Client.pdb /BASE:0x6fad0000 /MACHINE:IX86 \
	/DEF:D2Client.def /OUT:$O/D2Client.dll $OBJ \
	$O/D2CMP.lib $O/D2Common.lib $O/D2Game.lib $O/D2gfx.lib $O/D2Hell.lib $O/D2Lang.lib $O/D2MCPClient.lib \
	$O/D2Net.lib $O/D2Sound.lib $O/D2Win.lib $O/Fog.lib $O/Storm.lib advapi32.lib imm32.lib \
	kernel32.lib libcmt.lib user32.lib winmm.lib $O/D2Client.res
cp $O/D2Client.dll ../out/D2Client.dll
cd ..

sha256sum -c <<EOF
8bc41bd93d71a19524f9d7bdcb01631f0fc449d752a0026739a03ef6a9cf2500  out/D2Net.dll
99d5883ddbab77ab0010fbdd410a6eb013dda6660a91b8ad458f1ab8e49a40ec  out/D2Lang.dll
41ea4462b97089510b2229f8ecfda211368095f9c6391dd24edfe5ebb5b18af2  out/D2MCPClient.dll
c5c3a52637055e17991a9061c95fb3172fb2a6d20621717ca2fe8362b8d7bfab  out/D2Gdi.dll
eabe76f81f98a0bd5f1436d319a7ed1118d88c3f854a1ea294f883e901acbb71  out/D2DDraw.dll
3af5881eb81dac7d13e62d0544d23fabbaf80af444cf6c5ad1cbf8faf7e09b4a  out/D2sound.dll
6b6567588a23a7e8af732032d82e54f15a483b74f85ac0c8fecae6ee7bef85d1  out/D2Launch.dll
4f8a6fe1ecc2e115000a45289c551bb0f7bb48b34d2818c3ddf869fd22d02a11  out/D2Multi.dll
a676a5d8caefcaf2531eec9848f9c93c1b6afdc6f3b218c025aa6ec827bd1d1f  out/D2Glide.dll
24ac5bf1d4ea008b398634445ee5ce90d8abd08387d187e4f040d2cecf1b7c97  out/D2Direct3D.dll
ec4f46c8c33781e073a701928a3bac13a2adec0579e9c3f2c0664851e92e9239  out/D2Game.dll
36757ae17bf619f7002143aeb7bb90ed355a0038da5df8fd0f2752b194eb51d2  out/D2Common.dll
03c55dd99b1efd778b3bcf82ef2cf5b4721f36a4ea9dc38583b6567425e5fa5a  out/Bnclient.dll
106d3de9c2685d6a6dc9239130cdb0d34cc8cb260a1d28003bf672d7f4e779d9  out/Fog.dll
f38149aa5e9f8294cfec19fb39c2fbfa986bd9525197bcdd1e7da3490f243c5f  out/D2gfx.dll
1dad35cf762be384b477903e8249d4a43ff28a8719bc3c46fd0db73abca05895  out/D2Win.dll
fbe6d3d9c886696de1c23e25b009cf6a12294f3285bdb161c4748ef446a7c944  out/D2CMP.dll
b2daf60f5d98d660725486ef34328db6151d99f78f37ebff91179de6acc3c97b  out/Storm.dll
b7573fbd9b4527d499f1761dc4bebbc2ca0fecc5f60357cb3f40218b51b9a29d  out/D2VidTst.exe
162e5d043f41c852f78e6f9d47cce3714f2963d429b3049a8c71f2c7d21a36f7  out/Game.exe
147e33cc5d2dd9520d143847b35c1c8410a432c605155e0d9678b5b9450a7938  out/Diablo II.exe
9d7e8a3f7f9c4dba2e8bea769003d9d3846d06e8c87c3b672833839141df9a8b  out/D2Client.dll
EOF
