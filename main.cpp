#include "core/GameLoreRegistry.hpp"
#include "core/PhysicsWorld.hpp"
#include "core/AudioAndDialogueSystem.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cctype>

struct SceneIntent {
    int crimeLevel = 1;
    bool overrideDistrict = false;
    ZinoKino::DistrictType district = ZinoKino::DistrictType::SuburbanGrove;
    std::string cue = "Calm patrol sweep";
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
        intent.crimeLevel = 5;
        intent.cue = "Military containment protocol";
    } else if (hasAny({"swat", "fbi", "raid", "ambush", "صوات", "اقتحام", "كمين"})) {
        intent.crimeLevel = 4;
        intent.cue = "Tactical SWAT/FBI strike";
    } else if (hasAny({"rural", "countryside", "offroad", "ريف", "جيب", "جمس"})) {
        intent.crimeLevel = 3;
        intent.overrideDistrict = true;
        intent.district = ZinoKino::DistrictType::RuralCountryside;
        intent.cue = "Rural off-road pursuit";
    } else if (hasAny({"pursuit", "chase", "highway", "siren", "مطاردة", "ملاحقة", "سريع"})) {
        intent.crimeLevel = 2;
        intent.cue = "High-tension pursuit escalation";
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
    ctx.crimeLevel = 1;
    ctx.policeActive = false;

    size_t beatIdx = 0;
    double vehicleBoostVelX = 0.0;
    double ambientBoost = 0.0;
    bool roofSignActive = false;
    std::string activeUnit = "None";
    std::string activeUnitVehicle = "None";
    std::string sceneCue = "Calm patrol sweep";
    std::string activeScript = "Routine morning drive through the block.";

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

    auto resolveUnitAndVehicle = [&](int crime, int year, DistrictType district, bool& outRoofSign) -> std::pair<std::string, std::string> {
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
        if (district == DistrictType::SuburbanGrove) {
            outRoofSign = (crime >= 2);
            return {"Civil Patrol (Roof Sign Pursuit)", "Patrol Cruiser [" + cycleTag + "]"};
        }
        if (crime == 2) {
            return {"Highway / Caprice Unit", "Caprice Pursuit [" + cycleTag + "]"};
        }
        return {"Rural / Bike Unit", "2-Door Jeep-GMC / Pursuit Bike [" + cycleTag + "]"};
    };

    std::cout << "=== ZINO-KinoZhan-Realis Text-to-Action Director ===\n";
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
    for (int stepIdx = 0; stepIdx < 120; ++stepIdx) {
        if (stepIdx > 0) {
            world.step(dt);
        }

        if (stepIdx == 60) {
            activeScript = "Sudden police pursuit on the block with sirens blaring.";
            SceneIntent parsed = parseTextToScene(activeScript);

            if (beats.size() > 2) {
                beatIdx = 2;
                ctx.year = beats[beatIdx].year;
                ctx.city = beats[beatIdx].city;
                ctx.district = beats[beatIdx].district;
            }
            if (parsed.overrideDistrict) {
                ctx.district = parsed.district;
            }
            ctx.crimeLevel = parsed.crimeLevel;
            ctx.policeActive = (ctx.crimeLevel >= 2);
            sceneCue = parsed.cue;

            if (ctx.policeActive) {
                vehicleBoostVelX = 2.5 + (ctx.crimeLevel * 1.0);
                ambientBoost = 0.2;
                auto resolved = resolveUnitAndVehicle(ctx.crimeLevel, ctx.year, ctx.district, roofSignActive);
                activeUnit = resolved.first;
                activeUnitVehicle = resolved.second;
            }
            std::cout << ">>> TEXT-TO-ACTION CUT: \"" << activeScript << "\"\n";
            std::cout << "    Cue: " << sceneCue
                      << " | Unit: " << activeUnit
                      << " | Vehicle: " << activeUnitVehicle
                      << " | RoofSign: " << (roofSignActive ? "DEPLOYED" : "HIDDEN")
                      << " | Speed Surge: +" << vehicleBoostVelX << " m/s!\n";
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
