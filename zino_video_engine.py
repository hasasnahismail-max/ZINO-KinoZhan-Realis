from dataclasses import dataclass, field
from pathlib import Path
from typing import List, Optional, Tuple
import tempfile
import numpy as np
from PIL import Image
import imageio.v2 as imageio


@dataclass
class SequenceClip:
    """يمثل لقطة أو مشهداً واحداً داخل التسلسل الزمني."""
    title: str
    duration_sec: float = 4.0
    image_path: Optional[str] = None
    video_path: Optional[str] = None
    fallback_color: Tuple[int, int, int] = (24, 28, 36)
    caption: str = ""
    meta: dict = field(default_factory=dict)


class SequenceAssembler:
    """مسؤول عن ترتيب اللقطات وتوحيد مقاسها ودمجها في ملف MP4 واحد."""

    def __init__(self, width: int = 854, height: int = 480, fps: int = 24):
        self.width = width
        self.height = height
        self.fps = fps
        self.clips: List[SequenceClip] = []

    def add_clip(self, clip: SequenceClip) -> None:
        self.clips.append(clip)

    def clear(self) -> None:
        self.clips.clear()

    def move_clip(self, index: int, direction: str) -> bool:
        """نقل لقطة للأعلى ('up') أو للأسفل ('down') داخل التسلسل."""
        if direction == "up" and index > 0:
            self.clips[index - 1], self.clips[index] = self.clips[index], self.clips[index - 1]
            return True
        if direction == "down" and 0 <= index < len(self.clips) - 1:
            self.clips[index + 1], self.clips[index] = self.clips[index], self.clips[index + 1]
            return True
        return False

    def remove_clip(self, index: int) -> bool:
        if 0 <= index < len(self.clips):
            self.clips.pop(index)
            return True
        return False

    def _fit_frame_to_canvas(self, frame: np.ndarray) -> np.ndarray:
        """تغيير أبعاد الإطار ليطابق (width, height) دون تشويه."""
        img = Image.fromarray(frame).convert("RGB")
        img.thumbnail((self.width, self.height), Image.Resampling.LANCZOS)
        canvas = Image.new("RGB", (self.width, self.height), (12, 14, 20))
        offset_x = (self.width - img.width) // 2
        offset_y = (self.height - img.height) // 2
        canvas.paste(img, (offset_x, offset_y))
        return np.array(canvas)

    def _frames_from_image(self, image_path: str, duration_sec: float) -> List[np.ndarray]:
        total_frames = max(1, int(round(duration_sec * self.fps)))
        base_img = Image.open(image_path).convert("RGB")
        base_arr = self._fit_frame_to_canvas(np.array(base_img))
        return [base_arr.copy() for _ in range(total_frames)]

    def _frames_from_solid_color(self, color: Tuple[int, int, int], duration_sec: float) -> List[np.ndarray]:
        total_frames = max(1, int(round(duration_sec * self.fps)))
        solid = np.zeros((self.height, self.width, 3), dtype=np.uint8)
        solid[:, :] = np.array(color, dtype=np.uint8)
        return [solid.copy() for _ in range(total_frames)]

    def _frames_from_video(self, video_path: str) -> List[np.ndarray]:
        frames: List[np.ndarray] = []
        reader = imageio.get_reader(video_path)
        try:
            for raw_frame in reader:
                if raw_frame.ndim == 3 and raw_frame.shape[2] == 4:
                    raw_frame = raw_frame[:, :, :3]
                frames.append(self._fit_frame_to_canvas(raw_frame))
        finally:
            reader.close()
        return frames

    def build_all_frames(self) -> List[np.ndarray]:
        """تجميع كل إطارات التسلسل بترتيب القائمة."""
        all_frames: List[np.ndarray] = []
        for clip in self.clips:
            if clip.video_path and Path(clip.video_path).exists():
                all_frames.extend(self._frames_from_video(clip.video_path))
            elif clip.image_path and Path(clip.image_path).exists():
                all_frames.extend(self._frames_from_image(clip.image_path, clip.duration_sec))
            else:
                all_frames.extend(self._frames_from_solid_color(clip.fallback_color, clip.duration_sec))
        return all_frames

    def render_to_mp4(self, output_path: Optional[str] = None) -> str:
        """دمج التسلسل الكامل وإخراجه كملف MP4."""
        if not self.clips:
            raise ValueError("التسلسل الزمني فارغ؛ أضف لقطة واحدة على الأقل قبل الدمج.")

        frames = self.build_all_frames()
        if not frames:
            raise RuntimeError("تعذر استخراج أي إطارات صالحة للدمج.")

        if output_path is None:
            tmp_file = tempfile.NamedTemporaryFile(delete=False, suffix=".mp4")
            output_path = tmp_file.name
            tmp_file.close()

        writer = imageio.get_writer(
            output_path,
            fps=self.fps,
            codec="libx264",
            quality=7,
            macro_block_size=16,
        )
        try:
            for frame in frames:
                writer.append_data(frame)
        finally:
            writer.close()

        return output_path
        
