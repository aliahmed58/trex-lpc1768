from pathlib import Path
from PIL import Image

WIDTH = 260
HEIGHT = 56


def png_to_c_array(
    src_path: str,
    out_header: str = "sprite.h",
    symbol: str = "sprite_sheet",
    key_u8: int = 0xA0,
    alpha_threshold: int = 128,
) -> None:
    img = Image.open(src_path).convert("RGBA")
    if img.size != (WIDTH, HEIGHT):
        img = img.resize((WIDTH, HEIGHT), Image.NEAREST)

    # Convert to grayscale/8-bit luminance if needed, or read single-channel values
    # Assumes the source pixels already sit within 0..255 (excluding the chroma key).
    gray = img.convert("L")
    alphas = [a for _, _, _, a in img.get_flattened_data()]
    luma = list(gray.get_flattened_data())

    values = []
    for px, a in zip(luma, alphas):
        if a < alpha_threshold:
            val = key_u8 & 0xFF
        else:
            val = px & 0xFF
        values.append(val)

    lines = [
        "#ifndef _SPRITESHEET_H",
        "#define _SPRITESHEET_H",
        "",
        "#include <stdint.h>",
        "",
        f"#define {symbol.upper()}_WIDTH  {WIDTH}",
        f"#define {symbol.upper()}_HEIGHT {HEIGHT}",
        f"#define {symbol.upper()}_CHROMA_KEY    0x{key_u8:02X}",
        "",
        f"static const uint8_t {symbol}[{WIDTH * HEIGHT}] = {{",
    ]

    for i in range(0, len(values), 16):
        row = ", ".join(f"0x{v:02X}" for v in values[i : i + 16])
        lines.append(f"    {row},")

    lines.append("};")
    lines.append("#endif")
    Path(out_header).write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    png_to_c_array("./spritesheet.png", "../Source/util/sprite.h", "sprite_sheet")
