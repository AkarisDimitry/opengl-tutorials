"""Capture and annotate actual frames from the OpenGL instancing example."""

import argparse
import os
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageDraw, ImageFont


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--executable", type=Path, default=Path("build/bin/pastel_showcase")
    )
    parser.add_argument("--output", type=Path, default=Path("examples/results"))
    parser.add_argument("--frames", type=int, default=72)
    args = parser.parse_args()
    if args.frames < 2:
        parser.error("--frames must be at least two")
    args.output.mkdir(parents=True, exist_ok=True)
    env = dict(
        os.environ,
        OPENGL_TUTORIAL_HEADLESS="1",
        OPENGL_TUTORIAL_FRAMES=str(args.frames),
    )

    def font(name, size):
        try:
            return ImageFont.truetype(name, size)
        except OSError:
            return ImageFont.load_default(size=size)

    regular = font("DejaVuSans.ttf", 16)
    bold = font("DejaVuSans-Bold.ttf", 26)
    small = font("DejaVuSans.ttf", 13)
    frames = []
    with tempfile.TemporaryDirectory() as directory:
        subprocess.run(
            [str(args.executable.resolve()), "--capture-dir", directory],
            env=env,
            check=True,
        )
        for i, path in enumerate(sorted(Path(directory).glob("*.ppm"))):
            with Image.open(path) as source:
                rendered = source.convert("RGB").resize(
                    (840, 472), Image.Resampling.LANCZOS
                )
            frame = Image.new("RGB", (900, 620), "#202b3e")
            draw = ImageDraw.Draw(frame)
            draw.text(
                (30, 18), "GPU instancing | procedural torus", font=bold, fill="#edf1ff"
            )
            draw.text(
                (30, 54),
                "OpenGL 3.3  /  vertex shader animation  /  depth-tested geometry",
                font=regular,
                fill="#a9d6f5",
            )
            frame.paste(rendered, (30, 82))
            for j, (label, color) in enumerate(
                [
                    ("1,800 instances", "#a8e7d1"),
                    ("1 draw call", "#c7b9f3"),
                    ("24 vertices per mesh", "#f8b3d1"),
                    ("4x MSAA requested", "#ffc7ad"),
                ]
            ):
                x = 30 + j * 214
                draw.rounded_rectangle((x, 566, x + 198, 603), radius=8, fill="#29384f")
                draw.text((x + 13, 577), label, font=small, fill=color)
            draw.rectangle(
                (30, 557, 30 + int(840 * (i + 1) / args.frames), 560), fill="#a8e7d1"
            )
            frames.append(frame)
    if len(frames) != args.frames:
        raise RuntimeError("The renderer did not return the requested number of frames")
    frames[12 % len(frames)].save(args.output / "instancing.png", optimize=True)
    frames[0].save(
        args.output / "instancing.gif",
        save_all=True,
        append_images=frames[1:],
        duration=55,
        loop=0,
        optimize=True,
    )


if __name__ == "__main__":
    main()
