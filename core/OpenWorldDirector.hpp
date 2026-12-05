#pragma once

#include "WorldTypes.hpp"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace ZinoKino {

struct DirectedScenePlan {
    std::string sourceTitle;
    EnvironmentCategory environment = EnvironmentCategory::GenericWorld;
    std::string eraOrMoodTag;
    std::string sceneTitle;
    std::string sceneObjective;
    std::string cameraRig;
    std::string physicsAndMotionNote;
    std::string audioAndScoreCue;
    std::string customDetailApplied;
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

    static DirectedScenePlan directScene(
        const LinkedWorldData& world,
        const std::string& sceneIdea,
        const std::string& customDetail = "",
        double intensityLevel = 0.65
    ) {
        const double clampedIntensity = std::max(0.0, std::min(1.0, intensityLevel));
        const std::string combinedLower = toLowerCopy(
            sceneIdea + " " + customDetail + " " + world.sourceSummary
        );

        DirectedScenePlan plan;
        plan.sourceTitle = world.sourceTitle.empty() ? "Linked Game World" : world.sourceTitle;
        plan.environment = inferEnvironment(combinedLower, world.environment);
        plan.eraOrMoodTag = world.eraOrMoodTag.empty() ? "Cinematic Dynamic World" : world.eraOrMoodTag;
        plan.customDetailApplied = customDetail;

        const bool highAction = clampedIntensity >= 0.65 || containsAny(combinedLower, {
            "مطاردة", "ملاحقة", "سباق", "أكشن", "انفجار", "اصطدام", "سرعة",
            "chase", "pursuit", "race", "action", "impact", "speed"
        });

        plan.sceneTitle = sceneIdea.empty()
            ? ("مشهد سينمائي في عالم " + plan.sourceTitle)
            : sceneIdea;

        plan.sceneObjective = "بناء تسلسل فيديو سينمائي متماسك في بيئة (" + plan.sourceTitle +
            ") مع الحفاظ على ثبات العناصر والهوية البصرية للشخصيات والمركبات والأدوات.";

        if (highAction) {
            plan.cameraRig = "كاميرا تتبع ديناميكية منخفضة/متوسطة بزوايا حادة ولقطات قريبة على نقاط الاحتكاك والحركة";
            plan.physicsAndMotionNote = "فيزياء حركة عالية الاتزان: كتلة واضحة، قصور ذاتي، تباطؤ وانعطاف واقعي، وتفاعل تصادم محسوب دون قفزات عشوائية";
            plan.audioAndScoreCue = "موسيقى أكشن سينمائية متصاعدة + أصوات محرك/حركة فورية مع خفض تلقائي للخلفية وقت الحوار";
        } else {
            plan.cameraRig = "كاميرا سينمائية متزنة بحركة انسيابية وإطارات عميقة تبرز تفاصيل المكان والشخصيات";
            plan.physicsAndMotionNote = "فيزياء هادئة ومتماسكة: حركة طبيعية، جاذبية مستقرة، وارتكاز واضح للأجسام على الأرض";
            plan.audioAndScoreCue = "أجواء بيئية واقعية وموسيقى تصويرية ناعمة تخدم إيقاع المشهد";
        }

        // تجميع أمر توليد متكامل وجاهز لأدوات الذكاء الاصطناعي المتقدمة
        std::string prompt = "Cinematic video scene for [" + plan.sourceTitle + "]";
        if (!plan.eraOrMoodTag.empty()) {
            prompt += " | Mood/Era: " + plan.eraOrMoodTag;
        }
        prompt += " | Action/Objective: " + plan.sceneTitle;
        prompt += " | Camera: " + plan.cameraRig;
        prompt += " | Physics & Consistency: " + plan.physicsAndMotionNote;
        prompt += " | Audio: " + plan.audioAndScoreCue;

        if (!world.sourceSummary.empty()) {
            prompt += " | World Context: " + world.sourceSummary;
        }
        if (!customDetail.empty()) {
            prompt += " | Custom User Detail: " + customDetail;
        }

        plan.compiledPrompt = prompt;
        return plan;
    }
};

} // namespace ZinoKino
