from __future__ import annotations

import random
from typing import Any, Dict, List, Tuple

import numpy as np


def parse_resolution(resolution_str: str) -> Tuple[int, int]:
    """Convert 'WIDTHxHEIGHT' into (width, height)."""
    width_str, height_str = resolution_str.lower().split("x", maxsplit=1)
    return int(width_str), int(height_str)


def _draw_soft_glow(
    frame: np.ndarray,
    cx: float,
    cy: float,
    radius: float,
    color: np.ndarray,
    intensity: float = 1.0,
) -> None:
    """Blend a radial light glow onto frame without hard square edges."""
    h, w, _ = frame.shape
    if radius <= 0.5 or intensity <= 0.0:
        return

    x0 = max(0, int(cx - radius * 2.0))
    x1 = min(w, int(cx + radius * 2.0) + 1)
    y0 = max(0, int(cy - radius * 2.0))
    y1 = min(h, int(cy + radius * 2.0) + 1)

    if x1 <= x0 or y1 <= y0:
        return

    yy, xx = np.mgrid[y0:y1, x0:x1].astype(np.float32)
    dist_sq = (xx - cx) ** 2 + (yy - cy) ** 2
    sigma_sq = max(0.5, (radius * 0.65) ** 2)

    # Core + soft halo falloff
    falloff = np.exp(-dist_sq / sigma_sq) * intensity
    falloff = np.clip(falloff, 0.0, 1.0)[..., None]

    frame[y0:y1, x0:x1, :] = frame[y0:y1, x0:x1, :] * (1.0 - falloff) + color * falloff


def _draw_thick_line(
    frame: np.ndarray,
    x0: float,
    y0: float,
    x1: float,
    y1: float,
    color: np.ndarray,
    thickness: float = 1.5,
    alpha: float = 0.85,
) -> None:
    """Draw a smooth anti-aliased-like line segment between two points."""
    h, w, _ = frame.shape
    dx = x1 - x0
    dy = y1 - y0
    length = float(np.hypot(dx, dy))
    steps = max(2, int(length * 1.5) + 1)

    xs = np.linspace(x0, x1, steps)
    ys = np.linspace(y0, y1, steps)

    for px, py in zip(xs, ys):
        _draw_soft_glow(frame, float(px), float(py), thickness, color, intensity=alpha)


def generate_frames(spec: Dict[str, Any]) -> List[np.ndarray]:
    """Generate detailed, deterministic nocturnal highway frames (uint8 RGB)."""
    scene = spec["scene"]
    render = spec["render"]

    width, height = parse_resolution(render["resolution"])
    fps = int(render["fps"])
    duration_sec = float(render["duration_sec"])
    total_frames = max(1, int(round(fps * duration_sec)))

    seed = int(scene["seed"])
    rng = random.Random(seed)
    np_rng = np.random.default_rng(seed)

    y_norm = np.linspace(0.0, 1.0, height, dtype=np.float32)[:, None]
    x_norm = np.linspace(0.0, 1.0, width, dtype=np.float32)[None, :]

    horizon_y = int(height * 0.55)
    horizon_norm = horizon_y / max(1.0, float(height))

    # 1. Night sky with subtle center horizon luminescence
    sky_t = np.clip(y_norm / max(1e-5, horizon_norm), 0.0, 1.0)
    center_beam = np.exp(-((x_norm - 0.5) ** 2) * 7.5) * ((1.0 - sky_t) ** 1.4)

    sky_r = 7.0 + 16.0 * (1.0 - sky_t) + 14.0 * center_beam
    sky_g = 10.0 + 20.0 * (1.0 - sky_t) + 16.0 * center_beam
    sky_b = 22.0 + 32.0 * (1.0 - sky_t) + 24.0 * center_beam

    # 2. Asphalt road surface with perspective shading & subtle micro-grain
    road_t = np.clip((y_norm - horizon_norm) / max(1e-5, 1.0 - horizon_norm), 0.0, 1.0)
    grain = np_rng.normal(0.0, 2.2, size=(height, width)).astype(np.float32)

    road_r = 15.0 + 18.0 * (road_t ** 1.2) + grain
    road_g = 16.0 + 19.0 * (road_t ** 1.2) + grain
    road_b = 21.0 + 22.0 * (road_t ** 1.2) + grain

    is_road = y_norm >= horizon_norm
    base_r = np.broadcast_to(np.where(is_road, road_r, sky_r), (height, width)).astype(np.float32)
    base_g = np.broadcast_to(np.where(is_road, road_g, sky_g), (height, width)).astype(np.float32)
    base_b = np.broadcast_to(np.where(is_road, road_b, sky_b), (height, width)).astype(np.float32)

    base_frame = np.stack([base_r, base_g, base_b], axis=-1)

    # 3. Deterministic roadside lamps & traffic lights
    num_lights = 16
    light_items = []
    for i in range(num_lights):
        side = -1.0 if i % 2 == 0 else 1.0
        phase = (i / num_lights + rng.uniform(-0.025, 0.025)) % 1.0
        speed_mult = 0.9 + 0.25 * (i % 3)
        kind = "warm_lamp" if i % 3 != 0 else ("cool_accent" if i % 2 == 0 else "tail_glow")
        light_items.append((side, phase, speed_mult, kind))

    # Subtle distant stars in upper sky
    num_stars = 35
    stars = [
        (
            rng.uniform(0.03, 0.97) * width,
            rng.uniform(0.03, max(0.06, horizon_norm * 0.72)) * height,
            rng.uniform(0.25, 0.65),
        )
        for _ in range(num_stars)
    ]

    frames: List[np.ndarray] = []
    road_span = max(1.0, float(height - horizon_y - 1))
    center_x = width * 0.5

    for frame_idx in range(total_frames):
        progress = frame_idx / max(1, total_frames - 1)
        frame = base_frame.copy()

        # Stars
        for sx, sy, s_bright in stars:
            _draw_soft_glow(
                frame,
                sx,
                sy,
                radius=1.1,
                color=np.array([210.0, 220.0, 240.0], dtype=np.float32),
                intensity=s_bright,
            )

        # Soft horizon line
        _draw_thick_line(
            frame,
            0.0,
            float(horizon_y),
            float(width - 1),
            float(horizon_y),
            color=np.array([68.0, 82.0, 118.0], dtype=np.float32),
            thickness=1.2,
            alpha=0.55,
        )

        # Road boundary lines (left & right shoulders)
        top_half_w = width * 0.038
        bot_half_w = width * 0.38

        _draw_thick_line(
            frame,
            center_x - top_half_w,
            float(horizon_y),
            center_x - bot_half_w,
            float(height - 1),
            color=np.array([150.0, 146.0, 132.0], dtype=np.float32),
            thickness=1.6,
            alpha=0.65,
        )
        _draw_thick_line(
            frame,
            center_x + top_half_w,
            float(horizon_y),
            center_x + bot_half_w,
            float(height - 1),
            color=np.array([150.0, 146.0, 132.0], dtype=np.float32),
            thickness=1.6,
            alpha=0.65,
        )

        # Animated dashed center lane markings
        scroll = (progress * 5.0) % 1.0
        num_dashes = 9
        for d in range(num_dashes):
            p_start = ((d + scroll) / num_dashes) ** 1.55
            p_end = ((d + scroll + 0.42) / num_dashes) ** 1.55
            if p_end <= p_start:
                continue

            y_a = horizon_y + p_start * road_span
            y_b = horizon_y + p_end * road_span
            thickness = 1.0 + 3.2 * ((p_start + p_end) * 0.5)

            _draw_thick_line(
                frame,
                center_x,
                float(y_a),
                center_x,
                float(y_b),
                color=np.array([220.0, 202.0, 145.0], dtype=np.float32),
                thickness=thickness,
                alpha=0.82,
            )

        # Roadside lights with radial glow
        for side, base_phase, speed_mult, kind in light_items:
            p = ((base_phase + progress * speed_mult) % 1.0) ** 1.55
            ly = horizon_y + p * (height - horizon_y - 4)
            spread = (0.052 + 0.43 * p) * (width * 0.5)
            lx = center_x + side * spread

            radius = 2.0 + 7.5 * p
            intensity = 0.35 + 0.65 * p

            if kind == "warm_lamp":
                color = np.array([240.0, 194.0, 118.0], dtype=np.float32)
            elif kind == "cool_accent":
                color = np.array([115.0, 205.0, 198.0], dtype=np.float32)
            else:
                color = np.array([225.0, 82.0, 78.0], dtype=np.float32)

            _draw_soft_glow(frame, float(lx), float(ly), radius=radius, color=color, intensity=intensity)

        frames.append(np.clip(frame, 0, 255).astype(np.uint8))

    return frames
                                  
