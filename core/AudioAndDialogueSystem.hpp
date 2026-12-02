#pragma once
#include <string>
#include <vector>

namespace ZinoKino {

enum class AudioChannel {
    Dialogue,       // حوارات الشخصيات الأساسية والثانوية
    CityAmbience,   // ضجيج المدينة، الأرياف، المحلات، الورش
    ActionFoley,    // أصوات الحركة، السيارات، الخطوات، التصادم
    CinematicScore  // موسيقى التوتر والأكشن الخلفية
};

enum class VoiceEmotion {
    Calm,
    Tense,
    Angry,
    Comedic,
    Whisper
};

struct DialogueLine {
    std::string speakerId;
    int speakerAgeInScene = 14;
    VoiceEmotion emotion = VoiceEmotion::Calm;
    std::string text;
    std::string voiceProfileTag; // نبرة مستقلة مناسبة للعمر والشخصية
    double startTimeSec = 0.0;
    double durationSec = 2.5;
};

struct AmbientSoundCue {
    std::string cueId;
    AudioChannel channel;
    std::string description; // مثال: مكنسة صباحية، زحام لوس سانتوس، صفارة بعيدة
    double volume = 0.6;     // من 0.0 إلى 1.0
    bool loop = true;
};

class InteractiveAudioDirector {
public:
    void addDialogue(const DialogueLine& line) {
        dialogues_.push_back(line);
    }

    void addAmbientCue(const AmbientSoundCue& cue) {
        ambients_.push_back(cue);
    }

    // يخفض صوت الخلفية تلقائياً أثناء وجود حوار مثل أفلام الأكشن
    double effectiveAmbientVolume(double currentTimeSec, double baseVolume) const {
        for (const auto& d : dialogues_) {
            if (currentTimeSec >= d.startTimeSec &&
                currentTimeSec <= (d.startTimeSec + d.durationSec)) {
                return baseVolume * 0.35;
            }
        }
        return baseVolume;
    }

    const std::vector<DialogueLine>& dialogues() const { return dialogues_; }
    const std::vector<AmbientSoundCue>& ambients() const { return ambients_; }

private:
    std::vector<DialogueLine> dialogues_;
    std::vector<AmbientSoundCue> ambients_;
};

} // namespace ZinoKino
