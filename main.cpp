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
    double speedFactor = 1.0;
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
    } else if (hasAny({"drive", "cruise", "highway", "sunset", "قيادة", "جولة", "سيارة", "غروب"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.speedFactor = 1.25;
        intent.cue = "Classic road cruise";
    } else if (hasAny({"talk", "dialogue", "walk", "morning", "حوار", "كلام", "مشي", "صباح"})) {
        intent.mood = "Calm";
        intent.crimeLevel = 0;
        intent.actionMode = false;
        intent.speedFactor = 1.0;
        intent.cue = "Character & dialogue moment";
    }

    return intent;
}

int main() {
    using namespace ZinoKino;

    auto era = GameLoreRegistry::defaultEra();
    auto beats = GameLoreRegistry::coreBeats();
    auto vehicles = GameLoreRegistry::sampleVehicles();

    WorldContext ctx;
    ctx.year = era.startYear;
    ctx.hourOfDay = 8;
    ctx.city = CityZone::LosSantos;
    ctx.district = DistrictType::SuburbanGrove;
    ctx.crimeLevel = 0;
    ctx.policeActive = false;

    size_t beatIdx = 0;
    double vehicleBoostVelX = 0.0;
    double ambientBoost = 0.0;
    bool roofSignActive = false;
    bool ruralModeActive = false;
    std::string activeUnit = "None";
    std::string activeUnitVehicle = "None";
    std::string sceneCue = "Calm scene setup";

    std::vector<std::string> scriptSequence = {
        "Morning walk and quiet talk on the block.",
        "Sudden pursuit on the avenue with sirens blaring.",
        "Heat cools down into a classic car cruise at sunset."
    };
    std::string activeScript = scriptSequence[0];

    PhysicsWorld world(-9.8);

    SimObject youngCj{
        "char_cj_1984",
        "Young CJ (1984)",
        ActorType::Character,
        {0.0, 0.0, 0.0},
        {1.3, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        55.0,
        0.5,
        true
    };

    SimObject classicSedan{
        "veh_greenwood_1986",
        "Greenwood Classic (1986)",
        ActorType::Vehicle,
        {-12.0, 0.0, 3.0},
        {7.5, 0.0, 0.0},
        {0.5, 0.0, 0.0},
        1450.0,
        1.4,
        true
    };

    world.addObject(youngCj);
    world.addObject(classicSedan);

    InteractiveAudioDirector audio;
    audio.addAmbientCue({"amb_grove_84", AudioChannel::CityAmbience, "Grove Street 1984 morning sweep & traffic", 0.7, true});
    audio.addDialogue({"char_cj_1984", 14, VoiceEmotion::Calm, "Morning on the block-let's see what's moving.", "cj_young_calm", 0.0, 3.0});
    audio.addDialogue({"char_cj_1984", 14, VoiceEmotion::Tense, "Hold up-heat is picking up on the street.", "cj_young_tense", 1.0, 2.5});

    auto countByEmotion = [&](VoiceEmotion targetEmotion) -> size_t {
        size_t count = 0;
        for (const auto& d : audio.dialogues()) {
            if (d.emotion == targetEmotion) {
                ++count;
            }
        }
        return count;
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
            ctx.year = beats[beatIdx].year;
            ctx.city = beats[beatIdx].city;
            ctx.district = beats[beatIdx].district;
        }
        ruralModeActive = parsed.ruralMode;
        ctx.crimeLevel = parsed.crimeLevel;
        ctx.policeActive = parsed.actionMode && (ctx.crimeLevel >= 2);
        sceneCue = parsed.cue;

        if (parsed.actionMode) {
            vehicleBoostVelX = 2.5 + (ctx.crimeLevel * 1.0);
            ambientBoost = 0.2;
            auto resolved = resolveUnitAndVehicle(ctx.crimeLevel, ctx.year, ctx.district, ruralModeActive, roofSignActive);
            activeUnit = resolved.first;
            activeUnitVehicle = resolved.second;
        } else {
            roofSignActive = false;
            activeUnit = "None";
            activeUnitVehicle = "None";
            vehicleBoostVelX = (parsed.speedFactor > 1.0) ? 2.0 : 0.0;
            ambientBoost = 0.0;
        }

        std::cout << ">>> SCENE CUT: \"" << activeScript << "\"\n";
        std::cout << "    Cue: " << sceneCue
                  << " | Mood: " << parsed.mood
                  << " | ActionMode: " << (parsed.actionMode ? "YES" : "NO")
                  << " | SpeedBoost: +" << vehicleBoostVelX << " m/s\n";
    };

    SceneIntent initialIntent = parseTextToScene(activeScript);
    sceneCue = initialIntent.cue;

    std::cout << "=== ZINO-KinoZhan-Realis Multi-Beat Story Director ===\n";
    std::cout << "Era Range: " << era.startYear << " - " << era.endYear
              << " | Max Rare Story Cars: " << era.maxRareStoryCars << "\n";
    std::cout << "Beats: " << beats.size()
              << " | Vehicles: " << vehicles.size()
              << " | Dialogues: " << audio.dialogues().size() << "\n";
    if (!beats.empty()) {
        std::cout << "Active Beat: " << beats[beatIdx].title
                  << " (" << beats[beatIdx].year << ")\n";
    }
    std::cout << "\n";

    const double dt = 1.0 / 60.0;
    for (int stepIdx = 0; stepIdx < 180; ++stepIdx) {
        if (stepIdx > 0) {
            world.step(dt);
        }

        if (stepIdx == 60) {
            applyScriptCut(scriptSequence[1], 2);
        } else if (stepIdx == 120) {
            applyScriptCut(scriptSequence[2], 0);
        }

        if (stepIdx % 60 == 0) {
            double t = stepIdx / 60.0;
            double baseAmb = audio.effectiveAmbientVolume(t, 0.7);
            double activeAmb = (baseAmb + ambientBoost > 1.0) ? 1.0 : (baseAmb + ambientBoost);
            VoiceEmotion emo = ctx.policeActive ? VoiceEmotion::Tense : VoiceEmotion::Calm;
            std::cout << "[Time: " << static_cast<int>(t) << "s | Year: " << ctx.year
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
            std::cout << "  * Voice Mood: " << (ctx.policeActive ? "Tense" : "Calm")
                      << " | Matching Lines: " << countByEmotion(emo) << "\n";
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
