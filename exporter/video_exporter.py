from __future__ import annotations

import json
import time
from pathlib import Path
from typing import Any, Dict, List

import imageio.v2 as imageio
import numpy as np
from PIL import Image


def export_run_artifacts(
    spec: Dict[str, Any],
    frames: List[np.ndarray],
    output_root: Path = Path("outputs"),
) -> Path:
    """Export render_720p.mp4, preview_frame.png, and run_manifest.json."""
    start_time = time.perf_counter()

    job_id = str(spec["job_id"])
    fps = int(spec["render"]["fps"])
    job_dir = output_root / job_id
    job_dir.mkdir(parents=True, exist_ok=True)

    video_path = job_dir / "render_720p.mp4"
    preview_path = job_dir / "preview_frame.png"
    manifest_path = job_dir / "run_manifest.json"

    # Write MP4 video
    with imageio.get_writer(str(video_path), fps=fps, codec="libx264") as writer:
        for frame in frames:
            writer.append_data(frame)

    # Save middle frame as PNG preview
    mid_idx = len(frames) // 2
    preview_img = Image.fromarray(frames[mid_idx])
    preview_img.save(preview_path)

    elapsed_sec = round(time.perf_counter() - start_time, 3)

    manifest: Dict[str, Any] = {
        "status": "success",
        "job_id": job_id,
        "project": spec["project"],
        "frame_count": len(frames),
        "fps": fps,
        "resolution": spec["render"]["resolution"],
        "tier": spec["render"]["tier"],
        "elapsed_sec": elapsed_sec,
        "artifacts": {
            "video": str(video_path),
            "preview": str(preview_path),
            "manifest": str(manifest_path),
        },
    }

    manifest_path.write_text(json.dumps(manifest, indent=2, ensure_ascii=False), encoding="utf-8")
    return job_dir
  
