"""Read the starting sound of each device in one collection."""

import json
import math
import re


def unique_keys(entries):
    result = {}
    for key, value in entries:
        if key in result:
            raise ValueError(f"Duplicate key {key!r} in module defaults")
        result[key] = value
    return result


def read_defaults(folder, modules):
    path = folder / "defaults.json"
    settings = json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique_keys)
    if not isinstance(settings, dict) or set(settings) != {module["slug"] for module in modules}:
        raise ValueError(f"{path} must have one setup per device in index.json")
    for slug, setup in settings.items():
        if not isinstance(setup, dict) or set(setup) != {"choices", "controls"}:
            raise ValueError(f"{path} needs choices and controls for {slug}")
        choices, controls = setup["choices"], setup["controls"]
        if not isinstance(choices, dict) or not isinstance(controls, dict) or not (choices or controls):
            raise ValueError(f"Invalid or empty setup for {slug} in {path}")
        if choices.keys() & controls.keys():
            raise ValueError(f"Duplicate parameter in {slug} in {path}")
        for key in (*choices, *controls):
            if not re.fullmatch(r"[a-zA-Z0-9_.-]{1,128}", key):
                raise ValueError(f"Invalid parameter {slug}/{key} in {path}")
        for key, value in choices.items():
            if type(value) is not int or not 0 <= value <= 0xffffffff:
                raise ValueError(f"Invalid choice {slug}/{key} in {path}")
        for key, value in controls.items():
            if type(value) not in (int, float) or not math.isfinite(value):
                raise ValueError(f"Invalid control {slug}/{key} in {path}")
    return settings
