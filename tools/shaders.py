#!/usr/bin/env python3
"""Compiles the shaders in src/platform/vulkan and writes them to Shaders.h beside them. Only needed after changing one of them. Wants glslangValidator
and spirv-val (the packages glslang and spirv-tools). CMake checks by the sum in Shaders.h whether it belongs to the shaders."""
import array, hashlib, os, subprocess, sys, tempfile

folder = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "src", "platform", "vulkan")
SOURCES = ["draw.frag", "draw.vert", "state.glsl"]
SHADERS = [("vertexShader", "draw.vert"), ("pixelShader", "draw.frag")]

text = "".join(open(os.path.join(folder, name), encoding="ascii").read() for name in SOURCES)
lines = ["// Made by tools/shaders.py from draw.vert, draw.frag and state.glsl.", "// sum: " + hashlib.sha256(text.encode("ascii")).hexdigest()]
with tempfile.TemporaryDirectory() as temporary:
    out = os.path.join(temporary, "shader.spv")
    for name, source in SHADERS:
        subprocess.run(["glslangValidator", "--target-env", "vulkan1.1", "-g0", "-o", out, os.path.join(folder, source)], check=True, stdout=sys.stderr)
        subprocess.run(["spirv-val", "--target-env", "vulkan1.1", out], check=True)
        words = array.array("I", open(out, "rb").read())
        if sys.byteorder == "big":
            words.byteswap()
        lines += ["", f"static const unsigned int {name}[] = {{"]
        lines += ["\t" + ", ".join(f"0x{word:08x}" for word in words[i:i + 12]) + "," for i in range(0, len(words), 12)]
        lines += ["};"]
with open(os.path.join(folder, "Shaders.h"), "w", encoding="ascii", newline="\n") as file:
    file.write("\n".join(lines) + "\n")
