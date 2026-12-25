from pathlib import Path
from PIL import Image

FG_COLOR_1 = 0xCB24  # RGB565 from 0xCF651D
BG_COLOR = 0xD5D4  # RGB565 from 0xD8BBA7
DARK_COLOR = 0x2106  # RGB565 from 0x222034
GREEN_COLOR = 0x6DE6  # RGB565 from 0x6ABE30

WIDTH = 264
HEIGHT = 64
PIXELS_PER_BYTE = 4
BITS_PER_PIXEL = 2

SOURCE_TO_CODE = {
    0xD8BBA7: 0b00,  # tan/beige
    0xCF651D: 0b01,  # orange
    0x222034: 0b10,  # dark purple/slate
    0x6ABE30: 0b11,  # green
}


def iter_rgb_pixels(img: Image.Image):
    if hasattr(img, "get_flattened_data"):
        return img.get_flattened_data()
    return img.getdata()


def pack_spritesheet(png_path: Path, out_dir: Path) -> None:
    img = Image.open(png_path).convert("RGB")
    if img.size != (WIDTH, HEIGHT):
        raise ValueError(f"Expected {WIDTH}x{HEIGHT}, got {img.size[0]}x{img.size[1]}")

    total_pixels = WIDTH * HEIGHT
    packed = bytearray(total_pixels // PIXELS_PER_BYTE)

    for i, (r, g, b) in enumerate(iter_rgb_pixels(img)):
        rgb = (r << 16) | (g << 8) | b
        if rgb not in SOURCE_TO_CODE:
            raise ValueError(f"Unexpected color 0x{rgb:06x} at ({i % WIDTH}, {i // WIDTH})")

        code = SOURCE_TO_CODE[rgb]
        packed[i >> 2] |= (code & 0x03) << ((i & 3) * BITS_PER_PIXEL)

    out_dir.mkdir(parents=True, exist_ok=True)
    byte_count = len(packed)

    header_content = f"""#ifndef SPRITE_H
#define SPRITE_H

#include <stdint.h>

#define SPRITE_SHEET_WIDTH {WIDTH}
#define SPRITE_SHEET_HEIGHT {HEIGHT}
#define SPRITE_PIXELS_PER_BYTE {PIXELS_PER_BYTE}
#define SPRITE_BITS_PER_PIXEL {BITS_PER_PIXEL}
#define SPRITE_DATA_SIZE {byte_count}
#define SPRITE_PALETTE_SIZE 4U

#define FG_COLOR_1 0x{FG_COLOR_1:04X}U
#define BG_COLOR 0x{BG_COLOR:04X}U
#define DARK_COLOR 0x{DARK_COLOR:04X}U
#define GREEN_COLOR 0x{GREEN_COLOR:04X}U

extern const uint16_t sprite_palette[SPRITE_PALETTE_SIZE];
extern const uint8_t sprite_data[SPRITE_DATA_SIZE];

#endif /* SPRITE_H */
"""

    rows = [
        "    " + ", ".join(f"0x{b:02X}" for b in packed[off:off + 16])
        for off in range(0, byte_count, 16)
    ]
    # Joined outside the f-string: backslashes in f-string expressions need Python 3.12+
    rows_text = ",\n".join(rows)

    source_content = f"""#include "sprite.h"

const uint16_t sprite_palette[SPRITE_PALETTE_SIZE] = {{
    BG_COLOR,
    FG_COLOR_1,
    DARK_COLOR,
    GREEN_COLOR,
}};

const uint8_t sprite_data[SPRITE_DATA_SIZE] = {{
{rows_text}
}};
"""

    (out_dir / "sprite.h").write_text(header_content, encoding="utf-8")
    (out_dir / "sprite.c").write_text(source_content, encoding="utf-8")


if __name__ == "__main__":
    base = Path(__file__).resolve().parent
    out_dir = (base / "../Source/util").resolve()
    pack_spritesheet(base / "spritesheet.png", out_dir)