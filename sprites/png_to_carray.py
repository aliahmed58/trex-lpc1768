from pathlib import Path
from PIL import Image

WIDTH = 260
HEIGHT = 56


def rgb_to_rgb565(r: int, g: int, b: int) -> int:
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)


def png_to_c_array(
    src_path: str,
    out_header: str = "sprite.h",
    symbol: str = "sprite_sheet",
    key_rgb565: int = 0x07C3,
    alpha_threshold: int = 128,
    swap_bytes: bool = False,
) -> None:
    img = Image.open(src_path).convert("RGBA")
    if img.size != (WIDTH, HEIGHT):
        img = img.resize((WIDTH, HEIGHT), Image.NEAREST)

    values = []
    for r, g, b, a in img.get_flattened_data():
        if a < alpha_threshold:
            val = key_rgb565
        else:
            val = rgb_to_rgb565(r, g, b)
        if swap_bytes:
            val = ((val & 0x00FF) << 8) | ((val & 0xFF00) >> 8)
        values.append(val)

    lines = [
        "#ifndef _SPRITESHEET_H"
        "",
        "#define _SPRITESHEET_H"
        "",
        "#include <stdint.h>",
        "",
        f"#define {symbol.upper()}_WIDTH  {WIDTH}",
        f"#define {symbol.upper()}_HEIGHT {HEIGHT}",
        f"#define {symbol.upper()}_CHROMA_KEY    0x{key_rgb565:04X}",
        "",
        f"static const uint16_t {symbol}[{WIDTH * HEIGHT}] = {{",
    ]

    for i in range(0, len(values), 12):
        row = ", ".join(f"0x{v:04X}" for v in values[i : i + 12])
        lines.append(f"    {row},")

    lines.append("};")
    lines.append("#endif")
    Path(out_header).write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    png_to_c_array("./spritesheet.png", "../Source/util/sprite.h", "sprite_sheet")
