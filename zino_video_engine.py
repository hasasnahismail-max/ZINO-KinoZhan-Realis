import time
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw
import imageio.v2 as imageio


class ZinoVideoEngine:
    def __init__(self, output_dir: str = "zino_outputs", width: int = 854, height: int = 480, fps: int = 24):
        self.output_dir = Path(output_dir)
        self.output_dir.mkdir(parents=True, exist_ok=True)
        self.width = width
        self.height = height
        self.fps = fps

    def render_scene(self, prompt: str, duration_sec: float = 4.0, filename: str | None = None) -> str:
        total_frames = max(1, int(self.fps * duration_sec))
        if not filename:
            timestamp = int(time.time())
            filename = f"zino_scene_{timestamp}.mp4"

        output_path = self.output_dir / filename

        with imageio.get_writer(str(output_path), fps=self.fps, codec="libx264", quality=7) as writer:
            for frame_idx in range(total_frames):
                progress = frame_idx / max(1, total_frames - 1)
                frame = self._generate_frame(prompt=prompt, progress=progress, frame_idx=frame_idx)
                writer.append_data(frame)

        return str(output_path)

    def _generate_frame(self, prompt: str, progress: float, frame_idx: int) -> np.ndarray:
        img = Image.new("RGB", (self.width, self.height), color=(14, 18, 28))
        draw = ImageDraw.Draw(img)

        bar_x = int(progress * (self.width - 140))
        draw.rectangle([40, 40, self.width - 40, self.height - 40], outline=(0, 190, 255), width=2)
        draw.ellipse([bar_x + 40, self.height // 2 - 35, bar_x + 110, self.height // 2 + 35], fill=(0, 210, 180))

        safe_prompt = (prompt or "ZINO Scene").strip()[:65]
        draw.text((60, 65), "ZINO-KinoZhan-Realis | ZTFDMVE", fill=(0, 220, 255))
        draw.text((60, 100), f"Scene: {safe_prompt}", fill=(235, 240, 245))
        draw.text((60, self.height - 75), f"Frame: {frame_idx + 1} | Progress: {int(progress * 100)}%", fill=(160, 175, 195))

        return np.array(img)


def generate_zino_video(prompt: str, duration_sec: float = 4.0, output_dir: str = "zino_outputs") -> str:
    engine = ZinoVideoEngine(output_dir=output_dir)
    return engine.render_scene(prompt=prompt, duration_sec=duration_sec)
  
