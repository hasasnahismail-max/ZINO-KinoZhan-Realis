from __future__ import annotations

import argparse
import sys
from pathlib import Path

from contracts.validator import validate_job_spec
from engine.core import generate_frames
from exporter.video_exporter import export_run_artifacts


def main() -> int:
    parser = argparse.ArgumentParser(description="ZINO-KinoZhan-Realis MVP CLI")
    parser.add_argument(
        "--spec",
        type=Path,
        default=Path("job_spec.json"),
        help="Path to job_spec.json",
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path("outputs"),
        help="Root directory for output artifacts",
    )
    args = parser.parse_args()

    is_valid, spec, message = validate_job_spec(args.spec)
    if not is_valid:
        print(f"[ERROR] Contract validation failed: {message}", file=sys.stderr)
        return 1

    frames = generate_frames(spec)
    job_dir = export_run_artifacts(spec, frames, output_root=args.output_dir)
    print(f"[OK] Job completed. Artifacts saved in: {job_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
  
