from __future__ import annotations

import random
from typing import Any, Dict, List, Tuple

import numpy as np


def parse_resolution(resolution_str: str) -> Tuple[int, int]:
    """Convert 'WIDTHxHEIGHT' into (width, height)."""
    width_str, height_str = resolution_str.lower().split("x", maxsplit=1)
    return int(width_str), int(height_str)


def generate_frames(spec: Dict[str, Any]) -> List[np.ndarray]:
    """Generate deterministic RGB frames (uint8) from a validated job spec."""
    scene = spec["scene"]
    render = spec["render"]

    width, height = parse_resolution(render["resolution"])
    fps = int(render["fps"])
    duration_sec = float(render["duration_sec"])
    total_frames = max(1, int(round(fps * duration_sec)))

    seed = int(scene["seed"])
    rng = random.Random(seed)

    # Matte olive-beige & night tones base gradient with uniform (height, width) shape
    y_coords = np.linspace(0.0, 1.0, height, dtype=np.float32)[:, None]
    x_coords = np.linspace(0.0, 1.0, width, dtype=np.float32)[None, :]

    base_r = np.broadcast_to(
        28.0 + 38.0 * y_coords + 12.0 * np.sin(x_coords * np.pi),
        (height, width),
    ).copy()
    base_g = np.broadcast_to(
        32.0 + 36.0 * y_coords + 10.0 * np.cos(y_coords * np.pi),
        (height, width),
    ).copy()
    base_b = np.broadcast_to(
        26.0 + 22.0 * y_coords + 6.0 * np.cos(x_coords * np.pi),
        (height, width),
    ).copy()

    base_frame = np.stack([base_r, base_g, base_b], axis=-1)

    frames: List[np.ndarray] = []
    horizon_y = int(height * 0.62)

    for frame_idx in range(total_frames):
        progress = frame_idx / max(1, total_frames - 1)
        frame = base_frame.copy()

        # Horizon line
        line_thickness = 2
        y_start = max(0, horizon_y - line_thickness)
        y_end = min(height, horizon_y + line_thickness)
        frame[y_start:y_end, :, :] = np.array([178.0, 166.0, 128.0], dtype=np.float32)

        # Moving light points along the horizon using deterministic seed
        num_lights = 18
        for i in range(num_lights):
            lane_offset = rng.uniform(0.0, 1.0)
            pos_x = int(((lane_offset + progress * (0.35 + 0.15 * (i % 4))) % 1.0) * width)
            pos_y = int(horizon_y + ((i % 7) - 3) * 4)
            radius = 2 + (i % 3)

            x0 = max(0, pos_x - radius)
            x1 = min(width, pos_x + radius + 1)
            y0 = max(0, pos_y - radius)
            y1 = min(height, pos_y + radius + 1)

            color = (
                np.array([215.0, 198.0, 145.0], dtype=np.float32)
                if i % 2 == 0
                else np.array([120.0, 175.0, 168.0], dtype=np.float32)
            )
            frame[y0:y1, x0:x1, :] = color

        frames.append(np.clip(frame, 0, 255).astype(np.uint8))

    return frames
    
