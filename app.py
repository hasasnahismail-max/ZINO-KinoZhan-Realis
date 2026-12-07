import streamlit as st
from zino_video_engine import generate_zino_video

st.set_page_config(page_title="ZINO-KinoZhan-Realis", layout="centered")
st.title("ZINO-KinoZhan-Realis | ZTFDMVE")
st.write("واجهة تشغيل محرك ZINO لتوليد المشاهد محلياً بصيغة MP4.")

prompt = st.text_input("اكتب وصف المشهد:", placeholder="مثال: مشهد افتتاحي لنظام ذكي في مدينة ليلية")
duration = st.slider("مدة المشهد (ثواني):", min_value=2.0, max_value=10.0, value=4.0, step=1.0)

if st.button("توليد المشهد"):
    if not prompt.strip():
        st.warning("اكتب وصفاً للمشهد أولاً.")
    else:
        with st.spinner("جاري توليد الفيديو..."):
            video_path = generate_zino_video(prompt=prompt, duration_sec=duration)
        st.success("تم إنشاء الفيديو بنجاح!")
        st.video(video_path)
        
