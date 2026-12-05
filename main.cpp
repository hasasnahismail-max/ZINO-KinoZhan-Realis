#include "core/AudioAndDialogueSystem.hpp"
#include "core/GameLoreRegistry.hpp"
#include "core/OpenWorldDirector.hpp"
#include "core/PhysicsWorld.hpp"
#include "core/WorldTypes.hpp"

#include <iostream>
#include <string>

int main() {
    using namespace ZinoKino;

    GameBridgeRegistry registry("ZINO-BRIDGE-V1");

    // نموذج أولي لربط عالم لعبة عبر الرمز (قابل للاستبدال بأي ملف/محتوى لعبة)
    LinkedWorldData world;
    world.bridgeToken = "ZINO-BRIDGE-V1";
    world.sourceTitle = "External Game World";
    world.sourceSummary = "بيئة متكاملة قابلة للربط المباشر مع المشاهد والفيزياء والتفاصيل الخاصة.";
    world.environment = EnvironmentCategory::UrbanStreet;
    world.eraOrMoodTag = "High-Precision Cinematic World";
    world.tags = {"cinema", "physics", "bridge"};
    world.checksum = GameBridgeRegistry::computeChecksum(GameBridgeRegistry::serializeForCheck(world));

    BridgeCheckResult linkStatus = registry.linkGameWorld(world);
    std::cout << "[Bridge] " << linkStatus.message << "\n";
    if (!linkStatus.ok) {
        return 1;
    }

    // محاكاة فيزيائية أولية متزنة
    PhysicsWorld physics(-9.81);
    SimObject hero;
    hero.id = "actor_01";
    hero.label = "Lead Actor";
    hero.kind = EntityKind::Character;
    hero.pos = {0.0, 0.0, 0.0};
    hero.vel = {2.5, 0.0, 1.2};
    hero.massKg = 75.0;
    hero.radiusMeters = 0.6;
    physics.addObject(hero);
    physics.step(0.5);

    // نظام الصوت والحوار
    InteractiveAudioDirector audio;
    audio.addAmbientCue({
        "amb_01",
        AudioChannel::WorldAmbience,
        "أجواء بيئية واقعية وموسيقى متزنة",
        0.55,
        true
    });
    audio.addDialogue({
        "actor_01",
        26,
        VoiceEmotion::Tense,
        "الوضع جاهز، نبدأ التنفيذ بدقة.",
        "lead_voice",
        1.0,
        2.5
    });

    // توليد المشهد عبر المخرج السينمائي
    DirectedScenePlan plan = OpenWorldDirector::directScene(
        registry.activeWorld(),
        "مشهد افتتاحي عالي الدقة والثبات",
        "",
        0.75,
        1
    );

    std::cout << "[Scene] " << plan.sceneTitle << "\n";
    std::cout << "[Physics Objects] " << physics.objects().size() << "\n";
    std::cout << "[Ambient Vol @ 2.0s] " << audio.effectiveAmbientVolume(2.0, 0.55) << "\n";
    std::cout << "[Compiled Prompt] " << plan.compiledPrompt << "\n";

    return 0;
}
