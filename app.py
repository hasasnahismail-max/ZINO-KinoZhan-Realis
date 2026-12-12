import copy
import json
import os
import random
import tempfile
from pathlib import Path
import streamlit as st

from contracts.validator import validate_job_spec
from engine.core import generate_frames
from exporter.video_exporter import export_run_artifacts
from zino_video_engine import SequenceAssembler, SequenceClip

st.set_page_config(
    page_title="ZINO-KinoZhan-Realis",
    page_icon="🎬",
    layout="centered",
)


def detect_user_language() -> str:
    """كشف لغة المستخدم تلقائياً من سياق المتصفح مع رجوع آمن للعربية."""
    try:
        locale_val = getattr(st.context, "locale", None)
        if isinstance(locale_val, str) and locale_val.strip():
            return locale_val.split("-")[0].lower()
    except Exception:
        pass

    try:
        headers = getattr(st.context, "headers", None)
        if headers:
            accept_lang = headers.get("Accept-Language") or headers.get("accept-language") or ""
            if accept_lang:
                primary = accept_lang.split(",")[0].split(";")[0].strip().lower()
                if primary:
                    return primary.split("-")[0]
    except Exception:
        pass

    return "ar"


def is_rtl_language(lang_code: str) -> bool:
    return lang_code.lower() in {"ar", "fa", "ur", "he"}


detected_lang = detect_user_language()
if "ui_lang" not in st.session_state:
    st.session_state.ui_lang = detected_lang

active_lang = st.session_state.ui_lang
is_rtl = is_rtl_language(active_lang)
text_dir = "rtl" if is_rtl else "ltr"
text_align = "right" if is_rtl else "left"

# تنسيق الألوان البنفسجي الداكن + الأرجواني + اللمسات التركوازية وضبط النصوص المختلطة للجوال
st.markdown(
    f"""
    <style>
        .stApp {{
            background: linear-gradient(180deg, #120822 0%, #1c0d36 55%, #130924 100%);
            color: #f3e8ff;
            padding-bottom: 72px;
            direction: {text_dir};
            text-align: {text_align};
        }}
        label, .stSlider label, .stNumberInput label, .stTextInput label, .stSelectbox label {{
            color: #f3e8ff !important;
            font-weight: 600 !important;
            direction: {text_dir};
            text-align: {text_align};
        }}
        .zino-header {{
            background: rgba(54, 24, 107, 0.55);
            border: 1px solid rgba(167, 139, 250, 0.35);
            border-radius: 16px;
            padding: 16px 18px;
            margin-bottom: 16px;
            direction: {text_dir};
            text-align: {text_align};
        }}
        .zino-title {{
            font-size: 1.55rem;
            font-weight: 800;
            color: #5eead4;
            margin: 0 0 4px 0;
            direction: ltr;
            unicode-bidi: isolate;
            text-align: {text_align};
        }}
        .zino-sub {{
            font-size: 0.92rem;
            color: #e9d5ff;
            margin: 0;
            direction: {text_dir};
            text-align: {text_align};
        }}
        .zino-card {{
            background: rgba(43, 19, 87, 0.65);
            border: 1px solid rgba(139, 92, 246, 0.35);
            border-radius: 14px;
            padding: 14px;
            margin-bottom: 12px;
            direction: {text_dir};
            text-align: {text_align};
        }}
        .zino-mixed-line {{
            font-size: 0.92rem;
            color: #e9d5ff;
            line-height: 1.65;
            margin: 6px 0 10px 0;
            direction: {text_dir};
            text-align: {text_align};
            unicode-bidi: plaintext;
        }}
        .zino-ltr-token {{
            direction: ltr;
            unicode-bidi: isolate;
            display: inline-block;
        }}
        .stButton > button,
        div[data-testid="stButton"] button,
        div[data-testid="column"] button {{
            background: linear-gradient(90deg, #5b21b6 0%, #7c3aed 100%) !important;
            color: #ffffff !important;
            border: 1px solid rgba(196, 181, 253, 0.35) !important;
            border-radius: 10px !important;
            font-weight: 700 !important;
            min-height: 2.4rem !important;
            padding: 0.25rem 0.5rem !important;
        }}
        .stButton > button *,
        div[data-testid="stButton"] button *,
        div[data-testid="column"] button * {{
            color: #ffffff !important;
        }}
        .stButton > button:hover,
        div[data-testid="stButton"] button:hover,
        div[data-testid="column"] button:hover {{
            border-color: #2dd4bf !important;
            color: #ccfbf1 !important;
        }}
        .stDownloadButton > button {{
            background: linear-gradient(90deg, #0f766e 0%, #14b8a6 100%) !important;
            color: #ffffff !important;
            border: 1px solid rgba(94, 234, 212, 0.45) !important;
            border-radius: 10px !important;
            font-weight: 700 !important;
        }}
        .stDownloadButton > button * {{
            color: #ffffff !important;
        }}
        .stDownloadButton > button:hover {{
            border-color: #f3e8ff !important;
            color: #ffffff !important;
        }}
        div[data-testid="stTextInput"] input,
        div[data-testid="stTextArea"] textarea,
        div[data-testid="stNumberInput"] input {{
            background-color: #241047 !important;
            color: #f5f3ff !important;
            border: 1px solid rgba(167, 139, 250, 0.4) !important;
            border-radius: 10px !important;
        }}
    </style>
    """,
    unsafe_allow_html=True,
)

st.markdown(
    f"""
    <div class="zino-header">
        <div class="zino-title">ZINO-KinoZhan-Realis</div>
        <p class="zino-sub">استوديو التسلسل الزمني والدمج والإخراج النهائي (<span class="zino-ltr-token">MP4</span>)</p>
        <p class="zino-mixed-line">اللغة المكتشفة تلقائياً: <span class="zino-ltr-token">{active_lang}</span> | الاتجاه: <span class="zino-ltr-token">{text_dir.upper()}</span></p>
    </div>
    """,
    unsafe_allow_html=True,
)

# 1. تهيئة حالة الجلسة والتسلسل
if "assembler" not in st.session_state:
    st.session_state.assembler = SequenceAssembler(width=854, height=480, fps=24)
if "session_log" not in st.session_state:
    st.session_state.session_log = []
if "merged_video_path" not in st.session_state:
    st.session_state.merged_video_path = None
if "last_contract_dir" not in st.session_state:
    st.session_state.last_contract_dir = None
if "last_contract_spec" not in st.session_state:
    st.session_state.last_contract_spec = None
if "contract_runs_count" not in st.session_state:
    st.session_state.contract_runs_count = 0
if "zino_last_error" not in st.session_state:
    st.session_state.zino_last_error = None


def log_event(message: str) -> None:
    st.session_state.session_log.append(message)


def save_uploaded_file(uploaded_file) -> str:
    suffix = Path(uploaded_file.name).suffix or ".bin"
    tmp = tempfile.NamedTemporaryFile(delete=False, suffix=suffix)
    tmp.write(uploaded_file.getbuffer())
    tmp.close()
    return tmp.name


assembler: SequenceAssembler = st.session_state.assembler

# 2. إعدادات الإخراج العام
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.markdown(
    '<h3 style="margin:0 0 8px 0;">1. إعدادات الإخراج العام</h3>',
    unsafe_allow_html=True,
)
if st.button("إعادة تعيين إعدادات الإخراج العام", use_container_width=True):
    assembler.width = 854
    assembler.height = 480
    assembler.fps = 24
    st.session_state["out_width_input"] = 854
    st.session_state["out_height_input"] = 480
    st.session_state["out_fps_input"] = 24
    log_event("تمت إعادة تعيين إعدادات الإخراج العام إلى 854x480 و 24 FPS")
    st.rerun()

col_w, col_h, col_fps = st.columns(3)
with col_w:
    assembler.width = st.number_input(
        "العرض (px)",
        min_value=320,
        max_value=1920,
        value=assembler.width,
        step=2,
        key="out_width_input",
    )
with col_h:
    assembler.height = st.number_input(
        "الارتفاع (px)",
        min_value=240,
        max_value=1080,
        value=assembler.height,
        step=2,
        key="out_height_input",
    )
with col_fps:
    assembler.fps = st.number_input(
        "الإطارات (FPS)",
        min_value=12,
        max_value=60,
        value=assembler.fps,
        step=1,
        key="out_fps_input",
    )
st.markdown("</div>", unsafe_allow_html=True)

# 3. إضافة لقطة جديدة إلى التسلسل الزمني
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.markdown(
    '<h3 style="margin:0 0 8px 0;">2. إضافة لقطة إلى التسلسل الزمني</h3>',
    unsafe_allow_html=True,
)

preset_options = {
    "مطاردة ليلية على أسفلت مبلل": (64, 24, 110),
    "أجواء سينمائية تركوازية": (15, 76, 92),
    "مشهد عميق أرجواني داكن": (45, 16, 78),
    "لقطة تمهيدية داكنة": (24, 18, 38),
}
preset_names = list(preset_options.keys())

if st.button("إعادة تعيين حقول إضافة اللقطة", use_container_width=True):
    st.session_state["new_clip_title"] = "لقطة افتتاحية"
    st.session_state["new_clip_duration"] = 4.0
    st.session_state["new_clip_preset"] = preset_names[0]
    log_event("تمت إعادة تعيين حقول إضافة اللقطة إلى القيم الافتراضية")
    st.rerun()

clip_title = st.text_input("عنوان اللقطة", value="لقطة افتتاحية", key="new_clip_title")
clip_duration = st.slider(
    "مدة اللقطة الثابتة (ثانية)",
    min_value=2.0,
    max_value=15.0,
    value=4.0,
    step=0.5,
    key="new_clip_duration",
)
selected_preset = st.selectbox(
    "لون / طابع تمهيدي (إذا لم ترفع ملفاً)",
    preset_names,
    key="new_clip_preset",
)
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

    clip = SequenceClip(
        title=clip_title.strip() or "لقطة بدون عنوان",
        duration_sec=float(clip_duration),
        image_path=img_path,
        video_path=vid_path,
        fallback_color=preset_options[selected_preset],
    )
    assembler.add_clip(clip)
    log_event(f"تم إلحاق اللقطة '{clip.title}' ({clip.duration_sec}s)")
    st.rerun()

st.markdown("</div>", unsafe_allow_html=True)

# 4. المصفوفة الزمنية للتسلسل (Scene Sequence Timeline)
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.markdown(
    '<h3 style="margin:0 0 6px 0;">3. المصفوفة الزمنية للتسلسل <span class="zino-ltr-token">(Scene Sequence Timeline)</span></h3>',
    unsafe_allow_html=True,
)

has_merged_video = bool(
    st.session_state.merged_video_path and os.path.exists(st.session_state.merged_video_path)
)
has_contract_out = bool(
    st.session_state.last_contract_dir and Path(st.session_state.last_contract_dir).exists()
)
seq_dur_summary = sum(float(c.duration_sec) for c in assembler.clips)
merged_status_label = "جاهز" if has_merged_video else "غير جاهز"
contract_status_label = "متاح" if has_contract_out else "لا يوجد"

st.markdown(
    f"""
    <div class="zino-mixed-line">
        ملخص الحالة — اللقطات: <span class="zino-ltr-token">{len(assembler.clips)} ({seq_dur_summary:.1f}s)</span> |
        الفيديو النهائي: {merged_status_label} |
        ناتج المهمة القياسية: {contract_status_label} |
        تنفيذ المهام: <span class="zino-ltr-token">{st.session_state.contract_runs_count}</span>
    </div>
    """,
    unsafe_allow_html=True,
)

if not assembler.clips:
    st.info("لا توجد مشاهد مضافة في التسلسل حالياً")
else:
    col_dup_last, col_rem_last = st.columns(2)
    with col_dup_last:
        if st.button("تكرار آخر لقطة", use_container_width=True):
            last_clip = assembler.clips[-1]
            duplicated = SequenceClip(
                title=f"{last_clip.title} (نسخة)",
                duration_sec=float(last_clip.duration_sec),
                image_path=last_clip.image_path,
                video_path=last_clip.video_path,
                fallback_color=last_clip.fallback_color,
            )
            assembler.add_clip(duplicated)
            log_event(f"تم تكرار اللقطة '{last_clip.title}' ({last_clip.duration_sec}s)")
            st.rerun()
    with col_rem_last:
        if st.button("إزالة آخر لقطة", use_container_width=True):
            last_idx = len(assembler.clips) - 1
            removed_title = assembler.clips[last_idx].title
            if assembler.remove_clip(last_idx):
                log_event(f"تمت إزالة آخر لقطة '{removed_title}'")
                st.rerun()

    if len(assembler.clips) > 1:
        if st.button("عكس ترتيب التسلسل", use_container_width=True):
            assembler.clips.reverse()
            log_event("تم عكس ترتيب اللقطات في التسلسل الزمني")
            st.rerun()

    for idx, clip in enumerate(assembler.clips):
        source_label = "فيديو" if clip.video_path else ("صورة" if clip.image_path else "تمهيدي")
        st.markdown(
            f"""
            <div class="zino-mixed-line">
                <strong>#<span class="zino-ltr-token">{idx + 1}</span> — {clip.title}</strong>
                ({source_label} | <span class="zino-ltr-token">{clip.duration_sec}s</span>)
            </div>
            """,
            unsafe_allow_html=True,
        )
        c1, c2, c3 = st.columns(3)
        with c1:
            if st.button("أعلى", key=f"up_{idx}", use_container_width=True, help="نقل للأعلى"):
                if assembler.move_clip(idx, "up"):
                    log_event(f"نقل اللقطة '{clip.title}' للأعلى")
                    st.rerun()
        with c2:
            if st.button("أسفل", key=f"down_{idx}", use_container_width=True, help="نقل للأسفل"):
                if assembler.move_clip(idx, "down"):
                    log_event(f"نقل اللقطة '{clip.title}' للأسفل")
                    st.rerun()
        with c3:
            if st.button("حذف", key=f"del_{idx}", use_container_width=True, help="حذف اللقطة"):
                if assembler.remove_clip(idx):
                    log_event(f"حذف اللقطة '{clip.title}'")
                    st.rerun()
        st.divider()

col_merge, col_clear = st.columns([2, 1])
with col_merge:
    if st.button("دمج وإخراج الفيديو النهائي (MP4)", use_container_width=True):
        if not assembler.clips:
            st.session_state.zino_last_error = "محاولة دمج التسلسل بدون وجود أي لقطة مضافة."
            st.warning("أضف لقطة واحدة على الأقل إلى التسلسل قبل الدمج.")
        else:
            try:
                with st.spinner("جاري تجميع ودمج التسلسل إلى ملف MP4..."):
                    out_path = assembler.render_to_mp4()
                    st.session_state.merged_video_path = out_path
                    st.session_state.zino_last_error = None
                    log_event(f"تم إخراج الفيديو النهائي ({os.path.basename(out_path)})")
                    st.success("اكتمل دمج الفيديو بنجاح")
            except Exception as exc:
                st.session_state.zino_last_error = str(exc)
                st.error(f"حدث خطأ أثناء الدمج: {exc}")
with col_clear:
    if st.button("تفريغ التسلسل", use_container_width=True):
        assembler.clear()
        st.session_state.merged_video_path = None
        log_event("تم تفريغ التسلسل الزمني")
        st.rerun()

sequence_snapshot = {
    "output": {
        "width": int(assembler.width),
        "height": int(assembler.height),
        "fps": int(assembler.fps),
    },
    "total_clips": len(assembler.clips),
    "total_duration_sec": round(seq_dur_summary, 2),
    "has_merged_video": has_merged_video,
    "last_merged_video_path": st.session_state.merged_video_path if has_merged_video else None,
    "has_contract_output": has_contract_out,
    "contract_runs_count": int(st.session_state.contract_runs_count),
    "clips": [
        {
            "index": i + 1,
            "title": c.title,
            "duration_sec": float(c.duration_sec),
            "source_type": "video" if c.video_path else ("image" if c.image_path else "preset"),
        }
        for i, c in enumerate(assembler.clips)
    ],
}
st.download_button(
    label="تحميل ملخص التسلسل والحالة (JSON)",
    data=json.dumps(sequence_snapshot, indent=2, ensure_ascii=False),
    file_name="ZINO_KinoZhan_Sequence_State.json",
    mime="application/json",
    use_container_width=True,
)

if st.session_state.merged_video_path and os.path.exists(st.session_state.merged_video_path):
    st.divider()
    st.markdown('<h4 style="margin:0 0 6px 0;">الفيديو النهائي المدمج</h4>', unsafe_allow_html=True)
    st.markdown(
        f'<div class="zino-mixed-line">مسار الملف: <span class="zino-ltr-token">{st.session_state.merged_video_path}</span></div>',
        unsafe_allow_html=True,
    )
    st.video(st.session_state.merged_video_path)
    with open(st.session_state.merged_video_path, "rb") as f:
        st.download_button(
            label="تحميل ملف الفيديو (MP4)",
            data=f.read(),
            file_name="ZINO_KinoZhan_Sequence.mp4",
            mime="video/mp4",
            use_container_width=True,
        )
    if st.button("إخفاء الفيديو المدمج فقط (الإبقاء على اللقطات)", use_container_width=True):
        st.session_state.merged_video_path = None
        log_event("تم إخفاء الفيديو المدمج مع الإبقاء على لقطات التسلسل الزمني")
        st.rerun()

st.markdown("</div>", unsafe_allow_html=True)

# 5. سجل الجلسة (Session Log)
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.markdown(
    '<h3 style="margin:0 0 8px 0;">4. سجل الجلسة <span class="zino-ltr-token">(Session Log)</span></h3>',
    unsafe_allow_html=True,
)
if not st.session_state.session_log:
    st.caption("سجل الجلسة فارغ")
else:
    for item in reversed(st.session_state.session_log[-15:]):
        st.markdown(f'<div class="zino-mixed-line">• {item}</div>', unsafe_allow_html=True)
    st.download_button(
        label="تحميل سجل الجلسة (TXT)",
        data="\n".join(st.session_state.session_log),
        file_name="ZINO_KinoZhan_Session_Log.txt",
        mime="text/plain",
        use_container_width=True,
    )
    if st.button("مسح سجل الجلسة", use_container_width=True):
        st.session_state.session_log = []
        st.rerun()
st.markdown("</div>", unsafe_allow_html=True)

# 6. تشغيل مهمة قياسية عبر العقد (job_spec.json -> contracts -> engine -> exporter)
st.markdown('<div class="zino-card">', unsafe_allow_html=True)
st.markdown(
    '<h3 style="margin:0 0 8px 0;">5. تشغيل مهمة قياسية عبر العقد <span class="zino-ltr-token">(job_spec.json)</span></h3>',
    unsafe_allow_html=True,
)

spec_path = Path("job_spec.json")
is_valid, spec_data, validation_msg = validate_job_spec(spec_path)

if not is_valid:
    st.session_state.zino_last_error = f"فشل التحقق من العقد: {validation_msg}"
    st.error(st.session_state.zino_last_error)
else:
    default_dur = float(spec_data["render"].get("duration_sec", 8.0))
    clamped_default = max(2.0, min(15.0, default_dur))
    default_seed = int(spec_data.get("scene", {}).get("seed", 42))
    default_preset = str(spec_data.get("scene", {}).get("preset", "nocturnal_highway"))
    default_fps = int(spec_data.get("render", {}).get("fps", 24))

    col_reset, col_rand_seed = st.columns(2)
    with col_reset:
        if st.button("إعادة تعيين إعدادات المهمة القياسية", use_container_width=True):
            st.session_state["contract_duration_slider"] = clamped_default
            st.session_state["contract_seed_input"] = default_seed
            st.session_state["contract_fps_input"] = default_fps
            st.session_state["contract_preset_input"] = default_preset
            st.session_state.zino_last_error = None
            log_event("تمت إعادة تعيين إعدادات المهمة القياسية إلى القيم الافتراضية")
            st.rerun()
    with col_rand_seed:
        if st.button("بذرة عشوائية جديدة", use_container_width=True):
            new_seed 
            new_seed = random.randint(1000, 999999)
            st.session_state["contract_seed_input"] = new_seed
            log_event(f"تم توليد بذرة عشوائية جديدة: {new_seed}")
            st.rerun()

    selected_job_duration = st.slider(
        "مدة المهمة القياسية (ثانية)",
        min_value=2.0,
        max_value=15.0,
        value=clamped_default,
        step=0.5,
        key="contract_duration_slider",
    )

    col_seed, col_fps_job = st.columns(2)
    with col_seed:
        selected_seed = st.number_input(
            "البذرة العشوائية (Seed)",
            min_value=0,
            max_value=999999,
            value=default_seed,
            step=1,
            key="contract_seed_input",
        )
    with col_fps_job:
        selected_job_fps = st.number_input(
            "معدل الإطارات (FPS)",
            min_value=12,
            max_value=60,
            value=default_fps,
            step=1,
            key="contract_fps_input",
        )

    quick_presets = [
        "nocturnal_highway",
        "night_highway_v2",
        "cyber_violet_lane",
        "teal_horizon",
    ]
    selected_quick_preset = st.selectbox(
        "اختيار سريع للطابع (Preset)",
        quick_presets,
        key="quick_preset_selector",
    )
    if st.button("تطبيق الطابع السريع", use_container_width=True):
        st.session_state["contract_preset_input"] = selected_quick_preset
        log_event(f"تم تطبيق الطابع السريع: {selected_quick_preset}")
        st.rerun()

    selected_job_preset = st.text_input(
        "اسم الطابع (Preset)",
        value=default_preset,
        key="contract_preset_input",
    )

    run_spec = copy.deepcopy(spec_data)
    run_spec["render"]["duration_sec"] = float(selected_job_duration)
    run_spec["render"]["fps"] = int(selected_job_fps)
    run_spec.setdefault("scene", {})
    run_spec["scene"]["seed"] = int(selected_seed)
    run_spec["scene"]["preset"] = selected_job_preset.strip() or default_preset

    st.markdown(
        f"""
        <div class="zino-mixed-line">
            العقد صالح للمهمة: <span class="zino-ltr-token">{run_spec['job_id']}</span> |
            الدقة: <span class="zino-ltr-token">{run_spec['render']['resolution']}</span> |
            المدة: <span class="zino-ltr-token">{run_spec['render']['duration_sec']}s</span> |
            FPS: <span class="zino-ltr-token">{run_spec['render']['fps']}</span> |
            Seed: <span class="zino-ltr-token">{run_spec['scene']['seed']}</span>
        </div>
        """,
        unsafe_allow_html=True,
    )
    with st.expander("عرض محتوى job_spec.json"):
        st.json(run_spec)

    st.download_button(
        label="تحميل إعدادات المهمة الحالية (run_spec.json)",
        data=json.dumps(run_spec, indent=2, ensure_ascii=False),
        file_name=f"{run_spec.get('job_id', 'job_spec')}_current_spec.json",
        mime="application/json",
        use_container_width=True,
    )

    if st.button("تشغيل المهمة القياسية وتوليد المخرجات", use_container_width=True):
        try:
            with st.spinner("جاري التحقق وتوليد الإطارات وتصدير المخرجات..."):
                frames = generate_frames(run_spec)
                out_dir = export_run_artifacts(run_spec, frames, output_root=Path("outputs"))
                st.session_state.last_contract_dir = str(out_dir)
                st.session_state.last_contract_spec = run_spec
                st.session_state.contract_runs_count += 1
                st.session_state.zino_last_error = None
                log_event(
                    f"تم تنفيذ المهمة القياسية '{run_spec['job_id']}' (seed={run_spec['scene']['seed']}, fps={run_spec['render']['fps']}, {run_spec['render']['duration_sec']}s) داخل {out_dir}"
                )
                st.success(f"تم التصدير بنجاح إلى: {out_dir}")
        except Exception as exc:
            st.session_state.zino_last_error = str(exc)
            st.error(f"حدث خطأ أثناء تنفيذ المهمة القياسية: {exc}")

    if st.button("تشغيل وإلحاق المهمة مباشرة بالتسلسل", use_container_width=True):
        try:
            with st.spinner("جاري توليد المهمة وإلحاقها مباشرة بالتسلسل الزمني..."):
                frames = generate_frames(run_spec)
                out_dir = export_run_artifacts(run_spec, frames, output_root=Path("outputs"))
                st.session_state.last_contract_dir = str(out_dir)
                st.session_state.last_contract_spec = run_spec
                st.session_state.contract_runs_count += 1
                st.session_state.zino_last_error = None
                video_file = Path(out_dir) / "render_720p.mp4"
                clip_label = f"{run_spec.get('job_id', 'contract_shot')} ({run_spec.get('scene', {}).get('preset', 'preset')})"
                clip_dur = float(run_spec.get("render", {}).get("duration_sec", selected_job_duration))
                contract_clip = SequenceClip(
                    title=clip_label,
                    duration_sec=clip_dur,
                    video_path=str(video_file) if video_file.exists() else None,
                    fallback_color=(20, 18, 36),
                )
                assembler.add_clip(contract_clip)
                log_event(f"تم توليد وإلحاق '{clip_label}' ({clip_dur}s) مباشرة بالتسلسل الزمني")
                st.rerun()
        except Exception as exc:
            st.session_state.zino_last_error = str(exc)
            st.error(f"حدث خطأ أثناء التشغيل والإلحاق المباشر: {exc}")

    with st.expander("المساعد الذكي لـ ZINO (إصلاح المشاكل وشرح الأدوات)", expanded=False):
        err_now = st.session_state.zino_last_error
        if err_now:
            st.warning(f"المشكلة المسجلة: {err_now}")
            if "job_spec" in err_now or "العقد" in err_now:
                st.markdown("- **طريقة الإصلاح:** تحقق من وجود `job_spec.json` وصحة مفاتيح `render` و`scene`.")
            elif "لقطة" in err_now:
                st.markdown("- **طريقة الإصلاح:** أضف لقطة من قسم (2. إضافة لقطة إلى التسلسل الزمني) أو شغّل مهمة وألحقها بالتسلسل.")
            else:
                st.markdown("- **طريقة الإصلاح:** جرّب **تطبيق ضبط آمن سريع (4s / 24 FPS)** بالأسفل ثم أعد التشغيل.")
        else:
            st.info("النظام جاهز؛ اختر أداة لشرحها أو استعن بالمساعد عند حدوث أي خطأ.")

        help_choice = st.selectbox(
            "ماذا تريد أن يشرح لك المساعد؟",
            [
                "ما هي البذرة العشوائية (Seed)؟",
                "ما الفرق بين المدة و (FPS)؟",
                "ما فائدة الطابع (Preset)؟",
                "كيف أدمج المقاطع وأُخرج (MP4)؟",
            ],
            key="zino_assistant_topic",
        )
        if help_choice == "ما هي البذرة العشوائية (Seed)؟":
            st.caption("رقم يوجّه تنوّع أو ثبات التوليد؛ تغيير الرقم يغيّر النتيجة، وتثبيته مع نفس الإعدادات يساعد على إعادة التجربة.")
        elif help_choice == "ما الفرق بين المدة و (FPS)؟":
            st.caption("المدة تحدد طول المقطع بالثواني، وFPS يحدد عدد الإطارات في كل ثانية؛ رفع القيمتين يرفع وقت المعالجة.")
        elif help_choice == "ما فائدة الطابع (Preset)؟":
            st.caption("الـ Preset يحدد طابع المشهد أو الأسلوب البصري المعتمد في المهمة.")
        else:
            st.caption("أضف لقطة أو ألحق مهمة بالتسلسل الزمني، ثم اضغط زر دمج وإخراج الفيديو النهائي (MP4).")

        if st.button("تطبيق ضبط آمن سريع (4s / 24 FPS)", use_container_width=True):
            st.session_state["contract_duration_slider"] = 4.0
            st.session_state["contract_fps_input"] = 24
            st.session_state.zino_last_error = None
            log_event("تم تطبيق ضبط آمن سريع: 4.0s و 24 FPS")
            st.rerun()

    if st.session_state.last_contract_dir:
        if st.button("إخفاء ومسح ناتج المهمة الأخيرة", use_container_width=True):
            st.session_state.last_contract_dir = None
            st.session_state.last_contract_spec = None
            log_event("تم إخفاء ومسح حالة ناتج المهمة القياسية الأخيرة")
            st.rerun()

if st.session_state.last_contract_dir and Path(st.session_state.last_contract_dir).exists():
    contract_dir = Path(st.session_state.last_contract_dir)
    preview_file = contract_dir / "preview_frame.png"
    manifest_file = contract_dir / "run_manifest.json"
    video_file = contract_dir / "render_720p.mp4"

    if video_file.exists():
        active_spec = st.session_state.last_contract_spec or run_spec
        clip_label = f"{active_spec.get('job_id', 'contract_shot')} ({active_spec.get('scene', {}).get('preset', 'preset')})"
        clip_dur = float(active_spec.get("render", {}).get("duration_sec", selected_job_duration))
        if st.button("إرسال ناتج المهمة القياسية إلى التسلسل الزمني", use_container_width=True):
            contract_clip = SequenceClip(
                title=clip_label,
                duration_sec=clip_dur,
                video_path=str(video_file),
                fallback_color=(20, 18, 36),
            )
            assembler.add_clip(contract_clip)
            log_event(f"تم إرسال '{clip_label}' ({clip_dur}s) إلى التسلسل الزمني")
            st.rerun()

    if preview_file.exists():
        st.image(str(preview_file), caption="preview_frame.png")
    if video_file.exists():
        st.video(str(video_file))
    if manifest_file.exists():
        st.code(manifest_file.read_text(encoding="utf-8"), language="json")
        active_spec = st.session_state.last_contract_spec or run_spec
        st.download_button(
            label="تحميل مواصفات التشغيل الحالية (JSON)",
            data=json.dumps(active_spec, indent=2, ensure_ascii=False),
            file_name=f"{active_spec.get('job_id', 'job_spec')}_run_spec.json",
            mime="application/json",
            use_container_width=True,
        )

st.markdown("</div>", unsafe_allow_html=True)
                
