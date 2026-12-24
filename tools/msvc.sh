#!/bin/sh
# Run a Visual C++ 6.0 RTM tool from ../toolchain (made by ../setup.sh):
#   tools/msvc.sh cl|lib|link|rc|mc|cvtres|cl-sp3|cvtres-sp3|lib20|pdbdir <arguments>
# cl-sp3: cl with VC6 SP3's back end (c2.dll 12.00.8447; toolchain/binsp3), cvtres-sp3: SP3's cvtres 5.00.1736.
# lib20: Visual C++ 2.0's LIB.EXE (toolchain/vc20). pdbdir: prints (and creates) the Unix path of
# C:\Projects\Diablo2\Release in the Wine prefix, where a /PDB:C:\Projects\Diablo2\Release\<name>.pdb goes (with
# D2_DDRIVE=1: D:\D2\Release, for Storm).
# D2_TOOLSET: unset or rtm = VC6 RTM (toolchain/bin, linkbin); sp4 = VC6 SP4's cl / c1 / c1xx / c2, link and cvtres
# (toolchain/binsp4, linkbinsp4); sp4c2 = RTM's cl / c1 / c1xx with SP4's c2, link and cvtres (binsp4c2, linkbinsp4c2);
# both sp4 toolsets put SP4's C runtime libraries (toolchain/libsp4) ahead of the others. sp3c2 = RTM's cl / c1 / c1xx
# with VC6 SP3's c2, link and cvtres (binsp3c2, linkbinsp3c2) and the RTM C runtime (D2VidTst's two library files).
# sp5pp = VC6 SP5's cl / c1 / c1xx, link and cvtres with the Processor Pack's c2 13.00.9044 (binsp5pp,
# linkbinsp5pp) and SP5's C runtime libraries (toolchain/libsp5) ahead of the others (D2VidTst).
# D2_VCLIB=1 puts Visual C++'s own import libraries (toolchain/lib) ahead of the Platform SDK's, for link.
# D2_DDRIVE=1 gives the Wine prefix a D: drive (toolchain/wineprefix/d), for Storm's D:\D2\Release\Storm.pdb.
# D2_DXSDK=1 puts the DirectX 8.0 SDK's ddraw, dsound and dxguid libraries (toolchain/dx8sdk) first, for link.
# cl and lib run under wibo, rc and mc under Wine. link runs under Wine, because wibo cannot do an incremental link, and on Microsoft's
# msvcrt.dll, because Wine's own qsort orders the import table differently.
# LINK_TIME="YYYY-MM-DD hh:mm:ss" (UTC) runs the linker on a frozen clock (libfaketime), so it writes the
# original timestamps itself. CL_TIME="YYYY-MM-DD hh:mm:ss" runs cl the same way (under Wine), for __DATE__ / __TIME__.
set -e
TC=$(cd "$(dirname "$0")/.." && pwd)/toolchain
tool=$1; shift
case ${D2_TOOLSET:-rtm} in
	rtm) BIN=bin; LIBX= ;;
	sp4 | sp4c2) BIN=bin$D2_TOOLSET; LIBX=$TC/libsp4 ;;
	sp3c2) BIN=binsp3c2; LIBX= ;;
	sp5pp) BIN=binsp5pp; LIBX=$TC/libsp5 ;;
	*) echo "msvc.sh: unknown D2_TOOLSET $D2_TOOLSET (rtm | sp3c2 | sp4 | sp4c2 | sp5pp)" >&2; exit 2 ;;
esac
if [ -n "$D2_DDRIVE" ] && [ ! -e "$TC/wineprefix/dosdevices/d:" ]; then
	mkdir -p "$TC/wineprefix/d" "$TC/wineprefix/dosdevices"; ln -s ../d "$TC/wineprefix/dosdevices/d:"
fi
case $tool in
	cl)   exe=CL.EXE ;;
	lib)  exe=LIB.EXE ;;
	link) exe=LINK.EXE ;;
	rc)   exe=RC.EXE ;;
	cvtres) exe=CVTRES.EXE ;;
	cl-sp3)     exe=CL.EXE ;;
	cvtres-sp3) exe=CVTRES.EXE ;;
	mc)    exe=MC.EXE ;;
	lib20) exe=LIB.EXE ;;
	pdbdir) d=$TC/wineprefix/drive_c/Projects/Diablo2/Release; [ -z "$D2_DDRIVE" ] || d=$TC/wineprefix/d/D2/Release
		mkdir -p "$d"; echo "$d"; exit 0 ;;
	*) echo "msvc.sh: unknown tool $tool" >&2; exit 2 ;;
esac
if [ "$tool" = lib20 ]; then exec "$TC/wibo" "$TC/vc20/$exe" "$@"; fi
if [ "$tool" = cl ] && [ -n "$CL_TIME" ]; then tool=link; LINK_TIME=$CL_TIME; fi
if [ "$tool" = rc ] || [ "$tool" = mc ]; then
	export WINEPREFIX=$TC/wineprefix WINEDEBUG=-all
	export INCLUDE="$(winepath -w "$TC/sdkinclude");$(winepath -w "$TC/include")"
	exec wine "$TC/bin/$exe" "$@"
fi
if [ "$tool" != link ]; then
	# The compiler keeps the full names of the system headers in memory, and in a few places the length of these names decides which
	# register it takes. So it gets both folders under fixed names, through links in build/: the result does not depend on this folder's path.
	R=${TC%/toolchain}/build
	inclink() { [ "$(readlink "$R/$1")" = "$2" ] || { mkdir -p "$R"; ln -sfn "$2" "$R/$1"; }; }
	inclink inc-of-platsdk-2000-04 "$TC/sdkinclude"; inclink include-of-vc6-enterprise-disc1-1999-02-VC98-INCLUDE "$TC/include"
	REL=$(realpath -s --relative-to=. "$R")
	export INCLUDE="$REL/inc-of-platsdk-2000-04;$REL/include-of-vc6-enterprise-disc1-1999-02-VC98-INCLUDE"
	export LIB="${LIBX:+$LIBX;}$TC/sdklib;$TC/lib"
	case $tool in *-sp3) exec "$TC/wibo" "$TC/binsp3/$exe" "$@" ;; esac
	exec "$TC/wibo" "$TC/$BIN/$exe" "$@"
fi
export WINEPREFIX=$TC/wineprefix WINEDEBUG=-all
export INCLUDE="$(winepath -w "$TC/sdkinclude");$(winepath -w "$TC/include")"
export LIB="$(winepath -w "$TC/sdklib");$(winepath -w "$TC/lib")"
[ -z "$LIBX" ] || LIB="$(winepath -w "$LIBX");$LIB"
[ -z "$D2_VCLIB" ] || LIB="$(winepath -w "$TC/lib");$LIB"
[ -z "$D2_DXSDK" ] || LIB="$(winepath -w "$TC/dx8sdk");$LIB"
export WINEDLLOVERRIDES="msvcrt=n"
if [ -n "$LINK_TIME" ]; then
	# A wineserver started under the frozen clock hangs on exit, so one is started first on the real clock.
	WS=$(command -v wineserver || ls /usr/lib/wine/wineserver /usr/lib/x86_64-linux-gnu/wine/wineserver \
		/usr/lib/i386-linux-gnu/wine/wineserver 2>/dev/null | head -n 1 || true)
	if [ -n "$WS" ]; then "$WS" -p 5 || true; else WINEDLLOVERRIDES= wine cmd /c exit >/dev/null 2>&1 || true; fi
	exec env TZ=UTC faketime -f "$LINK_TIME" wine "$TC/link$BIN/$exe" "$@"
fi
exec wine "$TC/link$BIN/$exe" "$@"
