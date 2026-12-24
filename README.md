# Diablo II Hausos

Decompiled source code of Diablo II 1.05b, reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (patch 1.05b changes 14 DLLs and Game.exe; D2CMP, D2Client, D2Common and D2Game are the 1.05 files,
Storm.dll and D2VidTst.exe the 1.04 files, Diablo II.exe the 1.00 file):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 49,192 | `88d23cb6122e3b7ae1bdf5909b3e2467520ddae256bee4e6e2feab7d1cd35f37` |
| `D2Lang.dll` | 73,769 | `c28e73a02a9bb421167d72dd47812b4ed0e02d48991b3cb15059aeb562979f51` |
| `D2MCPClient.dll` | 49,198 | `1e6fab232b5d801ccb2566895bc7fff1e958b19c01c65ec734dc97042c9b7ab6` |
| `D2Gdi.dll` | 49,192 | `074afb4aaba2d218033c1899ea4b660d3092cb3e02e397139c5892cccc65c1d7` |
| `D2DDraw.dll` | 81,962 | `71f31ec37e54b0c4dcb55a48651337970b6a5512e6f61005b8302dd771dd4adf` |
| `D2sound.dll` | 86,058 | `d1860bda62e623371584841f3cb481501460edf8c3ee4f2751ae76e38ce3f709` |
| `D2Launch.dll` | 159,787 | `554de2fd5d47145ad908b61bbb40747274fffcd82517453dd74e9cd827cf1cd0` |
| `D2Multi.dll` | 147,498 | `2d27f2522249afc2e2cd689e171a3dadb11b9578dbf91eaad6fbee8414dbba7c` |
| `D2Glide.dll` | 94,250 | `3352db85e402910f3ec9d4718db095917a485787c67f5e9949696685335ff203` |
| `D2Direct3D.dll` | 110,637 | `31f6510673251eaffd70f55c66ddd835cd2ad2a2f2ae3d9cfaf1f2b03b15b083` |
| `D2Game.dll` | 827,433 | `d1baa433b8ef5c968ec64522941e77520f4ef40f1cab6871842552498e48b8d3` |
| `D2Common.dll` | 573,483 | `3a558813befbc8255c7e30b1569e2fbe42906078ba44f03911441c4fe675f25d` |
| `Bnclient.dll` | 114,731 | `94ea18872cac53bb638c2667c3eea4f08ff10fea8c0046b17f95b706eafb1462` |
| `Fog.dll` | 167,974 | `35be4cc90cf8ba3d7e1b59b6ccc2c051877f28424e4e774fd41bf25465e14702` |
| `D2gfx.dll` | 81,960 | `56a51b9aa47b1f74cfd9ab9099187242a40f3bfda95e358e81cacde5770dc302` |
| `D2Win.dll` | 143,400 | `6574aa5e1ee150b79abeb8d2702a06d929c3f2be2c71846bdb68af50c7f3afec` |
| `D2CMP.dll` | 159,784 | `8d49710bb56718d5c6b8168e9b09ac55b2ebae20480215b8310b089dc8e3f499` |
| `Storm.dll` | 266,280 | `2b6a27f223aac30d2d383f185705be55f43f37a687aa76ebe307a1035b6eea2d` |
| `D2VidTst.exe` | 176,128 | `78d6a6b3a53e99672b36b2ab5ab5d88d012c0fa8d777951b3b166a61abef1df6` |
| `Game.exe` | 49,152 | `0268cad40758abc6c3e96f1096175f61b4058615b7947779c19899e068348cf9` (see below) |
| `Diablo II.exe` | 32,768 | `02cb5b72f4f7e32b3450c26ca59005a4077ac633adb8898e382abb5a31aa71a2` |
| `D2Client.dll` | 938,027 | `dc57e38cedf8c46ad29ca5c5416afb6d249987a895741cc6355eca12899095f1` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (399,491 bytes, sha256 `efda7b5d5d03262aef0b661b1aa753625495b3b28bb2e3f1f13561babdeeb308`) is this program (version 1.0.5.1; the code is 1.05's) wrapped by the SecuROM 4.32.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.05). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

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
This copy (branch v1.05b) downloads the assets branch `v1.05b`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, every other branch the assets branch of the same name (a version whose assets equal an older version's starts as a copy of that branch). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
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
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; every 1.04b / 1.04c / 1.05 / 1.05b module) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>, <https://archive.org/details/X05-86592>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, D2Common, D2Game and D2Client have `STANDIN/` with empty files their links count (4, 7, 14 and 15); D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common has `hell/`, the D2Hell static library's files (D2gfx's is HellDebug.cpp; D2Win's Archive.cpp and HellBits.cpp; D2CMP's Archive.cpp and D2CmpMisc.cpp; D2Game's `D2HELL/CRC.cpp`); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`; D2Client has its sources in the original's folders (`MISC/`: files whose folder is not known), D2Hell's files `D2Hell/SRC/Archive.cpp`, `D2Hell/SRC/Window.cpp` (not linked in 1.04b), `HellFault.cpp`, `HellReport.cpp` and `HellMem.cpp`, `D2Client.rc`, its resources, and `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp4` / `sp4c2` selects VC6 SP4's compiler (or RTM's front end with SP4's back end), linker and C runtime |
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
