#include "core/GameLoreRegistry.hpp"
#include "core/PhysicsWorld.hpp"
#include "core/AudioAndDialogueSystem.hpp"
#include "core/OpenWorldDirector.hpp"

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <initializer_list>
#include <utility>

namespace ZinoKino {

struct SceneIntent {
    std::string mood = "Calm";
    int crimeLevel = 0;
    int targetYear = 1984;
    bool hasExplicitYear = false;
    bool ruralMode = false;
    bool actionMode = false;
    bool ridingTogether = false;
    bool duoFocus = false;
    double speedFactor = 1.0;
    int hourOfDay = 8;
    std::string cityName = "Los Santos";
    std::string zoneType = "City / Grove";
    std::string weather = "Clear";
    double roadGrip = 1.0;
    double weatherAmbBoost = 0.0;
    std::string cue = "Calm scene setup";
};

struct InteriorState {
    std::string decorStyle;
    std::string lightingCue;
    std::string cameraCue;
};

InteriorState resolveInteriorByMood(const std::string& mood, bool actionMode, int hourOfDay) {
    if (actionMode || mood == "Tense") {
        return {
            "Closed blinds, tactical table layout, tense shadows",
            (hourOfDay >= 18 || hourOfDay < 6) ? "Low-key moody amber & neon rim" : "Harsh daylight contrast & shadow cuts",
            "Handheld tracking & tense close-up"
        };
    }
    if (mood == "Upscale") {
        return {
            "Classic 80s lounge furniture, warm wood & hi-fi stereo",
            "Rich golden-hour film glow",
            "Smooth dolly pan"
        };
    }
    return {
        "Warm lived-in home furnishings, open curtains, clean layout",
        (hourOfDay >= 18 || hourOfDay < 6) ? "Warm lamp interior glow" : "Natural daylight interior fill",
        "Medium two-shot & wide establishing"
    };
}

std::string buildNewsBulletin(const std::string& cityName, const std::string& weather, int crimeLevel, bool ruralMode) {
    if (crimeLevel >= 5) {
        return "WCTR FLASH: Military lockdown alerts reported across " + cityName;
    }
    if (crimeLevel >= 4) {
        return "WCTR NEWS: Tactical strike units mobilized in " + cityName;
    }
    if (crimeLevel >= 2 || ruralMode) {
        return ruralMode
            ? "WCTR ROADWATCH: High-speed activity reported along countryside routes near " + cityName
            : "WCTR STREET REPORT: Active pursuit units tracking movement in " + cityName;
    }
    if (weather == "Rain") {
        return "WCTR WEATHER: Wet pavement and slick roads across " + cityName;
    }
    if (weather == "CoastalFog") {
        return "WCTR WEATHER: Coastal fog rolling over " + cityName;
    }
    return "WCTR WIRE: Quiet day across " + cityName + " with steady local street activity";
}

std::string voiceProfileForSpeaker(const std::string& speakerId, const std::string& mood) {
    if (speakerId == "char_cj_84") {
        return (mood == "Tense")
            ? "CJ Voice [Gritty alert mid-low, brisk cadence, street-sharp]"
            : "CJ Voice [Warm grounded mid-low, natural measured cadence]";
    }
    if (speakerId == "char_sweet_84") {
        return (mood == "Tense")
            ? "Sweet Voice [Commanding raspy tenor, urgent protective drive]"
            : "Sweet Voice [Assertive big-brother tenor, steady rhythm]";
    }
    if (speakerId == "char_smoke_84") {
        return (mood == "Tense")
            ? "Smoke Voice [Deep smooth baritone, calm calculated edge]"
            : "Smoke Voice [Deep warm baritone, laid-back philosophical tone]";
    }
    if (speakerId == "char_ryder_84") {
        return (mood == "Tense")
            ? "Ryder Voice [High-energy edgy voice, fast restless delivery]"
            : "Ryder Voice [Cocky streetwise edge, quick punchy phrasing]";
    }
    return "Ensemble Voice [Balanced 80s cinematic tone]";
}

SceneIntent parseTextToScene(const std::string& rawPrompt, int defaultYear) {
    std::string text = rawPrompt;
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    SceneIntent intent;
    intent.targetYear = defaultYear;

    auto hasAny = [&](std::initializer_list<std::string> keys) {
        for (const auto& k : keys) {
            if (text.find(k) != std::string::npos) {
                return true;
            }
        }
        return false;
    };

    for (int y = 1984; y <= 1992; ++y) {
        if (text.find(std::to_string(y)) != std::string::npos) {
            intent.targetYear = y;
            intent.hasExplicitYear = true;
            break;
        }
    }

    if (hasAny({"rural", "countryside", "offroad", "forest", "mountain", "ريف", "قرية"})) {
        intent.ruralMode = true;
        intent.cityName = "San Andreas Countryside";
        intent.zoneType = "Rural / Offroad";
    } else if (hasAny({"san fierro", "fierro", "سان فييرو"})) {
        intent.ruralMode = false;
        intent.cityName = "San Fierro";
        intent.zoneType = "City / Coastal";
    } else if (hasAny({"las venturas", "venturas", "لاس فينتوراس"})) {
        intent.ruralMode = false;
        intent.cityName = "Las Venturas";
        intent.zoneType = "City / Desert Strip";
    } else {
        intent.ruralMode = false;
        intent.cityName = "Los Santos";
        intent.zoneType = "City / Grove";
    }

    if (hasAny({"military", "army", "lockdown", "عسكري", "جيش"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 5;
        intent.actionMode = true;
        intent.ridingTogether = true;
        intent.speedFactor = 1.8;
        intent.cue = "High-stakes military containment";
    } else if (hasAny({"swat", "fbi", "raid", "ambush", "مداهمة", "كمين"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 4;
        intent.actionMode = true;
        intent.ridingTogether = true;
        intent.speedFactor = 1.6;
        intent.cue = "Tactical strike sequence";
    } else if (hasAny({"pursuit", "chase", "siren", "مطاردة", "ملاحقة"})) {
        intent.mood = "Tense";
        intent.crimeLevel = intent.ruralMode ? 3 : 2;
        intent.actionMode = true;
        intent.ridingTogether = true;
        intent.speedFactor = intent.ruralMode ? 1.45 : 1.35;
        intent.cue = intent.ruralMode ? "Open-road rural chase" : "Urban street pursuit";
    } else if (hasAny({"drive", "cruise", "highway", "car", "قيادة", "سيارة"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.ridingTogether = true;
        intent.speedFactor = 1.25;
        intent.cue = "Classic road cruise";
    } else {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.ridingTogether = false;
        intent.speedFactor = 1.0;
        intent.cue = "On-foot character dialogue";
    }

    if (hasAny({"duo", "together", "معا", "سوا"})) {
        intent.duoFocus = true;
    }

    if (hasAny({"morning", "dawn", "صباح", "فجر"})) {
        intent.hourOfDay = 8;
    } else if (hasAny({"sunset", "evening", "غروب", "مساء"})) {
        intent.hourOfDay = 18;
    } else if (hasAny({"night", "midnight", "ليل", "فجر"})) {
        intent.hourOfDay = 23;
    }

    if (hasAny({"rain", "storm", "مطر", "عاصفة"})) {
        intent.weather = "Rain";
        intent.roadGrip = 0.72;
        intent.weatherAmbBoost = 0.25;
    } else if (hasAny({"fog", "mist", "ضباب"})) {
        intent.weather = "CoastalFog";
        intent.roadGrip = 0.88;
        intent.weatherAmbBoost = 0.10;
    } else {
        intent.weather = "Clear";
        intent.roadGrip = 1.0;
        intent.weatherAmbBoost = 0.0;
    }

    return intent;
}

} // namespace ZinoKino
int main() {
    using namespace ZinoKino;

    auto era = GameLoreRegistry::defaultEra();
    auto beats = GameLoreRegistry::coreBeats();
    auto vehicles = GameLoreRegistry::sampleVehicles();

    const int defaultFilmStartYear = 1985;

    WorldContext ctx;
    ctx.year = defaultFilmStartYear;
    ctx.hourOfDay = 8;
    ctx.city = CityZone::LosSantos;
    ctx.district = DistrictType::SuburbanGrove;
    ctx.crimeLevel = 0;
    ctx.policeActive = false;

    size_t beatIdx = 0;
    double vehicleBoostVelX = 0.0;
    double ambientBoost = 0.0;
    double currentRoadGrip = 1.0;
    bool roofSignActive = false;
    bool ruralModeActive = false;
    bool ridingTogetherActive = false;
    bool duoSceneActive = false;
    std::string activeMood = "Calm";
    std::string activeCityName = "Los Santos";
    std::string activeZoneType = "City / Grove";
    std::string activeUnit = "None";
    std::string activeUnitVehicle = "None";
    std::string currentWeather = "Clear";
    std::string sceneCue = "Calm scene setup";

    double carPosX = 4.0;
    double carBaseVelX = 7.5;
    double cjPosX = 0.0;
    double sweetPosX = 1.6;
    const double walkVelX = 1.3;

    std::vector<std::string> scriptSequence = {
        "بداية هادئة في الحي عام 1985 مع حوار أخوي بين CJ وسويت",
        "جولة سيارة كلاسيكية مع مراقبة الشارع والحي وحركة الناس",
        "موقف حركي على الطريق أو الريف ضمن أجواء الثمانينات وبداية التسعينات"
    };

    std::string activeScript = scriptSequence[0];

    PhysicsWorld world(-9.8);

    SimObject cjActor{
        "char_cj_84",
        "CJ (1984-85)",
        ActorType::Character,
        {cjPosX, 0.0, 0.0},
        {walkVelX, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        85.0,
        0.5,
        true
    };

    SimObject sweetActor{
        "char_sweet_84",
        "Sweet (1984-85)",
        ActorType::Character,
        {sweetPosX, 0.0, 0.0},
        {walkVelX, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        88.0,
        0.5,
        true
    };

    SimObject greenwoodCar{
        "veh_greenwood_84",
        "Greenwood Classic",
        ActorType::Vehicle,
        {carPosX, 0.0, 0.0},
        {carBaseVelX, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        1650.0,
        0.9,
        false
    };

    world.addObject(cjActor);
    world.addObject(sweetActor);
    world.addObject(greenwoodCar);

    auto applyScriptCut = [&](const std::string& rawPrompt, size_t nextBeatIdx) {
        activeScript = rawPrompt;
        beatIdx = nextBeatIdx % beats.size();

        SceneIntent intent = parseTextToScene(rawPrompt, ctx.year);
        if (intent.hasExplicitYear) {
            ctx.year = std::max(1985, std::min(1992, intent.targetYear));
        }

        ctx.hourOfDay = intent.hourOfDay;
        activeMood = intent.mood;
        activeCityName = intent.cityName;
        activeZoneType = intent.zoneType;
        currentWeather = intent.weather;
        currentRoadGrip = intent.roadGrip;
        ruralModeActive = intent.ruralMode;
        ridingTogetherActive = intent.ridingTogether;
        duoSceneActive = intent.duoFocus;
        ambientBoost = intent.weatherAmbBoost;
        sceneCue = intent.cue;

        ctx.crimeLevel = intent.crimeLevel;
        ctx.policeActive = (ctx.crimeLevel >= 2);

        if (ctx.crimeLevel >= 5) {
            activeUnit = "Military / Army";
            activeUnitVehicle = "Barracks / Rhino";
            roofSignActive = true;
            vehicleBoostVelX = 11.0;
        } else if (ctx.crimeLevel == 4) {
            activeUnit = "SWAT / FBI";
            activeUnitVehicle = "Enforcer / Rancher";
            roofSignActive = true;
            vehicleBoostVelX = 9.5;
        } else if (ctx.crimeLevel >= 2) {
            activeUnit = "LSPD Patrol";
            activeUnitVehicle = "Police Cruiser";
            roofSignActive = true;
            vehicleBoostVelX = 7.0;
        } else {
            activeUnit = "None";
            activeUnitVehicle = "None";
            roofSignActive = false;
            vehicleBoostVelX = 0.0;
        }

        (void)roofSignActive;
        (void)duoSceneActive;
        (void)vehicles;
    };

        auto printActiveDialogueAndVoices = [&](VoiceEmotion emo, const std::string& moodLabel, size_t beatIdx) {
        if (beatIdx >= beats.size()) {
            return;
        }
        const auto& activeBeat = beats[beatIdx];
        std::cout << "  * Beat [" << activeBeat.id << "] | Mood: " << moodLabel
                  << " | Speaker: " << voiceProfileForSpeaker("CJ", moodLabel)
                  << " | Emotion: " << (emo == VoiceEmotion::Tense ? "Tense" : "Calm") << "\n";
        std::cout << "    * Line: [Era 1985-1992 active scene dialogue]\n";
    };
    SceneIntent initialIntent = parseTextToScene(scriptSequence[0], defaultFilmStartYear);
    ctx.year = std::max(1985, std::min(1992, initialIntent.targetYear));
    ctx.hourOfDay = initialIntent.hourOfDay;
    activeMood = initialIntent.mood;
    activeCityName = initialIntent.cityName;
    activeZoneType = initialIntent.zoneType;
    currentWeather = initialIntent.weather;
    currentRoadGrip = initialIntent.roadGrip;
    ruralModeActive = initialIntent.ruralMode;
    ridingTogetherActive = initialIntent.ridingTogether;
    duoSceneActive = initialIntent.duoFocus;
    ambientBoost = initialIntent.weatherAmbBoost;
    sceneCue = initialIntent.cue;

    InteriorState startInterior = resolveInteriorByMood(activeMood, initialIntent.actionMode, ctx.hourOfDay);

    std::cout << "--- ZINO-KinoZhan-Realis Multi-Beat Story Director ---\n";
    std::cout << "Film Start Era: 1985-1992 (Active Year: " << ctx.year << ")\n";
    std::cout << "  | Era Range: " << era.startYear << " - " << era.endYear << "\n";
    std::cout << "  | Max Rare Story Cars: " << era.maxRareStoryCars << "\n";
    std::cout << "  | Initial Safehouse/Mood: " << startInterior.decorStyle
              << " | Light: " << startInterior.lightingCue
              << " | Cam: " << startInterior.cameraCue << "\n";
    std::cout << "  | Initial News: " << buildNewsBulletin(activeCityName, currentWeather, ctx.crimeLevel, ruralModeActive) << "\n";

    const double dt = 1.0 / 60.0;
    for (int stepIdx = 0; stepIdx < 180; ++stepIdx) {
        if (stepIdx > 0) {
            world.step(dt);
            if (ridingTogetherActive) {
                double activeCarVel = (carBaseVelX * currentRoadGrip) + vehicleBoostVelX;
                carPosX += activeCarVel * dt;
                cjPosX = carPosX;
                sweetPosX = carPosX;
            } else {
                cjPosX += walkVelX * dt;
                sweetPosX = cjPosX + 1.6;
            }
        }

        if (stepIdx == 60) {
            applyScriptCut(scriptSequence[1], 1);
        } else if (stepIdx == 120) {
            applyScriptCut(scriptSequence[2], 2);
        }

        if (stepIdx % 60 == 0) {
            double t = stepIdx / 60.0;
                    double baseAmb = 0.7;
            double activeAmb = (baseAmb + ambientBoost > 1.0) ? 1.0 : (baseAmb + ambientBoost);
            VoiceEmotion emo = ctx.policeActive ? VoiceEmotion::Tense : VoiceEmotion::Calm;

            double activeCarVel = ridingTogetherActive ? ((carBaseVelX * currentRoadGrip) + vehicleBoostVelX) : 0.0;
            double activeCharVel = ridingTogetherActive ? activeCarVel : walkVelX;

            std::cout << "[Time: " << static_cast<int>(t) << "s | Year: " << ctx.year
                      << " | Location: " << activeCityName << " (" << activeZoneType << ")"
                      << " | Hour: " << ctx.hourOfDay << ":00"
                      << " | Weather: " << currentWeather
                      << " | Mood: " << activeMood
                      << " | AmbVol: " << std::fixed << std::setprecision(2) << activeAmb << "]\n";
            std::cout << "    * Script: \"" << activeScript << "\" -> Cue: " << sceneCue << "\n";
            std::cout << "    * Choreography: " << (ridingTogetherActive ? "CJ & Sweet Riding Inside Greenwood" : "CJ & Sweet Walking Together") << "\n";
            std::cout << "    * Unit Response: " << activeUnit << " (" << activeUnitVehicle << ")\n";
            printActiveDialogueAndVoices(emo, activeMood, 0);
            std::cout << "    * - CJ (1984-85) | PosX: " << std::fixed << std::setprecision(2) << cjPosX
                      << " m | VelX: " << activeCharVel << " m/s "
                      << (ridingTogetherActive ? "[In Car]" : "[Walking]") << "\n";
            std::cout << "    * - Sweet (1984-85) | PosX: " << std::fixed << std::setprecision(2) << sweetPosX
                      << " m | VelX: " << activeCharVel << " m/s "
                      << (ridingTogetherActive ? "[In Car]" : "[Walking]") << "\n";
            std::cout << "    * - Greenwood Classic | PosX: " << std::fixed << std::setprecision(2) << carPosX
                      << " m | VelX: " << activeCarVel << " m/s "
                      << (ridingTogetherActive ? "[Moving]" : "[Parked]") << "\n";
        }
    }

    double finalCarVel = ridingTogetherActive ? ((carBaseVelX * currentRoadGrip) + vehicleBoostVelX) : 0.0;
    double finalCharVel = ridingTogetherActive ? finalCarVel : walkVelX;

    std::cout << "\n--- Simulation Summary ---\n";
    std::cout << "  | Final Year: " << ctx.year << "\n";
    std::cout << "  | Final Location: " << activeCityName << " [" << activeZoneType << "]\n";
    std::cout << "  | Final Mood: " << activeMood << "\n";
    std::cout << "  | Final Weather: " << currentWeather << "\n";
    std::cout << "  | Final Crime: " << ctx.crimeLevel << "\n";
    std::cout << "  | Final News: " << buildNewsBulletin(activeCityName, currentWeather, ctx.crimeLevel, ruralModeActive) << "\n";
    std::cout << "  | - CJ (1984-85) -> Final PosX: " << std::fixed << std::setprecision(2) << cjPosX
              << " | Final VelX: " << finalCharVel << "\n";
    std::cout << "  | - Sweet (1984-85) -> Final PosX: " << std::fixed << std::setprecision(2) << sweetPosX
              << " | Final VelX: " << finalCharVel << "\n";
    std::cout << "  | - Greenwood Classic -> Final PosX: " << std::fixed << std::setprecision(2) << carPosX
              << " | Final VelX: " << finalCarVel << "\n";

    std::cout << "\n--- Open-World Cinematic Director & Full Story ---\n";
    std::vector<std::string> directorPrompts = {
        "خلي رايدر يمل ويتأفف جنب السيارة في 1985 مع تطاير ورق وجرايد وموسيقى",
        "نهاية السباق مع كاتالينا وتسليم ورقة الملكية ومفتاح مرآب سان فييرو وميدالية بشعار المكان في 1992",
        "دخول محل ملابس مع أنيميشن التغيير وجمع الملابس والمحاسبة بإيقاع أسرع شحطة وموسيقى فيلم أكشن",
        "ميناء وعمال يحملون الشاحنات بالبضائع عام 1992 مع كاميرا أكشن وموسيقى"
    };

    for (const auto& cmd : directorPrompts) {
        auto scene = OpenWorldDirector::directFreeformScene(cmd, ctx.year);
        std::cout << "  * Prompt: " << cmd << "\n";
        std::cout << "    Locale & Cam: " << scene.locationName << " | " << scene.cameraRig << "\n";
        std::cout << "    Micro-Beat: " << scene.atomicMicroBeat << "\n";
        std::cout << "    Music: " << scene.musicCue << "\n";
        std::cout << "    Vehicle: " << scene.vehicleMatchSummary << "\n";
        std::cout << "    Story: " << scene.fullNarrativeStory << "\n";
    }

    return 0;
}
