from __future__ import annotations

import random
from typing import Any, Dict, List, Tuple

import numpy as np


def parse_resolution(resolution_str: str) -> Tuple[int, int]:
    """Convert 'WIDTHxHEIGHT' into (width, height)."""
    width_str, height_str = resolution_str.lower().split("x", maxsplit=1)
    return int(width_str), int(height_str)


def generate_frames(spec: Dict[str, Any]) -> List[np.ndarray]:
    """Generate deterministic classic nocturnal highway frames (uint8 RGB)."""
    scene = spec["scene"]
    render = spec["render"]

    width, height = parse_resolution(render["resolution"])
    fps = int(render["fps"])
    duration_sec = float(render["duration_sec"])
    total_frames = max(1, int(round(fps * duration_sec)))

    seed = int(scene["seed"])
    rng = random.Random(seed)

    # Uniform (height, width) coordinate grids
    y_norm = np.linspace(0.0, 1.0, height, dtype=np.float32)[:, None]
    x_norm = np.linspace(0.0, 1.0, width, dtype=np.float32)[None, :]

    horizon_y = int(height * 0.56)
    horizon_norm = horizon_y / max(1.0, float(height))

    # Night sky gradient above horizon (deep midnight navy/indigo with subtle contrast)
    sky_t = np.clip(y_norm / max(1e-5, horizon_norm), 0.0, 1.0)
    sky_r = np.broadcast_to(8.0 + 18.0 * (1.0 - sky_t) + 6.0 * np.exp(-((x_norm - 0.5) ** 2) * 8.0), (height, width))
    sky_g = np.broadcast_to(11.0 + 22.0 * (1.0 - sky_t) + 5.0 * np.exp(-((x_norm - 0.5) ** 2) * 8.0), (height, width))
    sky_b = np.broadcast_to(24.0 + 34.0 * (1.0 - sky_t) + 10.0 * np.exp(-((x_norm - 0.5) ** 2) * 8.0), (height, width))

    # Road surface below horizon (dark asphalt with perspective depth)
    road_t = np.clip((y_norm - horizon_norm) / max(1e-5, 1.0 - horizon_norm), 0.0, 1.0)
    road_r = np.broadcast_to(16.0 + 16.0 * road_t, (height, width))
    road_g = np.broadcast_to(17.0 + 17.0 * road_t, (height, width))
    road_b = np.broadcast_to(22.0 + 20.0 * road_t, (height, width))

    is_road = (y_norm >= horizon_norm)
    base_r = np.where(is_road, road_r, sky_r).astype(np.float32)
    base_g = np.where(is_road, road_g, sky_g).astype(np.float32)
    base_b = np.where(is_road, road_b, sky_b).astype(np.float32)

    base_frame = np.stack([base_r, base_g, base_b], axis=-1)

    # Precompute deterministic lamp posts & distant headlights along the road
    num_lamps = 14
    lamp_specs = []
    for i in range(num_lamps):
        side = -1.0 if i % 2 == 0 else 1.0
        base_phase = (i / num_lamps + rng.uniform(-0.02, 0.02)) % 1.0
        is_warm = (i % 3 != 0)
        lamp_specs.append((side, base_phase, is_warm))

    frames: List[np.ndarray] = []

    for frame_idx in range(total_frames):
        progress = frame_idx / max(1, total_frames - 1)
        frame = base_frame.copy()

        # Crisp horizon glow line
        h_top = max(0, horizon_y - 1)
        h_bot = min(height, horizon_y + 2)
        frame[h_top:h_bot, :, :] = np.array([62.0, 74.0, 108.0], dtype=np.float32)

        # Perspective road edges & animated dashed center line
        y_indices = np.arange(horizon_y, height, dtype=np.float32)
        depth = (y_indices - horizon_y) / max(1.0, float(height - horizon_y - 1))  # 0 at horizon -> 1 at bottom

        center_x = width * 0.5
        half_road_width = (width * 0.045) + (width * 0.36) * (depth ** 1.15)
        left_edge = (center_x - half_road_width).astype(np.int32)
        right_edge = (center_x + half_road_width).astype(np.int32)

        for row_idx, y_val in enumerate(y_indices.astype(np.int32)):
            if 0 <= y_val < height:
                le = max(0, min(width - 1, int(left_edge[row_idx])))
                re = max(0, min(width - 1, int(right_edge[row_idx])))
                edge_color = np.array([155.0, 150.0, 130.0], dtype=np.float32)
                frame[y_val, max(0, le - 1) : min(width, le + 2), :] = edge_color
                frame[y_val, max(0, re - 1) : min(width, re + 2), :] = edge_color

        # Dashed center line scrolling forward with progress
        dash_scroll = (progress * 6.0) % 1.0
        num_dashes = 10
        for d in range(num_dashes):
            t0 = ((d + dash_scroll) / num_dashes) ** 1.45
            t1 = ((d + dash_scroll + 0.45) / num_dashes) ** 1.45
            y0 = int(horizon_y + t0 * (height - horizon_y - 1))
            y1 = int(horizon_y + t1 * (height - horizon_y - 1))
            if y1 > y0:
                for yy in range(max(horizon_y, y0), min(height, y1 + 1)):
                    d_norm = (yy - horizon_y) / max(1.0, float(height - horizon_y - 1))
                    cx = int(center_x)
                    thick = max(1, int(1 + 3.5 * d_norm))
                    x0 = max(0, cx - thick)
                    x1 = min(width, cx + thick + 1)
                    frame[yy, x0:x1, :] = np.array([215.0, 198.0, 140.0], dtype=np.float32)

        # Roadside lights & classic night contrast accents
        for side, base_phase, is_warm in lamp_specs:
            p = ((base_phase + progress * 1.2) % 1.0) ** 1.5
            ly = int(horizon_y + p * (height - horizon_y - 6))
            spread = (0.06 + 0.42 * p) * (width * 0.5)
            lx = int(center_x + side * spread)
            rad = max(2, int(2 + 6 * p))

            x0 = max(0, lx - rad)
            x1 = min(width, lx + rad + 1)
            y0 = max(0, ly - rad)
            y1 = min(height, ly + rad + 1)

            light_col = (
                np.array([235.0, 192.0, 118.0], dtype=np.float32)
                if is_warm
                else np.array([125.0, 205.0, 196.0], dtype=np.float32)
            )
            frame[y0:y1, x0:x1, :] = light_col

        frames.append(np.clip(frame, 0, 255).astype(np.uint8))

    return frames
                    
