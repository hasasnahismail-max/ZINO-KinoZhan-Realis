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
    bool ruralMode = false;
    bool actionMode = false;
    bool duoFocus = false;
    double speedFactor = 1.0;
    int hourOfDay = 8;
    std::string weather = "Clear";
    double roadGrip = 1.0;
    double weatherAmbBoost = 0.0;
    std::string cue = "Calm scene setup";
};

SceneIntent parseTextToScene(const std::string& rawPrompt) {
    std::string text = rawPrompt;
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    SceneIntent intent;
    auto hasAny = [&](std::initializer_list<std::string> keys) {
        for (const auto& k : keys) {
            if (text.find(k) != std::string::npos) {
                return true;
            }
        }
        return false;
    };

    // 1) Action, pursuit & region cues
    if (hasAny({"military", "army", "lockdown", "جيش", "عسكري"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 5;
        intent.actionMode = true;
        intent.speedFactor = 1.8;
        intent.cue = "High-stakes military containment";
    } else if (hasAny({"swat", "fbi", "raid", "ambush", "صوات", "اقتحام", "كمين"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 4;
        intent.actionMode = true;
        intent.speedFactor = 1.6;
        intent.cue = "Tactical strike sequence";
    } else if (hasAny({"rural", "countryside", "offroad", "ريف", "جيب", "جمس"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 3;
        intent.ruralMode = true;
        intent.actionMode = true;
        intent.speedFactor = 1.45;
        intent.cue = "Open-road rural chase";
    } else if (hasAny({"pursuit", "chase", "siren", "مطاردة", "ملاحقة"})) {
        intent.mood = "Tense";
        intent.crimeLevel = 2;
        intent.actionMode = true;
        intent.speedFactor = 1.35;
        intent.cue = "Action pursuit escalation";
    } else if (hasAny({"drive", "cruise", "highway", "قيادة", "جولة", "سيارة"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.speedFactor = 1.25;
        intent.cue = "Classic road cruise";
    } else if (hasAny({"talk", "dialogue", "walk", "حوار", "كلام", "مشي"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.speedFactor = 1.0;
        intent.cue = "Character & dialogue moment";
    }

    // 2) Duo / multi-character cue
    if (hasAny({"sweet", "brother", "duo", "together", "سويت", "أخ", "معاً", "الشخصيات", "حوار"})) {
        intent.duoFocus = true;
    }

    // 3) Time of day (hourOfDay)
    if (hasAny({"morning", "dawn", "صباح", "فجر"})) {
        intent.hourOfDay = 8;
    } else if (hasAny({"sunset", "evening", "غروب", "مساء"})) {
        intent.hourOfDay = 18;
    } else if (hasAny({"night", "midnight", "ليل", "ظلام"})) {
        intent.hourOfDay = 23;
    }

    // 4) Authentic 1980s-1990s San Andreas weather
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

    const int storyStartYear = 1992;

    WorldContext ctx;
    ctx.year = storyStartYear;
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
    bool duoSceneActive = false;
    std::string activeUnit = "None";
    std::string activeUnitVehicle = "None";
    std::string currentWeather = "Clear";
    std::string sceneCue = "Calm scene setup";

    // New test sequence combining dialogue, weather, time, and escalation
    std::vector<std::string> scriptSequence = {
        "حوار صباحي هادئ بين CJ وسويت أثناء المشي في الحي عام 1992.",
        "جولة قيادة بسيارة كلاسيكية وسط ضباب ساحلي عند الغروب.",
        "كمين واقتحام SWAT ليلاً تحت المطر مع تحرك سريع."
    };
    std::string activeScript = scriptSequence[0];

    PhysicsWorld world(-9.8);

    SimObject cj1992{
        "char_cj_1992",
        "CJ (1992)",
        ActorType::Character,
        {0.0, 0.0, 0.0},
        {1.3, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        55.0,
        0.5,
        true
    };

    SimObject sweet1992{
        "char_sweet_1992",
        "Sweet (1992)",
        ActorType::Character,
        {1.8, 0.0, 1.2},
        {1.25, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        62.0,
        0.5,
        true
    };

    SimObject classicSedan{
        "veh_greenwood_1992",
        "Greenwood Classic (1992)",
        ActorType::Vehicle,
        {-12.0, 0.0, 3.0},
        {7.5, 0.0, 0.0},
        {0.5, 0.0, 0.0},
        1450.0,
        1.4,
        true
    };

    world.addObject(cj1992);
    world.addObject(sweet1992);
    world.addObject(classicSedan);

    InteractiveAudioDirector audio;
    audio.addAmbientCue({"amb_grove_92", AudioChannel::CityAmbience, "Grove Street 1992 morning sweep & traffic", 0.7, true});
    audio.addDialogue({"char_cj_1992", 14, VoiceEmotion::Calm, "Back on the block in '92-let's see how the street moves.", "cj_92_calm", 0.0, 3.0});
    audio.addDialogue({"char_sweet_1992", 14, VoiceEmotion::Calm, "Good to have you back, Carl. Keep your eyes open.", "sweet_92_calm", 0.5, 3.0});
    audio.addDialogue({"char_cj_1992", 14, VoiceEmotion::Tense, "Watch the road-heat and weather are shifting fast.", "cj_92_tense", 1.0, 2.5});
    audio.addDialogue({"char_sweet_1992", 14, VoiceEmotion::Tense, "Stay low! Tactical units are closing in on the street!", "sweet_92_tense", 1.2, 2.5});

    auto printActiveDialogue = [&](VoiceEmotion targetEmotion, bool duoOnly) {
        size_t count = 0;
        std::cout << "  * Active Dialogue (" << (targetEmotion == VoiceEmotion::Tense ? "Tense" : "Calm")
                  << " | Cast: " << (duoOnly ? "CJ + Sweet" : "Lead Cast") << "):\n";
        for (const auto& d : audio.dialogues()) {
            if (d.emotion == targetEmotion) {
                ++count;
                std::cout << "      [" << d.speakerId << "]: \"" << d.lineText << "\"\n";
            }
        }
        if (count == 0) {
            std::cout << "      (No matching lines)\n";
        }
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
        SceneIntent parsed = parseTextToScene(activeScript);

        if (beats.size() > targetBeat) {
            beatIdx = targetBeat;
            ctx.city = beats[beatIdx].city;
            ctx.district = beats[beatIdx].district;
        }
        ctx.year = storyStartYear;
        ctx.hourOfDay = parsed.hourOfDay;
        currentWeather = parsed.weather;
        currentRoadGrip = parsed.roadGrip;
        ruralModeActive = parsed.ruralMode;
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

        std::cout << ">>> SCENE CUT: \"" << activeScript << "\"\n";
        std::cout << "    Cue: " << sceneCue
                  << " | Hour: " << ctx.hourOfDay << ":00"
                  << " | Weather: " << currentWeather
                  << " | Grip: " << std::fixed << std::setprecision(2) << currentRoadGrip
                  << " | DuoFocus: " << (duoSceneActive ? "YES" : "NO")
                  << " | ActionMode: " << (parsed.actionMode ? "YES" : "NO")
                  << " | SpeedBoost: +" << vehicleBoostVelX << " m/s\n";
    };

    SceneIntent initialIntent = parseTextToScene(activeScript);
    ctx.hourOfDay = initialIntent.hourOfDay;
    currentWeather = initialIntent.weather;
    currentRoadGrip = initialIntent.roadGrip;
    duoSceneActive = initialIntent.duoFocus;
    ambientBoost = initialIntent.weatherAmbBoost;
    sceneCue = initialIntent.cue;

    std::cout << "=== ZINO-KinoZhan-Realis Multi-Beat Story Director ===\n";
    std::cout << "Story Start Year: " << ctx.year
              << " | Era Range: " << era.startYear << " - " << era.endYear
              << " | Max Rare Story Cars: " << era.maxRareStoryCars << "\n";
    std::cout << "Beats: " << beats.size()
              << " | Vehicles: " << vehicles.size()
              << " | Dialogues: " << audio.dialogues().size() << "\n";
    if (!beats.empty()) {
        std::cout << "Active Beat: " << beats[beatIdx].title
                  << " (" << ctx.year << ")\n";
    }
    std::cout << "\n";

    const double dt = 1.0 / 60.0;
    for (int stepIdx = 0; stepIdx < 180; ++stepIdx) {
        if (stepIdx > 0) {
            world.step(dt);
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
            std::cout << "[Time: " << static_cast<int>(t) << "s | Year: " << ctx.year
                      << " | Hour: " << ctx.hourOfDay << ":00"
                      << " | Weather: " << currentWeather
                      << " | Crime: " << ctx.crimeLevel
                      << " | Police: " << (ctx.policeActive ? "ON" : "OFF")
                      << " | RoofSign: " << (roofSignActive ? "ON" : "OFF")
                      << " | AmbVol: " << std::fixed << std::setprecision(2)
                      << activeAmb << "]\n";
            if (!beats.empty()) {
                std::cout << "  * Beat: " << beats[beatIdx].title << "\n";
            }
            std::cout << "  * Script: \"" << activeScript << "\" -> Cue: " << sceneCue << "\n";
            std::cout << "  * Unit Response: " << activeUnit << " (" << activeUnitVehicle << ")\n";
            printActiveDialogue(emo, duoSceneActive);
            for (const auto& obj : world.objects()) {
                double effectiveVelX = obj.vel.x + ((obj.type == ActorType::Vehicle) ? vehicleBoostVelX : 0.0);
                std::cout << "  - " << obj.label
                          << " | Pos: (" << obj.pos.x << ", " << obj.pos.y << ", " << obj.pos.z << ")"
                          << " | VelX: " << effectiveVelX << " m/s\n";
            }
        }
    }

    std::cout << "\n=== Simulation Summary ===\n";
    std::cout << "Final Year: " << ctx.year
              << " | Final Hour: " << ctx.hourOfDay << ":00"
              << " | Final Weather: " << currentWeather
              << " | Final Crime: " << ctx.crimeLevel
              << " | Police: " << (ctx.policeActive ? "ON" : "OFF")
              << " | RoofSign: " << (roofSignActive ? "ON" : "OFF") << "\n";
    std::cout << "Final Cue: " << sceneCue << " | Final Unit: " << activeUnit
              << " | Vehicle: " << activeUnitVehicle << "\n";
    if (!beats.empty()) {
        std::cout << "Final Beat: " << beats[beatIdx].title << "\n";
    }
    for (const auto& obj : world.objects()) {
        double effectiveVelX = obj.vel.x + ((obj.type == ActorType::Vehicle) ? vehicleBoostVelX : 0.0);
        std::cout << "  - " << obj.label
                  << " -> Final PosX: " << std::fixed << std::setprecision(2) << obj.pos.x
                  << " | Final VelX: " << effectiveVelX << "\n";
    }

    return 0;
}
