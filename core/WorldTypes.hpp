#pragma once

#include <string>
#include <vector>

namespace ZinoKino {

// تصنيف عام للمنطقة أو البيئة المستخرجة من ملف/معلومات اللعبة
enum class EnvironmentCategory {
    GenericWorld,
    UrbanStreet,
    IndustrialOrPort,
    RuralOrWilderness,
    HighwayOrTrack,
    InteriorOrFacility
};

// تصنيف الكيانات داخل المشهد السينمائي والفيزيائي
enum class EntityKind {
    Character,
    Vehicle,
    PropOrObject,
    CameraRig
};

// إحداثيات ثلاثية الأبعاد للحركة والموقع والسرعة والتسارع
struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

// بطاقة تعريف عامة لأي كيان قادم من ملف/معلومات اللعبة أو من تفاصيلك الخاصة
struct EntityProfile {
    std::string id;
    std::string label;
    std::string referenceTag;      // مثل اسم المركبة أو الشخصية أو الغرض في اللعبة
    EntityKind kind = EntityKind::Character;
    double massKg = 70.0;
    double radiusMeters = 0.6;
    std::string visualStyleNote;
    std::string behaviorNote;
};

// بيانات العالم المستقبلة عبر الرمز من أي لعبة (دون تقييد بلعبة أو سنة ثابتة)
struct LinkedWorldData {
    std::string bridgeToken;       // رمز الربط للتحقق من سلامة النقل
    std::string checksum;          // بصمة المحتوى لضمان عدم نقص البيانات
    std::string sourceTitle;       // اسم اللعبة أو المصدر الخارجي
    std::string sourceSummary;     // ملخص أو محتوى مستخرج من ملف اللعبة أو معلوماتها
    EnvironmentCategory environment = EnvironmentCategory::GenericWorld;
    std::string eraOrMoodTag;      // حقبة أو طابع زمني/بصري حسب اللعبة أو المدخلات
    std::vector<std::string> tags;
    std::vector<EntityProfile> entities;
};

// حالة العالم اللحظية أثناء تشغيل المحرك وتوليد المشاهد
struct WorldSnapshot {
    std::string activeSourceTitle = "Unlinked World";
    EnvironmentCategory environment = EnvironmentCategory::GenericWorld;
    int timeOfDayHour = 12;
    double intensityLevel = 0.5;   // مستوى الحركة أو التوتر أو الأكشن (0.0 إلى 1.0)
    bool dynamicTrafficActive = true;
    bool ambientEffectsActive = true;
    std::string customUserDetail;  // اللمسة أو التفصيل الخاص الذي تضيفه أنت وقت الحاجة
};

} // namespace ZinoKino
