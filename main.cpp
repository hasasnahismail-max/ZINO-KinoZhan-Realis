#include "core/GameLoreRegistry.hpp"
#include "core/PhysicsWorld.hpp"
#include "core/AudioAndDialogueSystem.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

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

    // 0) Flexible year extraction (1984-1995), default 1984-1985 era
    for (int y = 1984; y <= 1995; ++y) {
        if (text.find(std::to_string(y)) != std::string::npos) {
            intent.targetYear = y;
            intent.hasExplicitYear = true;
            break;
        }
    }

    // 1) City vs Rural zone detection
    if (hasAny({"rural", "countryside", "offroad", "forest", "mountain", "ريف", "غابة", "جبل", "برية"})) {
        intent.ruralMode = true;
        intent.cityName = "San Andreas Countryside";
        intent.zoneType = "Rural / Offroad";
    } else if (hasAny({"san fierro", "fierro", "سان فييرو", "فييرو"})) {
        intent.ruralMode = false;
        intent.cityName = "San Fierro";
        intent.zoneType = "City / Coastal";
    } else if (hasAny({"las venturas", "venturas", "لاس فينتوراس", "فينتوراس"})) {
        intent.ruralMode = false;
        intent.cityName = "Las Venturas";
        intent.zoneType = "City / Desert Strip";
    } else if (hasAny({"los santos", "grove", "city", "block", "لوس سانتوس", "الحي", "المدينة"})) {
        intent.ruralMode = false;
        intent.cityName = "Los Santos";
        intent.zoneType = "City / Grove";
    }

    // 2) Action, pursuit & driving choreography cues
    if (hasAny({"military", "army", "lockdown", "جيش", "عسكري"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 5;
        intent.actionMode = true;
        intent.ridingTogether = true;
        intent.speedFactor = 1.8;
        intent.cue = "High-stakes military containment";
    } else if (hasAny({"swat", "fbi", "raid", "ambush", "صوات", "اقتحام", "كمين"})) {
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
        intent.cue = intent.ruralMode ? "Open-road rural chase" : "Urban pursuit escalation";
    } else if (hasAny({"drive", "cruise", "highway", "car", "قيادة", "جولة", "سيارة", "ركوب"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.ridingTogether = true;
        intent.speedFactor = 1.25;
        intent.cue = "Classic road cruise";
    } else if (hasAny({"talk", "dialogue", "walk", "حوار", "كلام", "مشي"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.ridingTogether = false;
        intent.speedFactor = 1.0;
        intent.cue = "On-foot character dialogue";
    }

    // 3) Duo / multi-character cue
    if (hasAny({"sweet", "brother", "duo", "together", "سويت", "أخ", "معاً", "الشخصيات", "حوار"})) {
        intent.duoFocus = true;
    }

    // 4) Time of day (hourOfDay)
    if (hasAny({"morning", "dawn", "صباح", "فجر"})) {
        intent.hourOfDay = 8;
    } else if (hasAny({"sunset", "evening", "غروب", "مساء"})) {
        intent.hourOfDay = 18;
    } else if (hasAny({"night", "midnight", "ليل", "ظلام"})) {
        intent.hourOfDay = 23;
    }

    // 5) Authentic 1980s-1990s San Andreas weather
    if (hasAny({"rain", "storm", "مطر", "عاصفة"})) {
        intent.weather = "Rain";
        intent.roadGrip = 0.72;
        intent.weatherAmbBoost = 0.25;
    } else if (hasAny({"fog", "mist", "ضباب"})) {
        intent.weather = "CoastalFog";
        intent.roadGrip = 0.88;
        intent.weatherAmbBoost = 0.10;
    } else if (hasAny({"rare snow", "cold snap", "ثلج نادر", "موجة برد"})) {
        intent.weather = "RareColdSnap";
        intent.roadGrip = 0.65;
        intent.weatherAmbBoost = 0.15;
    } else {
        intent.weather = "Clear";
        intent.roadGrip = 1.0;
        intent.weatherAmbBoost = 0.0;
    }

    return intent;
}

int main() {
    using namespace ZinoKino;

    auto era = GameLoreRegistry::defaultEra();
    auto beats = GameLoreRegistry::coreBeats();
    auto vehicles = GameLoreRegistry::sampleVehicles();

    const int defaultFilmStartYear = 1984;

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
    std::string activeCityName = "Los Santos";
    std::string activeZoneType = "City / Grove";
    std::string activeUnit = "None";
    std::string activeUnitVehicle = "None";
    std::string currentWeather = "Clear";
    std::string sceneCue = "Calm scene setup";

    // Track logical positions for coordinated duo + vehicle choreography
    double carPosX = 4.0;
    double carBaseVelX = 7.5;
    double cjPosX = 0.0;
    double sweetPosX = 1.6;
    const double walkVelX = 1.3;

    std::vector<std::string> scriptSequence = {
        "حوار صباحي هادئ بين CJ وسويت أثناء المشي في الحي في لوس سانتوس عام 1984.",
        "جولة قيادة بسيارة كلاسيكية معاً في سان فييرو وسط ضباب ساحلي عند الغروب.",
        "مطاردة سريعة في الريف ليلاً تحت المطر مع جيب وجمس عام 1985."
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
        55.0,
        0.5,
        true
    };

    SimObject sweetActor{
        "char_sweet_84",
        "Sweet (1984-85)",
        ActorType::Character,
        {sweetPosX, 0.0, 1.2},
        {walkVelX, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        62.0,
        0.5,
        true
    };

    SimObject classicSedan{
        "veh_greenwood_84",
        "Greenwood Classic (1984-85)",
        ActorType::Vehicle,
        {carPosX, 0.0, 2.5},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        1450.0,
        1.4,
        true
    };

    world.addObject(cjActor);
    world.addObject(sweetActor);
    world.addObject(classicSedan);

    InteractiveAudioDirector audio;
    audio.addAmbientCue({"amb_grove_84", AudioChannel::CityAmbience, "Grove Street 1984-85 morning sweep & traffic", 0.7, true});
    audio.addDialogue({"char_cj_84", 14, VoiceEmotion::Calm, "Early days on the block in '84-keeping things steady.", "cj_84_calm", 0.0, 3.0});
    audio.addDialogue({"char_sweet_84", 14, VoiceEmotion::Calm, "Stick together, Carl. Family and the block come first.", "sweet_84_calm", 0.5, 3.0});
    audio.addDialogue({"char_cj_84", 14, VoiceEmotion::Tense, "Hold tight-units are closing in on the road!", "cj_84_tense", 1.0, 2.5});
    audio.addDialogue({"char_sweet_84", 14, VoiceEmotion::Tense, "Keep the wheel steady and lose them in the backroads!", "sweet_84_tense", 1.2, 2.5});

    auto printActiveDialogue = [&](VoiceEmotion targetEmotion, bool duoOnly) {
        size_t count = 0;
        std::cout << "  * Active Dialogue (" << (targetEmotion == VoiceEmotion::Tense ? "Tense" : "Calm")
                  << " | Cast: " << (duoOnly ? "CJ + Sweet" : "Lead Cast") << "):\n";
        for (const auto& d : audio.dialogues()) {
            if (d.emotion == targetEmotion) {
                ++count;
                std::cout << "      - Speaker: " << d.speakerId << "\n";
            }
        }
        std::cout << "      Matching Lines: " << count << "\n";
    };

    auto resolveUnitAndVehicle = [&](int crime, int year, DistrictType district, bool rural, bool& outRoofSign) -> std::pair<std::string, std::string> {
        outRoofSign = false;
        if (crime <= 0) {
            return {"Standby", "None"};
        }
        int cycle = ((year - 1984) / 3) * 3 + 1984;
        std::string cycleTag = std::to_string(cycle) + "-" + std::to_string(cycle + 2);

        if (crime >= 5) {
            return {"Military (Rules of Engagement)", "Armored Convoy [" + cycleTag + "]"};
        }
        if (crime == 4) {
            return {"SWAT / FBI Taskforce", "Tactical Interceptor [" + cycleTag + "]"};
        }
        if (rural) {
            return {"Rural / Bike Unit", "2-Door Jeep-GMC / Pursuit Bike [" + cycleTag + "]"};
        }
        if (district == DistrictType::SuburbanGrove) {
            outRoofSign = (crime >= 2);
            return {"Civil Patrol (Roof Sign Pursuit)", "Patrol Cruiser [" + cycleTag + "]"};
        }
        if (crime == 2) {
            return {"Highway / Caprice Unit", "Caprice Pursuit [" + cycleTag + "]"};
        }
        return {"Rural / Bike Unit", "2-Door Jeep-GMC / Pursuit Bike [" + cycleTag + "]"};
    };

    auto applyScriptCut = [&](const std::string& prompt, size_t targetBeat) {
        activeScript = prompt;
        SceneIntent parsed = parseTextToScene(activeScript, defaultFilmStartYear);

        if (beats.size() > targetBeat) {
            beatIdx = targetBeat;
            ctx.city = beats[beatIdx].city;
            ctx.district = beats[beatIdx].district;
        }
        if (parsed.ruralMode) {
            ctx.district = DistrictType::IndustrialPort; // Rural / out-of-city zone marker
        } else if (parsed.cityName == "San Fierro") {
            ctx.city = CityZone::SanFierro;
        } else if (parsed.cityName == "Las Venturas") {
            ctx.city = CityZone::LasVenturas;
        } else {
            ctx.city = CityZone::LosSantos;
            ctx.district = DistrictType::SuburbanGrove;
        }

        ctx.year = parsed.targetYear;
        ctx.hourOfDay = parsed.hourOfDay;
        activeCityName = parsed.cityName;
        activeZoneType = parsed.zoneType;
        currentWeather = parsed.weather;
        currentRoadGrip = parsed.roadGrip;
        ruralModeActive = parsed.ruralMode;
        ridingTogetherActive = parsed.ridingTogether;
        duoSceneActive = parsed.duoFocus;
        ctx.crimeLevel = parsed.crimeLevel;
        ctx.policeActive = parsed.actionMode && (ctx.crimeLevel >= 2);
        sceneCue = parsed.cue;

        double actionAmbBoost = parsed.actionMode ? 0.2 : 0.0;
        ambientBoost = actionAmbBoost + parsed.weatherAmbBoost;

        if (parsed.actionMode) {
            double rawBoost = 2.5 + (ctx.crimeLevel * 1.0);
            vehicleBoostVelX = rawBoost * currentRoadGrip;
            auto resolved = resolveUnitAndVehicle(ctx.crimeLevel, ctx.year, ctx.district, ruralModeActive, roofSignActive);
            activeUnit = resolved.first;
            activeUnitVehicle = resolved.second;
        } else {
            roofSignActive = false;
            activeUnit = "None";
            activeUnitVehicle = "None";
            double baseCruiseBoost = (parsed.speedFactor > 1.0) ? 2.0 : 0.0;
            vehicleBoostVelX = baseCruiseBoost * currentRoadGrip;
        }

        // Sync actor-vehicle boarding when riding together
        if (ridingTogetherActive) {
            cjPosX = carPosX;
            sweetPosX = carPosX;
        } else {
            // Parked car beside sidewalk while characters walk side by side
            carPosX = cjPosX + 4.0;
            sweetPosX = cjPosX + 1.6;
        }

        std::cout << ">>> SCENE CUT: \"" << activeScript << "\"\n";
        std::cout << "    Cue: " << sceneCue
                  << " | Year: " << ctx.year
                  << " | Location: " << activeCityName << " [" << activeZoneType << "]"
                  << " | Hour: " << ctx.hourOfDay << ":00"
                  << " | Weather: " << currentWeather
                  << " | Grip: " << std::fixed << std::setprecision(2) << currentRoadGrip
                  << " | Choreography: " << (ridingTogetherActive ? "In-Vehicle Together" : "Walking Side-by-Side") << "\n";
    };

    SceneIntent initialIntent = parseTextToScene(activeScript, defaultFilmStartYear);
    ctx.year = initialIntent.targetYear;
    ctx.hourOfDay = initialIntent.hourOfDay;
    activeCityName = initialIntent.cityName;
    activeZoneType = initialIntent.zoneType;
    currentWeather = initialIntent.weather;
    currentRoadGrip = initialIntent.roadGrip;
    ruralModeActive = initialIntent.ruralMode;
    ridingTogetherActive = initialIntent.ridingTogether;
    duoSceneActive = initialIntent.duoFocus;
    ambientBoost = initialIntent.weatherAmbBoost;
    sceneCue = initialIntent.cue;

    std::cout << "=== ZINO-KinoZhan-Realis Multi-Beat Story Director ===\n";
    std::cout << "Film Start Era: 1984-1985 (Active Year: " << ctx.year << ")"
              << " | Era Range: " << era.startYear << " - " << era.endYear
              << " | Max Rare Story Cars: " << era.maxRareStoryCars << "\n";
    std::cout << "Beats: " << beats.size()
              << " | Vehicles: " << vehicles.size()
              << " | Dialogues: " << audio.dialogues().size() << "\n\n";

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
            double baseAmb = audio.effectiveAmbientVolume(t, 0.7);
            double activeAmb = (baseAmb + ambientBoost > 1.0) ? 1.0 : (baseAmb + ambientBoost);
            VoiceEmotion emo = ctx.policeActive ? VoiceEmotion::Tense : VoiceEmotion::Calm;

            double activeCarVel = ridingTogetherActive ? ((carBaseVelX * currentRoadGrip) + vehicleBoostVelX) : 0.0;
            double activeCharVel = ridingTogetherActive ? activeCarVel : walkVelX;

            std::cout << "[Time: " << static_cast<int>(t) << "s | Year: " << ctx.year
                      << " | Location: " << activeCityName << " (" << activeZoneType << ")"
                      << " | Hour: " << ctx.hourOfDay << ":00"
                      << " | Weather: " << currentWeather
                      << " | Crime: " << ctx.crimeLevel
                      << " | Police: " << (ctx.policeActive ? "ON" : "OFF")
                      << " | AmbVol: " << std::fixed << std::setprecision(2)
                      << activeAmb << "]\n";
            std::cout << "  * Script: \"" << activeScript << "\" -> Cue: " << sceneCue << "\n";
            std::cout << "  * Choreography: " << (ridingTogetherActive ? "CJ & Sweet Riding Inside Greenwood" : "CJ & Sweet Walking Together (Car Parked)") << "\n";
            std::cout << "  * Unit Response: " << activeUnit << " (" << activeUnitVehicle << ")\n";
            printActiveDialogue(emo, duoSceneActive);
            std::cout << "  - CJ (1984-85) | PosX: " << cjPosX << " m | VelX: " << activeCharVel << " m/s"
                      << (ridingTogetherActive ? " [In Car]" : " [Walking]") << "\n";
            std::cout << "  - Sweet (1984-85) | PosX: " << sweetPosX << " m | VelX: " << activeCharVel << " m/s"
                      << (ridingTogetherActive ? " [In Car]" : " [Walking]") << "\n";
            std::cout << "  - Greenwood Classic | PosX: " << carPosX << " m | VelX: " << activeCarVel << " m/s"
                      << (ridingTogetherActive ? " [Moving]" : " [Parked]") << "\n";
        }
    }

    double finalCarVel = ridingTogetherActive ? ((carBaseVelX * currentRoadGrip) + vehicleBoostVelX) : 0.0;
    double finalCharVel = ridingTogetherActive ? finalCarVel : walkVelX;

    std::cout << "\n=== Simulation Summary ===\n";
    std::cout << "Final Year: " << ctx.year
              << " | Final Location: " << activeCityName << " [" << activeZoneType << "]"
              << " | Final Hour: " << ctx.hourOfDay << ":00"
              << " | Final Weather: " << currentWeather
              << " | Final Crime: " << ctx.crimeLevel
              << " | Police: " << (ctx.policeActive ? "ON" : "OFF") << "\n";
    std::cout << "Final Cue: " << sceneCue << " | Final Unit: " << activeUnit
              << " | Vehicle: " << activeUnitVehicle << "\n";
    std::cout << "  - CJ (1984-85) -> Final PosX: " << std::fixed << std::setprecision(2) << cjPosX
              << " | Final VelX: " << finalCharVel << "\n";
    std::cout << "  - Sweet (1984-85) -> Final PosX: " << std::fixed << std::setprecision(2) << sweetPosX
              << " | Final VelX: " << finalCharVel << "\n";
    std::cout << "  - Greenwood Classic -> Final PosX: " << std::fixed << std::setprecision(2) << carPosX
              << " | Final VelX: " << finalCarVel << "\n";

    return 0;
}
