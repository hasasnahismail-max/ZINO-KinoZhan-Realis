import os
import tempfile
from pathlib import Path
import streamlit as st

from zino_video_engine import SequenceAssembler, SequenceClip

st.set_page_config(
    page_title="ZINO-KinoZhan-Realis",
    page_icon="🎬",
    layout="centered",
)

# تنسيق الألوان المطابق لـ video_1.mp4 (بنفسجي داكن + أرجواني + لمسات تركوازية)
st.markdown(
    """
    <style>
        .stApp {
            background: linear-gradient(180deg, #120822 0%, #1c0d36 55%, #130924 100%);
            color: #f3e8ff;
        }
        .zino-header {
            background: rgba(54, 24, 107, 0.55);
            border: 1px solid rgba(167, 139, 250, 0.35);
            border-radius: 16px;
            padding: 16px 18px;
            margin-bottom: 16px;
        }
        .zino-title {
            font-size: 1.55rem;
            font-weight: 800;
            color: #5eead4;
            margin: 0 0 4px 0;
        }
        .zino-sub {
            font-size: 0.92rem;
            color: #e9d5ff;
            margin: 0;
        }
        .zino-card {
            background: rgba(43, 19, 87, 0.65);
            border: 1px solid rgba(139, 92, 246, 0.35);
            border-radius: 14px;
            padding: 14px;
            margin-bottom: 12px;
        }
        .stButton > button {
            background: linear-gradient(90deg, #5b21b6 0%, #7c3aed 100%);
            color: #ffffff;
            border: 1px solid rgba(196, 181, 253, 0.3);
            border-radius: 10px;
            font-weight: 700;
        }
        .stButton > button:hover {
            border-color: #2dd4bf;
            color: #ccfbf1;
        }
        div[data-testid="stTextInput"] input,
        div[data-testid="stTextArea"] textarea,
        div[data-testid="stNumberInput"] input {
            background-color: #241047 !important;
            color: #f5f3ff !important;
            border: 1px solid rgba(167, 139, 250, 0.4) !important;
            border-radius: 10px !important;
        }
    </style>
    """,
    unsafe_allow_html=True,
)

st.markdown(
    """
    <div class="zino-header">
        <div class="zino-title">ZINO-KinoZhan-Realis</div>
        <p class="zino-sub">استوديو التسلسل الزمني والدمج والإخراج النهائي (MP4)</p>
    </div>
    """,
    unsafe_allow_html=True,
)

# تهيئة حالة الجلسة والتسلسل
if "assembler" not in st.session_state:
    st.session_state.assembler = SequenceAssembler(width=854, height=480, fps=24)
if "session_log" not in st.session_state:
    st.session_state.session_log = []
if "merged_video_path" not in st.session_state:
    st.session_state.merged_video_path = None


def log_event(message: str) -> None:
    st.session_state.session_log.append(message)


def save_uploaded_file(uploaded_file) -> str:
    suffix = Path(uploaded_file.name).suffix or ".bin"
    tmp = tempfile.NamedTemporaryFile(delete=False, suffix=suffix)
    tmp.write(uploaded_file.getbuffer())
    tmp.close()
    return tmp.name


assembler: SequenceAssembler = st.session_state.assembler

# 1. إعدادات الإخراج العام
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.subheader("1. إعدادات الإخراج")
col_w, col_h, col_fps = st.columns(3)
with col_w:
    assembler.width = st.number_input("العرض (px)", min_value=320, max_value=1920, value=assembler.width, step=2)
with col_h:
    assembler.height = st.number_input("الارتفاع (px)", min_value=240, max_value=1080, value=assembler.height, step=2)
with col_fps:
    assembler.fps = st.number_input("الإطارات (FPS)", min_value=12, max_value=60, value=assembler.fps, step=1)
st.markdown("</div>", unsafe_allow_html=True)

# 2. إضافة لقطة جديدة إلى التسلسل الزمني
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.subheader("2. إضافة لقطة إلى التسلسل الزمني")

preset_options = {
    "مطاردة ليلية على أسفلت مبلل": (64, 24, 110),
    "أجواء سينمائية تركوازية": (15, 76, 92),
    "مشهد غسق أرجواني داكن": (45, 16, 78),
    "لقطة تمهيدية داكنة": (24, 18, 38),
}

clip_title = st.text_input("عنوان اللقطة", value="لقطة افتتاحية")
clip_duration = st.slider("مدة اللقطة الثابتة (ثانية)", min_value=1.0, max_value=15.0, value=4.0, step=0.5)
selected_preset = st.selectbox("لون/طابع تمهيدي (إذا لم ترفع ملفاً)", list(preset_options.keys()))
uploaded_media = st.file_uploader(
    "ارفع صورة أو مقطع فيديو قصير (اختياري)",
    type=["png", "jpg", "jpeg", "webp", "mp4", "mov", "avi"],
)

if st.button("إلحاق بالتسلسل الزمني", use_container_width=True):
    img_path = None
    vid_path = None

    if uploaded_media is not None:
        saved_path = save_uploaded_file(uploaded_media)
        ext = Path(uploaded_media.name).suffix.lower()
        if ext in {".mp4", ".mov", ".avi"}:
            vid_path = saved_path
        else:
            img_path = saved_path

    new_clip = SequenceClip(
        title=clip_title.strip() or f"لقطة {len(assembler.clips) + 1}",
        duration_sec=float(clip_duration),
        image_path=img_path,
        video_path=vid_path,
        fallback_color=preset_options[selected_preset],
    )
    assembler.add_clip(new_clip)
    log_event(f"تمت إضافة: {new_clip.title} ({new_clip.duration_sec}s)")
    st.success(f"تمت إضافة '{new_clip.title}' إلى التسلسل الزمني.")
st.markdown("</div>", unsafe_allow_html=True)

# 3. المصفوفة الزمنية للتسلسل (Scene Sequence Timeline)
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.subheader("3. المصفوفة الزمنية للتسلسل (Scene Sequence Timeline)")

if not assembler.clips:
    st.info("لا توجد مشاهد مضافة في التسلسل حالياً.")
else:
    for idx, clip in enumerate(assembler.clips):
        source_label = "فيديو" if clip.video_path else ("صورة" if clip.image_path else "طابع لوني")
        c1, c2, c3, c4 = st.columns([4, 1, 1, 1])
        with c1:
            st.write(f"**{idx + 1}. {clip.title}** — *{source_label}* ({clip.duration_sec}s)")
        with c2:
            if st.button("⬆️", key=f"up_{idx}", help="نقل للأعلى"):
                if assembler.move_clip(idx, "up"):
                    log_event(f"نقل اللقطة '{clip.title}' للأعلى")
                    st.rerun()
        with c3:
            if st.button("⬇️", key=f"down_{idx}", help="نقل للأسفل"):
                if assembler.move_clip(idx, "down"):
                    log_event(f"نقل اللقطة '{clip.title}' للأسفل")
                    st.rerun()
        with c4:
            if st.button("🗑️", key=f"del_{idx}", help="حذف اللقطة"):
                if assembler.remove_clip(idx):
                    log_event(f"حذف اللقطة '{clip.title}'")
                    st.rerun()

    col_merge, col_clear = st.columns([2, 1])
    with col_merge:
        if st.button("دمج وإخراج الفيديو النهائي (MP4)", use_container_width=True):
            try:
                with st.spinner("جاري تجميع ودمج التسلسل إلى ملف MP4..."):
                    out_path = assembler.render_to_mp4()
                    st.session_state.merged_video_path = out_path
                log_event(f"تم إخراج الفيديو النهائي: {os.path.basename(out_path)}")
                st.success("اكتمل دمج الفيديو بنجاح!")
            except Exception as exc:
                st.error(f"حدث خطأ أثناء الدمج: {exc}")
    with col_clear:
        if st.button("تفريغ التسلسل", use_container_width=True):
            assembler.clear()
            st.session_state.merged_video_path = None
            log_event("تم تفريغ التسلسل الزمني")
            st.rerun()

if st.session_state.merged_video_path and os.path.exists(st.session_state.merged_video_path):
    st.divider()
    st.subheader("الفيديو النهائي المدمج")
    st.video(st.session_state.merged_video_path)
    with open(st.session_state.merged_video_path, "rb") as f:
        st.download_button(
            label="تحميل ملف الفيديو (MP4)",
            data=f.read(),
            file_name="ZINO_KinoZhan_Sequence.mp4",
            mime="video/mp4",
            use_container_width=True,
        )
st.markdown("</div>", unsafe_allow_html=True)

# 4. سجل الجلسة (Session Log)
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.subheader("سجل الجلسة (Session Log)")
if not st.session_state.session_log:
    st.caption("سجل الجلسة فارغ.")
else:
    for item in reversed(st.session_state.session_log[-15:]):
        st.write(f"• {item}")
st.markdown("</div>", unsafe_allow_html=True)
                
