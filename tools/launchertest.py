#!/usr/bin/env python3
"""tools/launchertest.py SCHEMA RECOMP-SCHEMA -- checks recomplauncher.json and .recomp.json: against their schemas, and against the options the game knows.

The schemas are at https://recomplauncher.com/schema/recomplauncher.json and https://recomp.fyi/schema/v1.json. Needs jsonschema.
"""
import json
import pathlib
import re
import sys

import jsonschema

top = pathlib.Path(__file__).resolve().parent.parent
errors = []


def check(name, schema_path):
    content = json.loads((top / name).read_text(encoding="utf-8"))
    schema = json.loads(pathlib.Path(schema_path).read_text(encoding="utf-8"))
    validator = jsonschema.validators.validator_for(schema)
    validator.check_schema(schema)
    errors.extend(f"{name}: {'/'.join(map(str, e.absolute_path))}: {e.message}" for e in validator(schema).iter_errors(content))
    return content


profile = check("recomplauncher.json", sys.argv[1])
for launcher in check(".recomp.json", sys.argv[2])["launchers"]:
    if not (top / launcher["path"]).exists():
        errors.append(f"There is no {launcher['path']}")

source = "\n".join(p.read_text(encoding="latin-1") for d in ("src/platform", "src/ms/Main") for p in (top / d).rglob("*.c*"))
for args in [profile["start"]["args"]] + [c.get("args", []) for s in profile["settings"] for c in s["choices"]]:
    # "/renderer vulkan" is one option, "/game:" and the folder another.
    for option in [a.split("{")[0] for a in args] if any("{" in a for a in args) else [" ".join(args)]:
        # What follows a colon is a value.
        option = re.sub(":.*", ":", option)
        if option and f'"{option}"' not in source and f'"{option[1:]}"' not in source:
            errors.append(f"the game does not know the option {option}")
header = (top / "include/Platform.h").read_text(encoding="latin-1")
if re.search(r"#define PLATFORM_NO_GAME (\d+)", header)[1] not in profile["exit_codes"]:
    errors.append("exit_codes has no message for a missing game")
if profile["start"]["program"][0] != "island2.exe":
    errors.append("the zip has island2.exe")

print("\n".join(errors) or "recomplauncher.json and .recomp.json: ok")
sys.exit(bool(errors))
