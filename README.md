# Diablo II Hausos

Decompiled source code of Diablo II 1.06, reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (patch 1.06 changes every DLL, Storm.dll included, and Game.exe;
D2VidTst.exe is the 1.04 file, Diablo II.exe the 1.00 file):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 49,192 | `656d88db587ca184b082d7bf4a2ad4632821ee963d7df46aa1216054092c8939` |
| `D2Lang.dll` | 77,865 | `0e0fc969c12413ec383222ec2dc8e923db99eafa00bff1887b2f287a221436b8` |
| `D2MCPClient.dll` | 49,198 | `04e045bc17bb6ce54bdb7d6187cdfa41a83c1e59a34784909c489b87bbc5ac55` |
| `D2Gdi.dll` | 49,192 | `620298450c100693ae4f75a51333b01d1da853cddcf4277e17b8efeea688a3cc` |
| `D2DDraw.dll` | 81,962 | `e7cb2a68c4a2d35f0881a4742f8502fdf61e8df6627d61c50b3d6f20754c5535` |
| `D2sound.dll` | 86,058 | `f0c8a3bb611b601a4955315a22e350eb3723e22d3bbefbf9854b5ad179a4d6aa` |
| `D2Launch.dll` | 159,787 | `a73fb488dc8b81c62ee97a547c317a47b4c1dd6471b8b6e6d854b3d7bf453196` |
| `D2Multi.dll` | 147,498 | `4c6d155af0720a9a8babec6f5fb1dec5bbf6e35bf62a12a733aa035d20d4c519` |
| `D2Glide.dll` | 94,250 | `f7c76b95ba0c3114f26458bb40a992980ca4c9cdc6a8fc402da48b8b25d3cd9d` |
| `D2Direct3D.dll` | 110,637 | `ab317cc147e90278cde0bb3149dde8a2761b82b9b0f58805be0fcd731fb244f0` |
| `D2Game.dll` | 827,433 | `0c0e7c5fe84014ef38f83c45cc3c82bab233ba88ca67e26890566791ef9cfcf7` |
| `D2Common.dll` | 573,483 | `f88fd4afb72b977b9a2076e12c32400a69dd3fef31f7af7fcccde406aad84fe4` |
| `Bnclient.dll` | 114,731 | `1baa233ba6cdb49c38a286b664361b6ab53fef7f89b1a424560788d82bf32f60` |
| `Fog.dll` | 172,070 | `0dc0e37fc076d9655d0876508853938807a9c5ee5a3ee8c375409052d7baa8f3` |
| `D2gfx.dll` | 81,960 | `c29335fc8206f6ed6a8509bb58b7bd5b60a806ca72f12ce7306644557ce791c3` |
| `D2Win.dll` | 143,400 | `214a3e0218f7e9e806beb76785fe0c842a9941e1dc02800dc618a7bc3f6e84f6` |
| `D2CMP.dll` | 159,784 | `1d7a7cff30fa58aecb03bf191e5365237d67c01e14b7326a433431c5b6289e7c` |
| `Storm.dll` | 266,280 | `aa9787002b7baa3b54d1aa602f8869252fe78e08a196a22723a58db33d2fa9bf` |
| `D2VidTst.exe` | 176,128 | `78d6a6b3a53e99672b36b2ab5ab5d88d012c0fa8d777951b3b166a61abef1df6` |
| `Game.exe` | 90,151 | `12ebeea18cd82097d96d0203c5d453a935c4288dd363d6d26e4718466017723c` (see below) |
| `Diablo II.exe` | 32,768 | `02cb5b72f4f7e32b3450c26ca59005a4077ac633adb8898e382abb5a31aa71a2` |
| `D2Client.dll` | 938,027 | `0bb6fb8869e3b5a744c3e6a9de65e31a5e7d3caef01a20949229abd97fdee9b1` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (419,971 bytes, sha256 `4712cd26668696d7d01b90b85d55b718601a6eecc95f0c9bab1e16b3f5d6e59c`) is this program (version 1.0.6.0) wrapped by the SecuROM 4.42.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.05b). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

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
This copy (branch v1.06) downloads the assets branch `v1.06`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, every other branch the assets branch of the same name (a version whose assets equal an older version's starts as a copy of that branch). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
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
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; every 1.04b - 1.06 module) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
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
