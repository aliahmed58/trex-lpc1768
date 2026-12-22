from pathlib import Path
from PIL import Image

WIDTH = 260
HEIGHT = 56
ROW_BYTES = (WIDTH + 7) // 8  # 33 bytes per row (264 bits; last 4 bits of row are padding)


def png_to_c_array(
    src_path: str,
    out_header: str = "sprite.h",
    symbol: str = "sprite_sheet",
    luma_threshold: int = 128,
    msb_first: bool = True,
    bg_is_black: bool = False,
) -> None:
    img = Image.open(src_path).convert("L")
    if img.size != (WIDTH, HEIGHT):
        img = img.resize((WIDTH, HEIGHT), Image.NEAREST)

    pixels = list(img.get_flattened_data())
    chroma_key = 1 if bg_is_black else 0
    packed = []

    for y in range(HEIGHT):
        row_start = y * WIDTH
        for byte_idx in range(ROW_BYTES):
            byte_val = 0
            for bit in range(8):
                x = byte_idx * 8 + bit
                if x < WIDTH:
                    # 1 for black (dark) pixel, 0 for white (bright) pixel
                    is_black = 1 if pixels[row_start + x] < luma_threshold else 0
                    if msb_first:
                        byte_val |= is_black << (7 - bit)
                    else:
                        byte_val |= is_black << bit
            packed.append(byte_val)

    lines = [
        "#ifndef _SPRITESHEET_H",
        "#define _SPRITESHEET_H",
        "",
        "#include <stdint.h>",
        "",
        f"#define {symbol.upper()}_WIDTH       {WIDTH}",
        f"#define {symbol.upper()}_HEIGHT      {HEIGHT}",
        f"#define {symbol.upper()}_ROW_BYTES   {ROW_BYTES}",
        f"#define {symbol.upper()}_CHROMA_KEY  {chroma_key}",
        "",
        f"static const uint8_t {symbol}[{len(packed)}] = {{",
    ]

    for i in range(0, len(packed), ROW_BYTES):
        row = ", ".join(f"0x{v:02X}" for v in packed[i : i + ROW_BYTES])
        lines.append(f"    {row},")

    lines.append("};")
    lines.append("#endif")
    Path(out_header).write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    png_to_c_array("./spritesheet.png", "../Source/util/sprite.h", "sprite_sheet")
