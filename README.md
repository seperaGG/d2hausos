# Diablo II Hausos

Decompiled source code of Diablo II 1.08 (Lord of Destruction), reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (patch 1.08 rebuilds every DLL, Game.exe and D2VidTst.exe and
keeps 1.07's Diablo II.exe):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 53,302 | `8bc41bd93d71a19524f9d7bdcb01631f0fc449d752a0026739a03ef6a9cf2500` |
| `D2Lang.dll` | 77,879 | `99d5883ddbab77ab0010fbdd410a6eb013dda6660a91b8ad458f1ab8e49a40ec` |
| `D2MCPClient.dll` | 49,212 | `41ea4462b97089510b2229f8ecfda211368095f9c6391dd24edfe5ebb5b18af2` |
| `D2Gdi.dll` | 53,302 | `c5c3a52637055e17991a9061c95fb3172fb2a6d20621717ca2fe8362b8d7bfab` |
| `D2DDraw.dll` | 81,976 | `eabe76f81f98a0bd5f1436d319a7ed1118d88c3f854a1ea294f883e901acbb71` |
| `D2sound.dll` | 90,168 | `3af5881eb81dac7d13e62d0544d23fabbaf80af444cf6c5ad1cbf8faf7e09b4a` |
| `D2Launch.dll` | 176,185 | `6b6567588a23a7e8af732032d82e54f15a483b74f85ac0c8fecae6ee7bef85d1` |
| `D2Multi.dll` | 151,608 | `4f8a6fe1ecc2e115000a45289c551bb0f7bb48b34d2818c3ddf869fd22d02a11` |
| `D2Glide.dll` | 94,264 | `a676a5d8caefcaf2531eec9848f9c93c1b6afdc6f3b218c025aa6ec827bd1d1f` |
| `D2Direct3D.dll` | 114,747 | `24ac5bf1d4ea008b398634445ee5ce90d8abd08387d187e4f040d2cecf1b7c97` |
| `D2Game.dll` | 1,003,575 | `ec4f46c8c33781e073a701928a3bac13a2adec0579e9c3f2c0664851e92e9239` |
| `D2Common.dll` | 688,185 | `36757ae17bf619f7002143aeb7bb90ed355a0038da5df8fd0f2752b194eb51d2` |
| `Bnclient.dll` | 118,841 | `03c55dd99b1efd778b3bcf82ef2cf5b4721f36a4ea9dc38583b6567425e5fa5a` |
| `Fog.dll` | 172,084 | `106d3de9c2685d6a6dc9239130cdb0d34cc8cb260a1d28003bf672d7f4e779d9` |
| `D2gfx.dll` | 81,974 | `f38149aa5e9f8294cfec19fb39c2fbfa986bd9525197bcdd1e7da3490f243c5f` |
| `D2Win.dll` | 163,894 | `1dad35cf762be384b477903e8249d4a43ff28a8719bc3c46fd0db73abca05895` |
| `D2CMP.dll` | 159,798 | `fbe6d3d9c886696de1c23e25b009cf6a12294f3285bdb161c4748ef446a7c944` |
| `Storm.dll` | 266,294 | `b2daf60f5d98d660725486ef34328db6151d99f78f37ebff91179de6acc3c97b` |
| `D2VidTst.exe` | 176,128 | `b7573fbd9b4527d499f1761dc4bebbc2ca0fecc5f60357cb3f40218b51b9a29d` |
| `Game.exe` | 94,261 | `162e5d043f41c852f78e6f9d47cce3714f2963d429b3049a8c71f2c7d21a36f7` (see below) |
| `Diablo II.exe` | 36,864 | `147e33cc5d2dd9520d143847b35c1c8410a432c605155e0d9678b5b9450a7938` |
| `D2Client.dll` | 1,126,457 | `9d7e8a3f7f9c4dba2e8bea769003d9d3846d06e8c87c3b672833839141df9a8b` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (428,163 bytes, sha256 `ee2dff122fd2b373ae8cff38ed48ddbd9032ddad916a5d0a93f2b40f8e7b9217`) is this program (version 1.0.8.28) wrapped by the SecuROM 4.49.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.07). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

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
This copy (branch v1.08) downloads the assets branch `v1.08`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, every other branch the assets branch of the same name (a version whose assets equal an older version's starts as a copy of that branch). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
assets branch; the line `assets: branch ..., commit ...` in the build output shows which one was used.

## Downloads

`setup.sh` fetches these and checks their sha256. If a download fails (archive.org is sometimes slow or returns
500), download it yourself into `downloads/` under the same file name and run `setup.sh` again.

| what | link | sha256 |
|---|---|---|
| Visual Studio 6.0 Enterprise, disc 1 (cl 12.00.8168, link 6.00.8168) | <https://archive.org/download/X04-62912/1999-02_X04-62912_X04-62912_VSE60I_01.7z> | `7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348` |
| Platform SDK, April 2000 (headers, system import libraries, msvcrt.dll) | <https://archive.org/download/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> | `d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f` |
| Platform SDK, September 1999 (MSDN October 1999 disc 6; only its ddraw.lib, for 1.07's D2VidTst; no module of this copy links it) | <https://archive.org/download/msdn-disc6-october-1999-x05-05207/1_PLATSDK.iso> | `6ebf3a588079468faded09f1877296887e1d18d26a4298caabfb26a0fce1221b` |
| wibo 1.2.0 (runs cl and lib on Linux) | <https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686> | `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304` |
| Visual C++ 6.0 SP3 back end, cvtres and link (c2.dll 12.00.8447, cvtres 5.00.1736, link 6.00.8447; decomp.me's msvc6.3 package, for Diablo II.exe and the two D2Hell files of D2VidTst) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://archive.org/download/ms-vc20/MSVC20.ISO> (item page <https://archive.org/details/ms-vc20>) | `a4f7a2b142b285eb874eb357b8642723694b72544555cbe718bb40b2f75ff3f3` |
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; the 1.04b - 1.08 DLLs but Storm 1.07, and Game.exe) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
| Visual Studio 6.0 Service Pack 5 (cl 12.00.8804, c1 12.00.8867, c1xx 12.00.8964, link 6.00.8447, cvtres 5.00.1736 and the SP5 C runtime libraries, for D2VidTst; a self-extracting archive that `setup.sh` reads with 7z and cabextract and never runs) | <https://archive.org/download/vcpp5/vs6sp5.exe> | `10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604` |
| Visual C++ 6.0 Processor Pack (only its back end c2.dll 13.00.9044, for D2VidTst; a self-extracting archive that `setup.sh` reads with 7z and never runs) | <https://archive.org/download/vcpp5/vcpp5.exe> | `96817df1bb0cb58e5b1d0fbcc5b993a63548182add1fbff66365401203ecfb6c` |
| DirectX 8.0 SDK (only its ddraw.lib, dsound.lib and dxguid.lib, for D2DDraw, D2Direct3D, D2sound and D2VidTst; a self-extracting zip that `setup.sh` reads as a zip and never runs) | <https://archive.org/download/dx8sdk/dx8sdk.exe> | `719f8fe4f02af5f435aac4a90bf9ef958210e6bd1d1e9715f26d13b10a73cb6c` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>, <https://archive.org/details/X05-86592>, <https://archive.org/details/vcpp5>, <https://archive.org/details/dx8sdk>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, Fog, D2Common and D2Game have `STANDIN/` with empty files their links count (4, 1, 4 and 8); D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2gfx, D2Win and D2CMP carry the D2Hell library files they link (D2gfx HellDebug.cpp; D2Win Archive.cpp and HellBits.cpp; D2CMP Archive.cpp and D2CmpMisc.cpp; D2Game `D2HELL/CRC.cpp`); D2Common has `hell/`, the D2Hell static library's files; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp4` / `sp4c2` selects VC6 SP4's compiler (or RTM's front end with SP4's back end), linker and C runtime; `D2_TOOLSET=sp3c2` VC6 SP3's back end, linker and cvtres with the RTM C runtime; `D2_TOOLSET=sp5pp` VC6 SP5's compiler front end, linker and C runtime with the Processor Pack's back end (D2VidTst); `D2_DXSDK=1` / `D2_VCLIB=1` link with the DirectX 8.0 SDK's / Visual C++'s own import libraries first; `D2_DDRIVE=1` gives Wine a D: drive (1.07's Storm PDB path; not used by 1.08) |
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
