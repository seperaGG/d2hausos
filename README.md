# Diablo II Hausos

Decompiled source code of Diablo II 1.06b, reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (patch 1.06b changes every DLL, Storm.dll included, and Game.exe;
D2VidTst.exe is the 1.04 file, Diablo II.exe the 1.00 file):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 49,204 | `78db631a4402d8043033ec5b4a5cb1c856c93df5f0f9e5883bce0ac6207ca3e3` |
| `D2Lang.dll` | 77,877 | `dfb732569d58aea26f872113e4e6cef8757ef192c578e649aabb3db3c3da2a62` |
| `D2MCPClient.dll` | 49,210 | `dd26ede072ce5d5e47fea24b5945ad27dc28df6612ba0aa970521575736d0902` |
| `D2Gdi.dll` | 49,204 | `41bb7b2342f48c1977c07bb550eaad3b8b9ea0196cecbbf7da3dc52486c88851` |
| `D2DDraw.dll` | 81,974 | `467ec05bb4df16802a7b3a8b7cf86750eee6798d58eda4be299514e7692f952e` |
| `D2sound.dll` | 86,070 | `4e209c1515d4e361d48fb2e49c8d5b958061b811317cc0fa45e52d1cbef53fc5` |
| `D2Launch.dll` | 159,799 | `140cca4d6d202c5c3f7b0a16613d3006b8946b50d926641a69e99e548ca054f5` |
| `D2Multi.dll` | 147,510 | `f8224bc8dbdffe62dc7532542e582759040326142fbb92624979f33760ae4c95` |
| `D2Glide.dll` | 94,262 | `fb818b70349e4803ef57ba1db8dd128bc3084b5f8a81e2addcd09effd2c733c5` |
| `D2Direct3D.dll` | 110,649 | `3e573ba7c05b872dcf09fb732471373100e597d5f03f9648ebc791a0d5846ea9` |
| `D2Game.dll` | 831,541 | `e9092651a984f6d0e74aba8f3981371e66c7bb8be0788ba13a97b9c4f777887b` |
| `D2Common.dll` | 573,495 | `9fc59fb641248d4583233e32e5136e5f03c33a4a81960c89505555c2a485e398` |
| `Bnclient.dll` | 114,743 | `8793c0b9722dc26686643119afa2c9f050d4c5a52690864fded27bd75c391f3b` |
| `Fog.dll` | 167,986 | `cc1ea2180e58b61fe98a5efbbdc9b257ae20b48d38a9623ab572f7f162d0457a` |
| `D2gfx.dll` | 81,972 | `cbbc22865b943e8f9e58d0ea7f859deb8726b6e311cde65915cbfb88d6dedeb0` |
| `D2Win.dll` | 147,508 | `43d70fa87c2f7e32f474a5f1fd319c23cc924e2e5698ace299022fdaabe625b7` |
| `D2CMP.dll` | 159,796 | `bb36095ddcdcb829bfcb09e23d554187995cff7055164eba125db1b85f1b7de6` |
| `Storm.dll` | 266,280 | `db832a0b328b134e65bceb1b519bbf66e3979a9d8baa61e9756a80522ec58f45` |
| `D2VidTst.exe` | 176,128 | `78d6a6b3a53e99672b36b2ab5ab5d88d012c0fa8d777951b3b166a61abef1df6` |
| `Game.exe` | 90,163 | `0c26609e97cade69294d0da1aee6d1a9adde737259bbb6a5252bac3aa4022daa` (see below) |
| `Diablo II.exe` | 32,768 | `02cb5b72f4f7e32b3450c26ca59005a4077ac633adb8898e382abb5a31aa71a2` |
| `D2Client.dll` | 938,039 | `ff471bb7ed6e7a2e95166c998e6693a2ab0066ab0a9e420314bf02c9f005389b` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (419,971 bytes, sha256 `cf5647d244f2655ca09778704a0068bd965872adcd504dc43d519550f6ed5c8c`) is this program (version 1.0.6.0, as in 1.06) wrapped by the SecuROM 4.47.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.06). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

## Requirements

Linux x86-64 with: `wine` (10.0 tested, with 32-bit support), `faketime`, `python3` (3.8+), `curl`, `7z`, `cabextract`.

Debian/Ubuntu: `sudo apt install wine wine32:i386 faketime python3 curl p7zip-full cabextract`
(for `wine32:i386`, run `sudo dpkg --add-architecture i386 && sudo apt update` first).

## Build

```sh
sh setup.sh     # one time: downloads ~2 GB, unpacks the toolchain into toolchain/
sh build.sh     # builds every module into out/ and checks each sha256
```

`build.sh` ends with one `OK` line per module (`out/D2Net.dll: OK`, ...). Use a path without spaces.

Bnclient.dll, D2CMP.dll, Storm.dll, D2Client.dll, D2VidTst.exe, Game.exe and Diablo II.exe also need data that is not in this repository (Blizzard's data: three tables, Storm's public key and palette, five icons, D2VidTst's eight translations). The build
downloads them on every run from https://github.com/seperaGG/d2hausos-assets (`tools/fetch-assets.sh`, into
out/assets; needs git and network). `PROP=<dir> sh build.sh` uses a local copy of that repository instead.
This copy (branch v1.06b) downloads the assets branch `v1.06b`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, every other branch the assets branch of the same name (a version whose assets equal an older version's starts as a copy of that branch). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
assets branch; the line `assets: branch ..., commit ...` in the build output shows which one was used.

## Downloads

`setup.sh` fetches these and checks their sha256. If a download fails (archive.org is sometimes slow or returns
500), download it yourself into `downloads/` under the same file name and run `setup.sh` again.

| what | link | sha256 |
|---|---|---|
| Visual Studio 6.0 Enterprise, disc 1 (cl 12.00.8168, link 6.00.8168) | <https://archive.org/download/X04-62912/1999-02_X04-62912_X04-62912_VSE60I_01.7z> | `7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348` |
| Platform SDK, April 2000 (headers, system import libraries, msvcrt.dll) | <https://archive.org/download/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> | `d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f` |
| Platform SDK, September 1999 (MSDN October 1999 disc 6; only its ddraw.lib, for D2VidTst) | <https://archive.org/download/msdn-disc6-october-1999-x05-05207/1_PLATSDK.iso> | `6ebf3a588079468faded09f1877296887e1d18d26a4298caabfb26a0fce1221b` |
| wibo 1.2.0 (runs cl and lib on Linux) | <https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686> | `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304` |
| Visual C++ 6.0 SP3 back end and cvtres (c2.dll 12.00.8447, cvtres 5.00.1736; decomp.me's msvc6.3 package, for Diablo II.exe) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://archive.org/download/ms-vc20/MSVC20.ISO> (item page <https://archive.org/details/ms-vc20>) | `a4f7a2b142b285eb874eb357b8642723694b72544555cbe718bb40b2f75ff3f3` |
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; every 1.04b - 1.06b module) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
| DirectX 8.0 SDK (only its ddraw.lib, dsound.lib and dxguid.lib, for D2DDraw, D2Direct3D and D2sound; a self-extracting zip that `setup.sh` reads as a zip and never runs) | <https://archive.org/download/dx8sdk/dx8sdk.exe> | `719f8fe4f02af5f435aac4a90bf9ef958210e6bd1d1e9715f26d13b10a73cb6c` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>, <https://archive.org/details/X05-86592>, <https://archive.org/details/dx8sdk>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, D2Common, D2Game and D2Client have `STANDIN/` with empty files their links count (4, 7, 14 and 15); D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common has `hell/`, the D2Hell static library's files (D2gfx's is HellDebug.cpp; D2Win's Archive.cpp and HellBits.cpp; D2CMP's Archive.cpp and D2CmpMisc.cpp; D2Game's `D2HELL/CRC.cpp`); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`; D2Client has its sources in the original's folders (`MISC/`: files whose folder is not known), D2Hell's files `D2Hell/SRC/Archive.cpp`, `D2Hell/SRC/Window.cpp` (not linked in 1.04b), `HellFault.cpp`, `HellReport.cpp` and `HellMem.cpp`, `D2Client.rc`, its resources, and `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp4` / `sp4c2` selects VC6 SP4's compiler (or RTM's front end with SP4's back end), linker and C runtime; `D2_DXSDK=1` links with the DirectX 8.0 SDK's libraries |
| `tools/bin2inc.py`, `tools/fetch-assets.sh`, `tools/restype.py` | write a downloaded table as a C initializer list; download the assets; join D2VidTst's resource files and give its compiled dialogs their resource type |
| `tools/sdk-include.py` | rebuilds the SDK's header directory from its cabinet files |

`toolchain/`, `downloads/` and `out/` are created by the scripts and are not part of the repository.

## License and disclaimer

The source code and scripts in this folder are released under the MIT License; see [`LICENSE`](LICENSE). The
license covers only this project's own files. It does not cover the Microsoft tools and SDK, Intel's `ijl11.lib` and PKWARE's `IMPLODE.LIB` that
`setup.sh` downloads, nor any Diablo II game files, which remain the property of their respective owners.

Diablo II Hausos is an unofficial, fan-made project. It is not affiliated with, endorsed, sponsored or approved by
Blizzard Entertainment, Inc. Diablo, Diablo II, Blizzard and Blizzard Entertainment are trademarks or registered
trademarks of Blizzard Entertainment, Inc. in the U.S. and/or other countries. All other trademarks are the property
of their respective owners.
