from __future__ import annotations

import json
from pathlib import Path
from typing import Any, Dict, Tuple


ALLOWED_RESOLUTIONS = {"1280x720"}
ALLOWED_TIERS = {"mvp_cpu"}


def validate_job_spec(spec_path: Path) -> Tuple[bool, Dict[str, Any], str]:
    """Validate job_spec.json against the MVP contract."""
    if not spec_path.exists():
        return False, {}, f"Spec file not found: {spec_path}"

    try:
        data = json.loads(spec_path.read_text(encoding="utf-8"))
    except json.JSONDecodeError as exc:
        return False, {}, f"Invalid JSON in spec file: {exc}"

    if not isinstance(data, dict):
        return False, {}, "Top-level JSON must be an object."

    for key in ("job_id", "project", "scene", "render"):
        if key not in data:
            return False, {}, f"Missing required top-level key: '{key}'"

    if not isinstance(data["job_id"], str) or not data["job_id"].strip():
        return False, {}, "'job_id' must be a non-empty string."

    if not isinstance(data["project"], str) or not data["project"].strip():
        return False, {}, "'project' must be a non-empty string."

    scene = data["scene"]
    if not isinstance(scene, dict):
        return False, {}, "'scene' must be an object."

    if not isinstance(scene.get("preset"), str) or not scene["preset"].strip():
        return False, {}, "'scene.preset' must be a non-empty string."

    if not isinstance(scene.get("seed"), int):
        return False, {}, "'scene.seed' must be an integer."

    render = data["render"]
    if not isinstance(render, dict):
        return False, {}, "'render' must be an object."

    resolution = render.get("resolution")
    if resolution not in ALLOWED_RESOLUTIONS:
        return False, {}, f"'render.resolution' must be one of {sorted(ALLOWED_RESOLUTIONS)}."

    fps = render.get("fps")
    if not isinstance(fps, int) or fps < 12 or fps > 60:
        return False, {}, "'render.fps' must be an integer between 12 and 60."

    duration = render.get("duration_sec")
    if not isinstance(duration, (int, float)) or duration <= 0 or duration > 30:
        return False, {}, "'render.duration_sec' must be a positive number up to 30."

    tier = render.get("tier")
    if tier not in ALLOWED_TIERS:
        return False, {}, f"'render.tier' must be one of {sorted(ALLOWED_TIERS)}."

    return True, data, "OK"
