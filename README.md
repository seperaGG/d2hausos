# Diablo II Hausos

Decompiled source code of Diablo II 1.07 (Lord of Destruction), reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; all 22 modules of 1.07, the expansion disc's version, which rebuilds every file:

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 53,302 | `b2bf278c4f13d457aee701795ebdf3abe5668e8476399c598d272a1fd4028eb2` |
| `D2Lang.dll` | 77,879 | `d4fd2f9625bbaf746203ef98c5876c82802b0de861dc1ebdba4e887ad04c843c` |
| `D2MCPClient.dll` | 49,212 | `7d759347355e3f25d0cfca80e3b4f40f8938d71ecf6334564a3a6623d7386fc0` |
| `D2Gdi.dll` | 53,302 | `8a63072935d74b4a783985deabe3756ea4c048b3a5a481be01bce1b1e102840e` |
| `D2DDraw.dll` | 81,976 | `718754ff75cd81f506ede297cf0fb96aa95d663952464f467c2e66a7c49104c4` |
| `D2sound.dll` | 90,168 | `2c2625b5371f9f2c7e9b1125563edc9c5645b18344d1b3f239fdeb02915a84b7` |
| `D2Launch.dll` | 176,185 | `292ed20df036d6bb21cf2df5ace0f4b6d346ef769da2099b3b141eab77bff36b` |
| `D2Multi.dll` | 151,608 | `a5d7baf947a9ae47172976ccfab7e565239ffda6418f11b0d7d45cc8103fa745` |
| `D2Glide.dll` | 94,264 | `042d82ffb52d6da600cee408de68d861c04d4cd132f20bcdcac6190d0b06beac` |
| `D2Direct3D.dll` | 110,651 | `cb1437e7aa435748842042f123398ba51152d9b7b879dad1afb877d16ce48fe8` |
| `D2Game.dll` | 999,479 | `a9f8f9c014a760b568212c99f17f2c1b4e0e4d6082f9971d04bd3250fa931927` |
| `D2Common.dll` | 700,473 | `646f0dc49a50be136437e42acf8a0c8e5c0e5c5c8984d32811312cf3075f6e1b` |
| `Bnclient.dll` | 118,841 | `e72b6065ae0a6e72a49245e4824276036fb0c4cb542702f1b24139bee69ffcb8` |
| `Fog.dll` | 176,180 | `896f09a25a4fdcc36b99cf56991feb2c897cbd8d0351a49b8bac2fbd5f3a1b1a` |
| `D2gfx.dll` | 81,974 | `e0368aa137784da3897b000605bbbcc059b324ece0c39d1157349ead20e3b7e5` |
| `D2Win.dll` | 163,894 | `5db1c83b1f57dbfc65b835eb09a6b2925e340e64196263b6b30b9e51a2c40e6a` |
| `D2CMP.dll` | 159,798 | `08535bef41b29b1f2951dd66d670008a5e3ab727c99f676020bde4a937ac8765` |
| `Storm.dll` | 266,280 | `602dcd199e9fc7e109933ca2e2fa8722e5a2a97e00eeed37b600a62b6e9f316c` |
| `D2VidTst.exe` | 163,840 | `4143fef1a244eee82edc90052bc7aba26bfbab29832e39456132af19d332274f` |
| `Game.exe` | 94,261 | `5b22bfa40478e40bdfce4c41754d1c6309b269b50148e07d41d0a0e42ecd826a` (see below) |
| `Diablo II.exe` | 36,864 | `147e33cc5d2dd9520d143847b35c1c8410a432c605155e0d9678b5b9450a7938` |
| `D2Client.dll` | 1,175,609 | `f9cb265e6bda8437a474bf53436ea782515620c4b64d84bb62ef1b8cbcc13b7a` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (424,067 bytes, sha256 `dd899789710b768682cb063854932510c6116b503a829fe0632cfd5383e579e6`) is this program (version 1.0.7.0) wrapped by the SecuROM 4.47.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.06b). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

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
This copy (branch v1.07) downloads the assets branch `v1.07`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, v1.01 uses `v1.01`, v1.02 uses `v1.02`, v1.03 uses `v1.03`, v1.04b uses `v1.04b`; v1.04c, v1.05, v1.05b, v1.06 and v1.06b use `v1.04b` too, since none of the assets their builds read differs from 1.04b's; v1.07 uses `v1.07`, 1.04b's files with the two new expansion icons of Game.exe (group 103) and Diablo II.exe (group 101). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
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
| Visual C++ 6.0 SP3 back end, cvtres and link (c2.dll 12.00.8447, cvtres 5.00.1736, link 6.00.8447; decomp.me's msvc6.3 package, for Storm, D2VidTst and Diablo II.exe) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://archive.org/download/ms-vc20/MSVC20.ISO> (item page <https://archive.org/details/ms-vc20>) | `a4f7a2b142b285eb874eb357b8642723694b72544555cbe718bb40b2f75ff3f3` |
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; the 1.04b - 1.07 DLLs but Storm 1.07, and Game.exe) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
| DirectX 8.0 SDK (only its ddraw.lib, dsound.lib and dxguid.lib, for D2DDraw, D2Direct3D and D2sound; a self-extracting zip that `setup.sh` reads as a zip and never runs) | <https://archive.org/download/dx8sdk/dx8sdk.exe> | `719f8fe4f02af5f435aac4a90bf9ef958210e6bd1d1e9715f26d13b10a73cb6c` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>, <https://archive.org/details/X05-86592>, <https://archive.org/details/dx8sdk>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, Fog, D2Common, D2Game and D2Client have `STANDIN/` with empty files their links count (4, 1, 4, 8 and 11); D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common has `hell/`, the D2Hell static library's files (D2gfx's is HellDebug.cpp; D2Win's Archive.cpp and HellBits.cpp; D2CMP's Archive.cpp and D2CmpMisc.cpp; D2Game's `D2HELL/CRC.cpp`); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`; D2Client has its sources in the original's folders (`MISC/`: files whose folder is not known), D2Hell's files `D2Hell/SRC/Archive.cpp`, `D2Hell/SRC/Window.cpp` (not linked since 1.04b), `HellFault.cpp`, `HellReport.cpp` and `HellMem.cpp`, and `D2Client.rc`, its resources) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp4` / `sp4c2` selects VC6 SP4's compiler (or RTM's front end with SP4's back end), linker and C runtime; `D2_TOOLSET=sp3c2` VC6 SP3's back end, linker and cvtres with the RTM C runtime; `D2_DXSDK=1` / `D2_VCLIB=1` link with the DirectX 8.0 SDK's / Visual C++'s own import libraries first; `D2_DDRIVE=1` gives Wine a D: drive (Storm's PDB path) |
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
