#pragma once

#include <algorithm>
#include <string>
#include <vector>

namespace ZinoKino {

// قنوات الصوت في المشهد السينمائي
enum class AudioChannel {
    Dialogue,       // حوار الشخصيات أو التعليق الصوتي
    WorldAmbience,  // أجواء البيئة والمكان والشارع أو الميدان
    ActionFoley,    // أصوات الحركة والاصطدام والمعدات والمركبات
    CinematicScore  // الموسيقى التصويرية وإيقاع المشهد
};

// نبرة الأداء الصوتي للمشهد
enum class VoiceEmotion {
    Calm,
    Tense,
    Angry,
    Comedic,
    Whisper
};

struct DialogueLine {
    std::string speakerId;
    int speakerAge = 25;
    VoiceEmotion emotion = VoiceEmotion::Calm;
    std::string text;
    std::string voiceProfileTag;
    double startTimeSec = 0.0;
    double durationSec = 2.5;
};

struct AmbientSoundCue {
    std::string cueId;
    AudioChannel channel = AudioChannel::WorldAmbience;
    std::string description;
    double volume = 0.6; // من 0.0 إلى 1.0
    bool loop = true;
};

class InteractiveAudioDirector {
public:
    void clear() {
        dialogues_.clear();
        ambients_.clear();
    }

    void addDialogue(const DialogueLine& line) {
        dialogues_.push_back(line);
    }

    void addAmbientCue(const AmbientSoundCue& cue) {
        ambients_.push_back(cue);
    }

    // خفض صوت الخلفية تلقائياً أثناء وجود حوار نشط لوضوح الصوت السينمائي
    double effectiveAmbientVolume(double currentTimeSec, double baseVolume) const {
        const double clampedBase = std::max(0.0, std::min(1.0, baseVolume));
        for (const auto& d : dialogues_) {
            if (currentTimeSec >= d.startTimeSec &&
                currentTimeSec <= (d.startTimeSec + d.durationSec)) {
                return clampedBase * 0.35;
            }
        }
        return clampedBase;
    }

    const std::vector<DialogueLine>& dialogues() const {
        return dialogues_;
    }

    const std::vector<AmbientSoundCue>& ambients() const {
        return ambients_;
    }

private:
    std::vector<DialogueLine> dialogues_;
    std::vector<AmbientSoundCue> ambients_;
};

} // namespace ZinoKino
