#!/usr/bin/env python3
"""Generate QGLE application/document icons from six SVG masters.

Dependencies: resvg_py Pillow. macOS .icns additionally needs iconutil.
"""
import argparse
import io
import platform
import subprocess
import sys
from pathlib import Path
from PIL import Image
import resvg_py


ICON_STYLE     = "minimal"
REPO_ROOT      = Path(__file__).resolve().parent.parent
GRAPHICS_NAME  = "graphics"
PACKAGING_NAME = "packaging"
GRAPHICS_DIR   = REPO_ROOT / GRAPHICS_NAME
PNG_DIR        = GRAPHICS_DIR / "png"
SVG_DIR        = GRAPHICS_DIR / ICON_STYLE
PACKAGING_DIR  = REPO_ROOT / PACKAGING_NAME
WINDOWS_DIR    = PACKAGING_DIR / "windows"
MACOS_DIR      = PACKAGING_DIR / "macos"
LINUX_DIR      = PACKAGING_DIR / "linux"

SIZES     = (16, 32, 48, 64, 128, 256, 512, 1024)
ICO_SIZES = (16, 24, 32, 48, 64, 128, 256)
VARIANTS  = ("dark", "light", "transparent")
KINDS     = ("icon", "document")

def print_path(path):
    print(Path(path).relative_to(REPO_ROOT).as_posix())

def render(svg, size):
    import resvg_py
    from PIL import Image
    import io

    svg_string = svg.read_text(encoding="utf-8")

    png_data = resvg_py.svg_to_bytes(
        svg_string=svg_string,
        width=size,
        height=size
    )

    with Image.open(io.BytesIO(png_data)) as image:
        return image.convert("RGBA")


def write_icns(output, png_dir, kind):
    source = png_dir / f"gle-{kind}-dark-1024.png"

    with Image.open(source) as image:
        image.save(output, format="ICNS")

def generate(target):
    PNG_DIR.mkdir(parents=True, exist_ok=True)
    print(f"Icon SVG source folder {SVG_DIR}")
    print(f"Generating PNG files in {Path(PNG_DIR).relative_to(REPO_ROOT).as_posix()}")
    for kind in KINDS:
        for variant in VARIANTS:
            svg = SVG_DIR / f"gle-{kind}-{variant}.svg"
            if not svg.is_file():
                raise FileNotFoundError(f"Missing SVG master: {svg}")
            for size in SIZES:
                outfile = f"gle-{kind}-{variant}-{size}.png"
                render(svg, size).save(PNG_DIR / outfile)
                print_path(PNG_DIR/outfile)

    # Qt resource aliases are stable and include multiple resolutions.
    print("Generating qrc file")
    lines = ['<RCC>', '  <qresource prefix="/icons">']
    for kind in KINDS:
        for variant in VARIANTS:
            for size in SIZES:
                name = f"gle-{kind}-{variant}-{size}.png"
                lines.append(f'    <file alias="{name}">png/{name}</file>')
    lines += ['  </qresource>', '</RCC>']
    (GRAPHICS_DIR / 'gle-icons.qrc').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print_path(GRAPHICS_DIR / 'gle-icons.qrc')

    print("Generating platform icons")
    if target in ("windows", "all"):
        dest = WINDOWS_DIR
        dest.mkdir(parents=True, exist_ok=True)
        for kind, basename in (
            ("icon", "qgle"),
            ("document", "gle-document")
        ):
            source = Image.open(
                PNG_DIR / f"gle-{kind}-dark-1024.png"
            )
            out_name = dest / f"{basename}.ico"
            source.save(
                out_name,
                format="ICO",
                sizes=[(s, s) for s in ICO_SIZES]
            )
            print_path(out_name)

    if target in ("macos", "all"):
        dest = MACOS_DIR
        dest.mkdir(parents=True, exist_ok=True)
        for kind, basename in (
            ("icon", "qgle"),
            ("document", "gle-document")
        ):
            out_name = dest / f"{basename}.icns"
            write_icns(
                out_name,
                PNG_DIR,
                kind
            )
            print_path(out_name)

    if target in ("linux", "all"):
        dest = LINUX_DIR
        dest.mkdir(parents=True, exist_ok=True)
        for kind, basename in (
            ("icon", "qgle"),
            ("document", "gle-document")
        ):
            out_name = dest / f"{basename}.png"
            (out_name).write_bytes(
                (PNG_DIR / f"gle-{kind}-dark-256.png").read_bytes()
            )
            print_path(out_name)

def main():
    parser = argparse.ArgumentParser(description=__doc__)

    parser.add_argument(
        '--platform',
        choices=('linux', 'macos', 'windows', 'all'),
        default='all',
        help='Platform icons to generate (default: all)'
    )

    args = parser.parse_args()

    try:
        generate(args.platform)
    except (
        ImportError,
        FileNotFoundError,
        OSError,
        subprocess.CalledProcessError,
        ValueError
    ) as exc:
        parser.exit(1, f"Icon generation failed: {exc}\n")


if __name__ == '__main__':
    main()
