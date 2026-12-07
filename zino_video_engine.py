import time
import urllib.request
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFont
import imageio.v2 as imageio
import arabic_reshaper
from bidi.algorithm import get_display


def shape_arabic(text: str) -> str:
    if not text:
        return ""
    reshaped = arabic_reshaper.reshape(text)
    return get_display(reshaped)


def get_arabic_font(size: int = 26) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    font_path = Path("Amiri-Regular.ttf")
    if not font_path.exists():
        try:
            url = "https://github.com/google/fonts/raw/main/ofl/amiri/Amiri-Regular.ttf"
            urllib.request.urlretrieve(url, str(font_path))
        except Exception:
            return ImageFont.load_default()
    try:
        return ImageFont.truetype(str(font_path), size=size)
    except Exception:
        return ImageFont.load_default()


class ZinoVideoEngine:
    def __init__(self, output_dir: str = "zino_outputs", width: int = 854, height: int = 480, fps: int = 24):
        self.output_dir = Path(output_dir)
        self.output_dir.mkdir(parents=True, exist_ok=True)
        self.width = width
        self.height = height
        self.fps = fps
        self.font_title = get_arabic_font(22)
        self.font_main = get_arabic_font(28)
        self.font_small = get_arabic_font(20)

    def _detect_palette(self, prompt: str) -> dict:
        p = (prompt or "").lower()
        if any(w in p for w in ["صباح", "شمس", "نهار", "morning", "day"]):
            return {
                "sky_top": (45, 115, 195),
                "sky_bot": (245, 185, 120),
                "sun": (255, 235, 160),
                "building_far": (70, 85, 115),
                "building_near": (35, 45, 65),
                "window": (255, 240, 190),
                "mood": "MORNING / 1990s CINEMA",
            }
        if any(w in p for w in ["غروب", "عصر", "sunset", "vice"]):
            return {
                "sky_top": (75, 25, 110),
                "sky_bot": (255, 105, 95),
                "sun": (255, 190, 90),
                "building_far": (55, 25, 75),
                "building_near": (25, 15, 40),
                "window": (255, 200, 110),
                "mood": "VICE SUNSET / RETRO",
            }
        return {
            "sky_top": (10, 14, 28),
            "sky_bot": (28, 45, 78),
            "sun": (210, 225, 255),
            "building_far": (22, 30, 50),
            "building_near": (12, 16, 28),
            "window": (255, 215, 110),
            "mood": "NIGHT / NEO-NOIR",
        }

    def render_scene(self, prompt: str, duration_sec: float = 5.0, filename: str | None = None) -> str:
        total_frames = max(1, int(self.fps * duration_sec))
        if not filename:
            filename = f"zino_scene_{int(time.time())}.mp4"
        output_path = self.output_dir / filename

        palette = self._detect_palette(prompt)

        with imageio.get_writer(str(output_path), fps=self.fps, codec="libx264", quality=7) as writer:
            for frame_idx in range(total_frames):
                progress = frame_idx / max(1, total_frames - 1)
                frame = self._generate_frame(prompt=prompt, progress=progress, frame_idx=frame_idx, palette=palette)
                writer.append_data(frame)

        return str(output_path)

    def _generate_frame(self, prompt: str, progress: float, frame_idx: int, palette: dict) -> np.ndarray:
        # تدرج السماء
        y_ratio = np.linspace(0, 1, self.height)[:, None, None]
        top = np.array(palette["sky_top"], dtype=np.float32)
        bot = np.array(palette["sky_bot"], dtype=np.float32)
        sky = (top * (1 - y_ratio) + bot * y_ratio).astype(np.uint8)
        arr = np.repeat(sky, self.width, axis=1)

        img = Image.fromarray(arr, mode="RGB")
        draw = ImageDraw.Draw(img)

        # الشمس أو القمر مع حركة بطيئة
        sun_x = int(self.width * 0.72 - progress * 45)
        sun_y = int(self.height * 0.28 - progress * 15)
        draw.ellipse([sun_x - 42, sun_y - 42, sun_x + 42, sun_y + 42], fill=palette["sun"])

        # طبقة مبانٍ بعيدة (Parallax بطيء)
        far_shift = int(progress * 80)
        for i in range(-1, 14):
            bx = i * 85 - far_shift
            bh = 130 + ((i * 37) % 95)
            draw.rectangle([bx, self.height - 60 - bh, bx + 78, self.height - 60], fill=palette["building_far"])

        # طبقة مبانٍ قريبة (Parallax أسرع)
        near_shift = int(progress * 180)
        for i in range(-1, 12):
            bx = i * 110 - near_shift
            bh = 160 + ((i * 53) % 130)
            by = self.height - 60 - bh
            draw.rectangle([bx, by, bx + 98, self.height - 60], fill=palette["building_near"])
            # نوافذ مضيئة
            for wy in range(by + 16, self.height - 80, 24):
                for wx in range(bx + 14, bx + 84, 22):
                    if (wx + wy + i) % 3 != 0:
                        draw.rectangle([wx, wy, wx + 8, wy + 12], fill=palette["window"])

        # أشرطة سينمائية (Letterbox) أعلى وأسفل
        draw.rectangle([0, 0, self.width, 52], fill=(8, 10, 16))
        draw.rectangle([0, self.height - 60, self.width, self.height], fill=(8, 10, 16))

        # النصوص
        draw.text((24, 14), f"ZINO-KinoZhan-Realis | {palette['mood']}", fill=(0, 220, 255), font=self.font_title)

        shaped_prompt = shape_arabic((prompt or "مشهد سينمائي").strip()[:60])
        draw.text((24, self.height - 46), shaped_prompt, fill=(245, 245, 245), font=self.font_main)
        draw.text((self.width - 135, 16), f"{int(progress * 100)}%", fill=(170, 185, 205), font=self.font_small)

        return np.array(img)


def generate_zino_video(prompt: str, duration_sec: float = 5.0, output_dir: str = "zino_outputs") -> str:
    engine = ZinoVideoEngine(output_dir=output_dir)
    return engine.render_scene(prompt=prompt, duration_sec=duration_sec)
    
