#include "core/GameLoreRegistry.hpp"
#include "core/PhysicsWorld.hpp"
#include "core/AudioAndDialogueSystem.hpp"
#include <iostream>
#include <iomanip>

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

    auto pickLine = [&](VoiceEmotion targetEmotion) -> std::string {
        for (const auto& d : audio.dialogues()) {
            if (d.emotion == targetEmotion) {
                return d.line;
            }
        }
        return "";
    };

    std::cout << "=== ZINO-KinoZhan-Realis Core Boot ===\n";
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
            ctx.crimeLevel = 2;
            ctx.policeActive = (ctx.crimeLevel >= 2);
            if (beats.size() > 2) {
                beatIdx = 2;
                ctx.year = beats[beatIdx].year;
                ctx.city = beats[beatIdx].city;
                ctx.district = beats[beatIdx].district;
            }
            if (ctx.policeActive) {
                vehicleBoostVelX = 4.5;
                ambientBoost = 0.2;
                roofSignActive = true;
            }
            std::cout << ">>> SCENE CUT: Pursuit triggered | Civil Patrol Roof Sign: "
                      << (roofSignActive ? "DEPLOYED" : "HIDDEN")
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
            std::string activeLine = pickLine(emo);
            if (!activeLine.empty()) {
                std::cout << "  * Dialogue (" << (ctx.policeActive ? "Tense" : "Calm") << "): \"" << activeLine << "\"\n";
            }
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
