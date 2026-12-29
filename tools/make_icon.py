#!/usr/bin/env python3
"""Generate a simple 512x512, 24-bit ORBIS BROWSER package icon."""
import struct
import zlib

W = H = 512
rows = []
for y in range(H):
    row = bytearray([0])
    for x in range(W):
        # Deep charcoal background with a subtle blue center glow.
        dx, dy = x - 256, y - 256
        glow = max(0.0, 1.0 - ((dx*dx + dy*dy) ** 0.5) / 430.0)
        r = int(12 + 4 * glow)
        g = int(17 + 24 * glow)
        b = int(25 + 43 * glow)
        # A simple geometric O/B monogram.
        in_outer = 112 <= x <= 400 and 112 <= y <= 400
        in_inner = 160 <= x <= 352 and 160 <= y <= 352
        if in_outer and not in_inner:
            r, g, b = 65, 181, 235
        # Central vertical cut and short horizontal bars form a stylized B.
        if 235 <= x <= 274 and 174 <= y <= 338:
            r, g, b = 232, 243, 250
        if 235 <= x <= 330 and ((194 <= y <= 224) or (278 <= y <= 308)):
            r, g, b = 232, 243, 250
        row.extend((r, g, b))
    rows.append(bytes(row))

def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)

png = b"\x89PNG\r\n\x1a\n"
png += chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
png += chunk(b"IDAT", zlib.compress(b"".join(rows), 9))
png += chunk(b"IEND", b"")
with open("sce_sys/icon0.png", "wb") as f:
    f.write(png)
