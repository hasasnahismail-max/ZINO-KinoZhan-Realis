import math
from pathlib import Path
import subprocess
import tempfile
from typing import List, Optional

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from zino_video_engine import SequenceAssembler, SequenceClip


def resolve_logo_path(explicit_path: Optional[str] = None) -> str:
    if explicit_path:
        p = Path(explicit_path)
        if p.exists() and p.stat().st_size > 0:
            return str(p)

    here = Path(__file__).resolve().parent
    candidates = [
        here / "1796747864043.jpg",
        Path("ZINO-KinoZhan-Realis/1796747864043.jpg"),
        Path("1796747864043.jpg"),
        here / "zino_logo.png.pdf",
        Path("ZINO-KinoZhan-Realis/zino_logo.png.pdf"),
        Path("zino_logo.png.pdf"),
    ]
    for candidate in candidates:
        if candidate.exists() and candidate.stat().st_size > 0:
            return str(candidate)

    return str(here / "1796747864043.jpg")


def _load_clean_font(size: int) -> ImageFont.ImageFont:
    font_candidates = [
        "/system/fonts/Roboto-Bold.ttf",
        "/system/fonts/DroidSans-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
    ]
    for path in font_candidates:
        if Path(path).exists():
            try:
                return ImageFont.truetype(path, size=size)
            except Exception:
                pass
    return ImageFont.load_default()


def _crop_logo_center_clean(img: Image.Image) -> Image.Image:
    rgb = img.convert("RGB")
    w, h = rgb.size
    top = int(h * 0.04)
    bottom = int(h * 0.96)
    left = int(w * 0.04)
    right = int(w * 0.96)
    return rgb.crop((left, top, right, bottom))


def _load_logo_image(logo_path: str) -> Optional[Image.Image]:
    path_obj = Path(logo_path)
    if not path_obj.exists() or path_obj.stat().st_size == 0:
        return None

    if path_obj.suffix.lower() == ".pdf":
        try:
            import pypdfium2 as pdfium  # type: ignore

            doc = pdfium.PdfDocument(str(path_obj))
            if len(doc) > 0:
                page = doc[0]
                bitmap = page.render(scale=2.0)
                pil_img = bitmap.to_pil()
                doc.close()
                return pil_img
        except Exception:
            pass

        try:
            with tempfile.TemporaryDirectory() as tmp_dir:
                prefix = str(Path(tmp_dir) / "logo_page")
                subprocess.run(
                    ["pdftoppm", "-png", "-r", "200", "-f", "1", "-l", "1", str(path_obj), prefix],
                    check=True,
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                )
                rendered = sorted(Path(tmp_dir).glob("logo_page*.png"))
                if rendered:
                    return Image.open(rendered[0]).copy()
        except Exception:
            pass

        return None

    try:
        return Image.open(str(path_obj))
    except Exception:
        return None


def _render_title_card_frame(
    width: int,
    height: int,
    main_text: str,
    sub_text: str,
    accent_color=(24, 155, 165),
    gold_color=(196, 158, 76),
) -> np.ndarray:
    canvas = Image.new("RGB", (width, height), (14, 17, 22))
    draw = ImageDraw.Draw(canvas)

    line_w = int(width * 0.28)
    cx = width // 2
    cy = height // 2
    draw.rectangle([cx - line_w // 2, cy - 110, cx + line_w // 2, cy - 106], fill=accent_color)
    draw.rectangle([cx - line_w // 4, cy + 105, cx + line_w // 4, cy + 109], fill=gold_color)

    title_font = _load_clean_font(74)
    sub_font = _load_clean_font(34)

    title_bbox = draw.textbbox((0, 0), main_text, font=title_font)
    tw = title_bbox[2] - title_bbox[0]
    th = title_bbox[3] - title_bbox[1]
    draw.text((cx - tw // 2, cy - th // 2 - 22), main_text, fill=(238, 242, 246), font=title_font)

    sub_bbox = draw.textbbox((0, 0), sub_text, font=sub_font)
    sw = sub_bbox[2] - sub_bbox[0]
    draw.text((cx - sw // 2, cy + 42), sub_text, fill=(175, 185, 195), font=sub_font)

    return np.array(canvas)


def _render_hybrid_hero_frame(width: int, height: int, t_norm: float) -> np.ndarray:
    """
    مشهد هجين متحرك يجمع بين:
    1) طريق ليلي كلاسيكي بأجواء التسعينات وأضواء دافئة وانعكاسات على الأسفلت.
    2) شبكة منظور وتقنية سينمائية عصرية تتحرك مع الزمن (t_norm).
    """
    t = max(0.0, min(1.0, t_norm))
    horizon_y = int(height * 0.46)

    # تدرج سماء ليلية دافئة-باردة
    y_grid = np.linspace(0.0, 1.0, height, dtype=np.float32)[:, None]
    x_grid = np.linspace(-1.0, 1.0, width, dtype=np.float32)[None, :]

    sky_r = 10.0 + 26.0 * np.exp(-((y_grid - (horizon_y / height)) ** 2) / 0.04)
    sky_g = 13.0 + 18.0 * np.exp(-((y_grid - (horizon_y / height)) ** 2) / 0.04)
    sky_b = 22.0 + 24.0 * (1.0 - y_grid)

    # سطح الطريق والأسفلت مع انعكاس أضواء الطريق
    road_mask = (np.arange(height, dtype=np.float32)[:, None] >= horizon_y).astype(np.float32)
    persp_y = np.clip((np.arange(height, dtype=np.float32)[:, None] - horizon_y) / max(1.0, height - horizon_y), 0.0, 1.0)
    road_half_w = 0.09 + 0.78 * (persp_y ** 1.15)
    sway = 0.06 * math.sin(t * math.pi * 2.0) * (1.0 - persp_y * 0.5)
    in_road = (np.abs(x_grid - sway) <= road_half_w).astype(np.float32) * road_mask

    asphalt_base = 16.0 + 14.0 * persp_y
    wave_ref = 0.5 + 0.5 * np.sin(persp_y * 28.0 - t * 18.0)
    amber_glow = np.exp(-((np.abs(x_grid - sway) - road_half_w * 0.88) ** 2) / 0.012) * wave_ref * in_road
    teal_track = np.exp(-((x_grid - sway) ** 2) / 0.004) * (0.4 + 0.6 * wave_ref) * in_road

    r = np.where(in_road > 0.5, asphalt_base + amber_glow * 145.0 + teal_track * 20.0, sky_r)
    g = np.where(in_road > 0.5, asphalt_base + amber_glow * 95.0 + teal_track * 125.0, sky_g)
    b = np.where(in_road > 0.5, asphalt_base + 8.0 + amber_glow * 25.0 + teal_track * 140.0, sky_b)

    rgb = np.stack([r, g, b], axis=-1)
    rgb = np.clip(rgb, 0, 255).astype(np.uint8)
    canvas = Image.fromarray(rgb, mode="RGB")
    draw = ImageDraw.Draw(canvas)

    # أفق المدينة وأعمدة إضاءة كلاسيكية على جانبي الطريق
    cx = width // 2 + int(sway * width * 0.25)
    for idx in range(-6, 7):
        bx = cx + idx * 95
        bh = 22 + ((abs(idx * 37) + int(t * 20)) % 46)
        draw.rectangle([bx - 22, horizon_y - bh, bx + 22, horizon_y], fill=(22, 26, 36))
        # نوافذ مضيئة خفيفة بطابع التسعينات
        if (idx + int(t * 6)) % 2 == 0:
            draw.rectangle([bx - 8, horizon_y - bh + 8, bx - 2, horizon_y - bh + 14], fill=(215, 165, 78))

    # شبكة منظور تقنية تتحرك للأمام مع t
    scroll = (t * 4.0) % 1.0
    for i in range(1, 11):
        frac = ((i + scroll) / 11.0) ** 1.6
        y_line = int(horizon_y + frac * (height - horizon_y))
        if y_line < height:
            alpha_line = int(45 + 95 * frac)
            draw.line([(0, y_line), (width, y_line)], fill=(28, alpha_line, min(255, alpha_line + 35)), width=1)

    for ray in range(-5, 6):
        top_x = cx + ray * 26
        bot_x = cx + ray * 165 + int(math.sin(t * math.pi * 2.0) * 45)
        draw.line([(top_x, horizon_y), (bot_x, height)], fill=(24, 120, 135), width=1)

    # خط فاصل الطريق المتحرك في المنتصف
    for dash in range(7):
        d_prog = ((dash / 7.0) + t * 1.4) % 1.0
        y0 = int(horizon_y + (d_prog ** 1.4) * (height - horizon_y) * 0.92)
        y1 = int(horizon_y + (min(1.0, d_prog + 0.06) ** 1.4) * (height - horizon_y) * 0.92)
        x_d = int(cx + sway * width * 0.35 * (d_prog ** 1.2))
        w_d = max(2, int(2 + 8 * d_prog))
        draw.line([(x_d, y0), (x_d, max(y0 + 2, y1))], fill=(235, 185, 85), width=w_d)

    # شريط تتبع بصري علوي وسفلي نظيف يعكس محرك ZINO-KinoZhan-Realis
    hud_font = _load_clean_font(22)
    pulse_x = int(80 + (width - 160) * t)
    draw.rectangle([80, 36, width - 80, 40], fill=(38, 48, 62))
    draw.rectangle([80, 36, pulse_x, 40], fill=(32, 195, 205))
    draw.text((80, 50), "ZINO-KINOZHAN-REALIS // NOCTURNAL ENGINE", fill=(210, 222, 232), font=hud_font)

    frame_num = int(t * 100)
    draw.text((width - 250, 50), f"FRAME SEQ {frame_num:03d}", fill=(205, 165, 82), font=hud_font)

    return np.array(canvas)


def _render_logo_outro_frame(
    width: int,
    height: int,
    logo_path: Optional[str],
) -> np.ndarray:
    canvas = Image.new("RGB", (width, height), (14, 17, 22))
    resolved = resolve_logo_path(logo_path)
    raw_logo = _load_logo_image(resolved)
    if raw_logo is not None:
        logo_img = _crop_logo_center_clean(raw_logo)
        max_w = int(width * 0.50)
        max_h = int(height * 0.78)
        logo_img.thumbnail((max_w, max_h), Image.Resampling.LANCZOS)
        x = (width - logo_img.width) // 2
        y = (height - logo_img.height) // 2
        canvas.paste(logo_img, (x, y))
        return np.array(canvas)

    return _render_title_card_frame(
        width=width,
        height=height,
        main_text="ZINO",
        sub_text="ZENITH OF INTELLIGENT NETWORK OPERATIONS",
    )


class ZinoPromoAssembler(SequenceAssembler):
    def __init__(self, width: int = 1280, height: int = 720, fps: int = 15):
        super().__init__(width=width, height=height, fps=fps)
        self._custom_frame_blocks: List[List[np.ndarray]] = []

    def add_custom_frames(self, frames: List[np.ndarray]) -> None:
        fitted = [self._fit_frame_to_canvas(f) for f in frames]
        self._custom_frame_blocks.append(fitted)

    def build_all_frames(self) -> List[np.ndarray]:
        if self._custom_frame_blocks:
            merged: List[np.ndarray] = []
            for block in self._custom_frame_blocks:
                merged.extend(block)
            return merged
        return super().build_all_frames()


def generate_zino_promo_demo(
    output_mp4: str = "zino_kinozhan_realis_promo_720p.mp4",
    logo_image_path: Optional[str] = None,
    night_scene_1_path: Optional[str] = "night_1.jpg",
    night_scene_2_path: Optional[str] = "night_2.jpg",
    shot_duration_sec: float = 3.0,
    fps: int = 15,
) -> str:
    width, height = 1280, 720
    total_shot_frames = max(1, int(round(shot_duration_sec * fps)))
    assembler = ZinoPromoAssembler(width=width, height=height, fps=fps)

    # 1) بطاقة الافتتاح
    intro_frame = _render_title_card_frame(
        width=width,
        height=height,
        main_text="ZINO-KinoZhan-Realis",
        sub_text="AUTONOMOUS CINEMATIC PIPELINE",
    )
    assembler.add_custom_frames([intro_frame.copy() for _ in range(total_shot_frames)])

    # 2) اللقطة الهجينة المتحركة (طريق ليلي كلاسيكي + شبكة منظور تقنية عصرية)
    hero_frames: List[np.ndarray] = []
    hero_total = total_shot_frames * 2
    for idx in range(hero_total):
        t_norm = idx / max(1, hero_total - 1)
        hero_frames.append(_render_hybrid_hero_frame(width=width, height=height, t_norm=t_norm))
    assembler.add_custom_frames(hero_frames)

    # 3) لقطة الختام بشعار ZINO
    resolved_logo = resolve_logo_path(logo_image_path)
    outro_frame = _render_logo_outro_frame(width=width, height=height, logo_path=resolved_logo)
    assembler.add_custom_frames([outro_frame.copy() for _ in range(total_shot_frames)])

    assembler.clips.append(SequenceClip(title="ZINO-KinoZhan-Realis Promo"))
    return assembler.render_to_mp4(output_mp4)


def save_outro_preview(output_png: str = "outro_test.png", logo_path: Optional[str] = None) -> str:
    resolved_logo = resolve_logo_path(logo_path)
    frame = _render_logo_outro_frame(1280, 720, resolved_logo)
    Image.fromarray(frame).save(output_png)
    return output_png


if __name__ == "__main__":
    target_logo = resolve_logo_path()
    saved_png = save_outro_preview("outro_test.png", target_logo)
    saved_mp4 = generate_zino_promo_demo(
        output_mp4="zino_kinozhan_realis_promo_720p.mp4",
        logo_image_path=target_logo,
    )
    print("Using logo:", target_logo)
    print("Saved PNG:", saved_png)
    print("Saved MP4:", saved_mp4)
    
