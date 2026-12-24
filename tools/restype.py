#!/usr/bin/env python3
"""restype.py OUT.res IN.res... NAME=ORDINAL... : join .res files into one (in order; the empty first entry of each
later file dropped) and give the entries of a named resource type an ordinal type instead.

rc 5.00 takes raw data for a user-defined type (`101 MYTYPE "file.bin"`), but reads a numeric type 5 as the DIALOG
keyword (RC2108), so a dialog template already compiled (a translation taken from the assets as raw
bytes) cannot be written as `101 5 "file.bin"`. The .rc names it with a stand-in type name
(`101 DIALOGBIN "1034/DIALOG-101.bin"`) and this step, between rc and cvtres, turns that type name into the ordinal
(DIALOGBIN=5 -> RT_DIALOG). Everything else (order, names, language, memory flags, data) is copied unchanged; the
input of cvtres, not the linked image, is rewritten. The join: cvtres 5.00 given two .res files keeps only the
last one. Used by build.sh (D2VidTst)."""
import struct
import sys


def ident(b, o):
    if struct.unpack_from('<H', b, o)[0] == 0xFFFF:
        return struct.unpack_from('<H', b, o + 2)[0], o + 4
    e = o
    while struct.unpack_from('<H', b, e)[0]:
        e += 2
    return b[o:e].decode('utf-16le'), e + 2


def pack_ident(v):
    if isinstance(v, int):
        return struct.pack('<HH', 0xFFFF, v)
    return v.encode('utf-16le') + b'\0\0'


def main(dst, srcs, maps):
    out, n = bytearray(), 0
    for k, src in enumerate(srcs):
        n += join(out, open(src, 'rb').read(), maps, k > 0)
    open(dst, 'wb').write(out)
    print('restype.py: %d entries retyped' % n)


def join(out, b, maps, skipempty):
    o, n = 0, 0
    while o < len(b):
        size, hsize = struct.unpack_from('<II', b, o)
        typ, p = ident(b, o + 8)
        name, p = ident(b, p)
        p = (p + 3) & ~3
        tail = b[p:o + hsize]            # DataVersion, MemoryFlags, LanguageId, Version, Characteristics
        data = b[o + hsize:o + hsize + size]
        if skipempty and size == 0 and typ == 0 and name == 0:
            o = (o + hsize + 3) & ~3
            continue
        if typ in maps:
            typ = maps[typ]; n += 1
        h = pack_ident(typ) + pack_ident(name)
        h += b'\0' * (-(8 + len(h)) % 4)
        out += struct.pack('<II', size, 8 + len(h) + len(tail)) + h + tail + data
        out += b'\0' * (-len(out) % 4)
        o = (o + hsize + size + 3) & ~3
    return n


if __name__ == '__main__':
    args = sys.argv[2:]
    srcs = [a for a in args if '=' not in a]
    if len(sys.argv) < 3 or not srcs:
        raise SystemExit(__doc__)
    main(sys.argv[1], srcs, {k.upper(): int(v) for k, v in (a.split('=') for a in args if '=' in a)})
