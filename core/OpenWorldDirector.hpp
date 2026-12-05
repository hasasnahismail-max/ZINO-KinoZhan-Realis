#pragma once

#include "WorldTypes.hpp"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace ZinoKino {

struct OperationRoomSpec {
    std::string visualLockRule;       // قفل ثبات الشكل والهوية والملابس والمركبات بين اللقطات
    std::string lightingAndAtmosphere;  // هندسة الإضاءة والظلال والعمق الجوي
    std::string lensAndFramingSpec;     // العدسة، زاوية الكاميرا، وحركة التتبع
    std::string physicsPrecisionSpec;   // دقة الكتلة، القصور الذاتي، الاحتكاك، والتصادم
    std::string audioSyncSpec;          // تزامن الصوت، الفولي، الموسيقى، وخفض الخلفية وقت الحوار
    std::string boundEntitiesSummary;   // تفريغ دقيق للكيانات المربوطة من اللعبة أو المدخلات
};

struct DirectedScenePlan {
    int sceneIndex = 1;
    std::string sourceTitle;
    EnvironmentCategory environment = EnvironmentCategory::GenericWorld;
    std::string eraOrMoodTag;
    std::string sceneTitle;
    std::string sceneObjective;
    std::string cameraRig;
    std::string physicsAndMotionNote;
    std::string audioAndScoreCue;
    std::string customDetailApplied;
    OperationRoomSpec opsSpec;
    std::string compiledPrompt;
};

class OpenWorldDirector {
public:
    static std::string toLowerCopy(const std::string& input) {
        std::string out = input;
        for (char& ch : out) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return out;
    }

    static bool containsAny(const std::string& hay, const std::vector<std::string>& needles) {
        for (const auto& n : needles) {
            if (!n.empty() && hay.find(n) != std::string::npos) {
                return true;
            }
        }
        return false;
    }

    static EnvironmentCategory inferEnvironment(const std::string& textLower, EnvironmentCategory fallback) {
        if (containsAny(textLower, {"ميناء", "موانئ", "شاحنة", "رافعة", "بضائع", "port", "dock", "cargo"})) {
            return EnvironmentCategory::IndustrialOrPort;
        }
        if (containsAny(textLower, {"مصنع", "معمل", "ورشة", "factory", "industrial", "workshop"})) {
            return EnvironmentCategory::IndustrialOrPort;
        }
        if (containsAny(textLower, {"ريف", "مزرعة", "قرية", "جبل", "غابة", "rural", "farm", "village", "wilderness"})) {
            return EnvironmentCategory::RuralOrWilderness;
        }
        if (containsAny(textLower, {"طريق سريع", "سباق", "مطاردة", "ملاحقة", "highway", "track", "race", "chase"})) {
            return EnvironmentCategory::HighwayOrTrack;
        }
        if (containsAny(textLower, {"داخل", "غرفة", "متجر", "مبنى", "ممر", "interior", "room", "store", "facility"})) {
            return EnvironmentCategory::InteriorOrFacility;
        }
        if (containsAny(textLower, {"مدينة", "شارع", "حي", "سوق", "city", "street", "district", "urban"})) {
            return EnvironmentCategory::UrbanStreet;
        }
        return fallback;
    }

    static std::string buildEntitiesDigest(const LinkedWorldData& world) {
        if (world.entities.empty()) {
            return "لا توجد كيانات محددة مسبقاً؛ يتم اشتقاق الشخصيات والمركبات والأدوات بدقة من سياق المشهد واللمسة الخاصة.";
        }

        std::string chars;
        std::string vehs;
        std::string props;

        for (const auto& e : world.entities) {
            std::string entry = e.label.empty() ? e.id : e.label;
            if (!e.referenceTag.empty()) {
                entry += " [" + e.referenceTag + "]";
            }
            if (!e.visualStyleNote.empty()) {
                entry += " (" + e.visualStyleNote + ")";
            }

            if (e.kind == EntityKind::Character) {
                chars += (chars.empty() ? "" : "، ") + entry;
            } else if (e.kind == EntityKind::Vehicle) {
                vehs += (vehs.empty() ? "" : "، ") + entry;
            } else {
                props += (props.empty() ? "" : "، ") + entry;
            }
        }

        std::string out;
        if (!chars.empty()) out += "الشخصيات المثبتة: " + chars + ". ";
        if (!vehs.empty())  out += "المركبات المثبتة: " + vehs + ". ";
        if (!props.empty()) out += "العناصر والأدوات المثبتة: " + props + ".";
        return out;
    }

    static DirectedScenePlan directScene(
        const LinkedWorldData& world,
        const std::string& sceneIdea,
        const std::string& customDetail = "",
        double intensityLevel = 0.75,
        int sceneIndex = 1
    ) {
        const double clampedIntensity = std::max(0.0, std::min(1.0, intensityLevel));
        const int safeIndex = std::max(1, sceneIndex);
        const std::string combinedLower = toLowerCopy(
            sceneIdea + " " + customDetail + " " + world.sourceSummary
        );

        DirectedScenePlan plan;
        plan.sceneIndex = safeIndex;
        plan.sourceTitle = world.sourceTitle.empty() ? "Linked Game World" : world.sourceTitle;
        plan.environment = inferEnvironment(combinedLower, world.environment);
        plan.eraOrMoodTag = world.eraOrMoodTag.empty() ? "High-Precision Cinematic World" : world.eraOrMoodTag;
        plan.customDetailApplied = customDetail;

        const bool highAction = clampedIntensity >= 0.65 || containsAny(combinedLower, {
            "مطاردة", "ملاحقة", "سباق", "أكشن", "انفجار", "اصطدام", "سرعة", "اشتباك", "هروب",
            "chase", "pursuit", "race", "action", "impact", "speed", "escape"
        });

        plan.sceneTitle = sceneIdea.empty()
            ? ("المشهد #" + std::to_string(safeIndex) + " في " + plan.sourceTitle)
            : ("المشهد #" + std::to_string(safeIndex) + ": " + sceneIdea);

        plan.sceneObjective = "توليد لقطة سينمائية فائقة الوضوح والثبات ضمن (" + plan.sourceTitle +
            ") مع تطابق كامل بين الحركة الفيزيائية، الهوية البصرية، وسياق الحدث.";

        plan.opsSpec.visualLockRule =
            "قفل صارم لهوية الشخصيات والملابس والمركبات والهندسة المحيطة؛ يُمنع تبديل الشكل أو النسب أو الألوان فجأة بين اللقطات ما لم يفرضه حدث مباشر.";

        plan.opsSpec.boundEntitiesSummary = buildEntitiesDigest(world);

        if (highAction) {
            plan.cameraRig = "كاميرا تتبع سينمائية منخفضة-متوسطة سريعة الاستجابة مع لقطات قريبة جداً (Close-Up) على نقاط التماس والسرعة وإطارات عريضة للفضاء الحركي";
            plan.physicsAndMotionNote = "محاكاة فيزيائية عالية الدقة: كتلة حقيقية، قصور ذاتي أثناء التسارع والكبح والانعطاف، انتقال وزن واضح، واستجابة تصادم متزنة دون انزلاق أو طفو غير طبيعي";
            plan.audioAndScoreCue = "موسيقى أكشن سينمائية محكمة الإيقاع + فولي حركة/محرك/احتكاك فوري + خفض تلقائي لأصوات الخلفية أثناء الحوار";
            plan.opsSpec.lightingAndAtmosphere = "إضاءة درامية عالية التباين (High-Contrast) مع إبراز الحواف (Rim Light)، غبار/دخان حركة خفيف، وعمق ميدان محكوم";
            plan.opsSpec.lensAndFramingSpec = "عدسة 24mm-35mm للحركة الديناميكية و50mm للتفاصيل القريبة مع ثبات أفق الكاميرا ومنع الاهتزاز العشوائي";
        } else {
            plan.cameraRig = "كاميرا سينمائية انسيابية متزنة بحركة مدروسة (Dolly / Smooth Pan) وتركيز عميق يبرز تفاصيل المكان والتفاعل البشري";
            plan.physicsAndMotionNote = "محاكاة فيزيائية هادئة ومتماسكة: ارتكاز كامل للأقدام والمركبات على الأرض، جاذبية مستقرة، وحركة طبيعية متدرجة";
            plan.audioAndScoreCue = "أجواء بيئية واقعية متعددة الطبقات + موسيقى تصويرية متزنة + خفض تلقائي للخلفية وقت الحوار";
            plan.opsSpec.lightingAndAtmosphere = "إضاءة سينمائية طبيعية وموزونة بظلال ناعمة وتدرج لوني متماسك يحافظ على عمق المشهد";
            plan.opsSpec.lensAndFramingSpec = "عدسة 35mm-50mm بتكوين متوازن يربط الشخصية بالمحيط بوضوح سينمائي عالٍ";
        }

        plan.opsSpec.physicsPrecisionSpec = plan.physicsAndMotionNote;
        plan.opsSpec.audioSyncSpec = plan.audioAndScoreCue;

        // بناء الأمر النهائي فائق الدقة لمحركات التوليد والذكاء الاصطناعي
        std::string prompt =
            "ULTRA-HIGH-PRECISION CINEMATIC SEQUENCE | Scene #" + std::to_string(safeIndex) +
            " | Source World: " + plan.sourceTitle +
            " | Era/Mood: " + plan.eraOrMoodTag +
            " | Scene Action: " + plan.sceneTitle +
            " | Camera & Lens: " + plan.cameraRig + " (" + plan.opsSpec.lensAndFramingSpec + ")" +
            " | Lighting & Atmosphere: " + plan.opsSpec.lightingAndAtmosphere +
            " | Physics & Realism: " + plan.physicsAndMotionNote +
            " | Identity & Continuity Lock: " + plan.opsSpec.visualLockRule +
            " | Entities: " + plan.opsSpec.boundEntitiesSummary +
            " | Audio Design: " + plan.audioAndScoreCue;

        if (!world.sourceSummary.empty()) {
            prompt += " | World Context: " + world.sourceSummary;
        }
        if (!customDetail.empty()) {
            prompt += " | Custom Director Detail (Priority): " + customDetail;
        }

        plan.compiledPrompt = prompt;
        return plan;
    }
};

} // namespace ZinoKino

