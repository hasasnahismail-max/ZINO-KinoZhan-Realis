import streamlit as st
from zino_video_engine import generate_zino_video

st.set_page_config(page_title="ZINO-KinoZhan-Realis", layout="centered")
st.title("ZINO-KinoZhan-Realis | ZTFDMVE")
st.caption("محرك توليد ومونتاج المشاهد السينمائية")

with st.form("scene_form"):
    prompt = st.text_area(
        "اكتب وصف المشهد بالتفصيل:",
        value="مشهد افتتاحية لمدينة لوس انجلوس الصباح سنة 1999",
        height=90,
    )
    duration = st.slider("مدة المشهد (ثواني):", min_value=2.0, max_value=12.0, value=5.0, step=1.0)
    submitted = st.form_submit_button("توليد المشهد الآن")

if submitted:
    if not prompt.strip():
        st.warning("اكتب وصفاً للمشهد أولاً.")
    else:
        with st.spinner("جاري رندرة المشهد السينمائي..."):
            video_path = generate_zino_video(prompt=prompt, duration_sec=duration)
        st.success("تم إنشاء المشهد بنجاح!")
        st.video(video_path)
        with open(video_path, "rb") as f:
            st.download_button("تحميل الفيديو MP4", f, file_name="zino_scene.mp4", mime="video/mp4")
            
