#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>

namespace ZinoKino {

struct VehicleEraEntry {
    std::string gameName;
    std::string realWorldCounterpart;
    int introducedYear;
    int maxSupportedYear;
    std::string category;
    std::string eraEvolutionNote;
};

struct CharacterPersonaCard {
    std::string id;
    std::string displayName;
    std::string coreIdentity;
    std::string defaultTrait;
    std::string calmVoice;
    std::string tenseVoice;
    std::string boredOrFunnyNote;
};

struct StoryEraArc {
    int startYear;
    int endYear;
    std::string arcTitle;
    std::string worldAndPowerShift;
    std::string defaultMusicTrack;
};

struct OpenWorldSceneReport {
    int year = 1985;
    std::string storyArcTitle;
    std::string locationName;
    std::string subLocaleDetail;
    std::string cameraRig;
    std::string musicCue;
    std::string streetAtmosphere;
    std::string characterActionSummary;
    std::string vehicleMatchSummary;
    std::string fullNarrativeStory;
};

class OpenWorldDirector {
public:
    static std::vector<VehicleEraEntry> vehicleCatalog() {
        return {
            {
                "Greenwood",
                "1985 Chevrolet Monte Carlo / Chrysler Fifth Avenue",
                1984, 1992,
                "Classic Sedan",
                "صندوقي كلاسيكي أصيل مستمر منذ منتصف الثمانينات؛ يظل شغالاً على الطرق حتى 1992."
            },
            {
                "Admiral",
                "1985-1988 Mercedes-Benz W123 / W126",
                1985, 1992,
                "Executive / Luxury Sedan",
                "مرسيدس كلاسيكية فخمة بتصميم صلب من منتصف الثمانينات وتستمر كسيارة محترمة أو مستعملة حتى 1992."
            },
            {
                "Sentinel",
                "1986-1989 BMW 5-Series (E28) / 7-Series (E32)",
                1986, 1992,
                "Sports & Executive Sedan",
                "بي إم دبليو رياضية حادة الخطوط في منتصف الثمانينات وتستمر مع تطور الفخامة والسرعة حتى 1992."
            },
            {
                "Premier",
                "1985-1990 Chevrolet Caprice Classic",
                1985, 1992,
                "Full-Size Sedan / Cruiser",
                "شفروليه كابرس كلاسيك أمريكية عريضة؛ حاضرة بقوة في الشوارع والدوريات وتبقى عاملة حتى 1992."
            },
            {
                "Blista Compact",
                "1985-1988 Honda CRX (1st/2nd Gen)",
                1985, 1992,
                "Compact Hatchback",
                "هوندا مدمجة خفيفة وسريعة المناورة من الثمانينات، تبقى مستعملة ونشيطة في المدن حتى 1992."
            },
            {
                "Previon",
                "1986-1991 Honda Prelude",
                1986, 1992,
                "Sport Coupe",
                "كوبيه هوندا رياضية بخطوط الثمانينات وبداية التسعينات دون تجاوز 1992."
            },
            {
                "Emperor",
                "1986-1990 Toyota Cressida / Camry",
                1986, 1992,
                "Reliable Sedan",
                "سيدان يابانية عملية وموثوقة من أواسط إلى أواخر الثمانينات وتستمر في الخدمة حتى 1992."
            },
            {
                "Taxi / Cabbie",
                "1985-1991 Chevrolet Caprice Taxi / Checker Marathon",
                1985, 1992,
                "Taxi & Depot Fleet",
                "أسطول التاكسي والمواقف والمرآب؛ سيارات قديمة وصامدة تعمل في الشوارع والمحطات حتى 1992."
            },
            {
                "Linerunner / Mule / Forklift",
                "1985-1990 Mack / Ford Cargo Trucks & Port Forklifts",
                1985, 1992,
                "Port & Cargo Heavy Fleet",
                "شاحنات نقل ورافعات شوكية في الميناء لتحميل وتفريغ البضائع والصناديق؛ مستمرة حتى 1992."
            },
            {
                "Sultan / Elegy-Era Classic",
                "1989-1992 Early 90s Sports & Street Tuning",
                1989, 1992,
                "Late-Era Street Performance",
                "تطور أواخر المرحلة المسموحة (1989–1992) فقط؛ يمنع أي سيارة من منتصف أو أواخر التسعينات."
            }
        };
    }

    static std::vector<CharacterPersonaCard> characterRoster() {
        return {
            {
                "cj",
                "Carl Johnson (CJ)",
                "بطل القصة الرئيسي؛ نشأ في غروف ستريت، عاد من ليبرتي سيتي عام 1992 ليواجه العصابات وC.R.A.S.H. ويبني نفوذه.",
                "حذر، ذكي شارع، عملي، وقادر على التحول من هدوء إلى حسم في الأكشن",
                "CJ [هادئ، متزن، نبرة شارع واضحة وواقعية]",
                "CJ [متوتر وحازم، إيقاع سريع، جاهز للرد في الأكشن]",
                "CJ [تعليق ساخر خفيف أو نظرة مراقبة صامتة]"
            },
            {
                "sweet",
                "Sean 'Sweet' Johnson",
                "الشقيق الأكبر وحارس الحي؛ متمسك بهيبة غروف ورافض للمخدرات مهما كلف الثمن.",
                "عصبي، حماسي، صارم تجاه الحي والعائلة، سريع الانفعال",
                "Sweet [حماسي وقائد حي، نبرة أخ أكبر حازمة]",
                "Sweet [عصبي ومنفعل، صوت جهوري مشحون بالغضب والاندفاع]",
                "Sweet [تأفف حاد وعتاب مباشر على التراخي]"
            },
            {
                "smoke",
                "Melvin 'Big Smoke' Harris",
                "صديق الطفولة ذو الحضور والحديث الطويل؛ يتحدث بدهاء وثقة ويخفي تحالفاته الخفية.",
                "فكاهي، داهية، واسع الكلام، يحب الطعام والظهور بمظهر الحكيم",
                "Smoke [عميق ودافئ، فكاهي وبطيء الإيقاع بثقة عالية]",
                "Smoke [ثقيل وهادئ ظاهرياً لكن بنبرة ماكرة ومشدودة]",
                "Smoke [نكتة جانبية أو تعليق فلسفي ساخر أثناء الأكل أو الانتظار]"
            },
            {
                "ryder",
                "Lance 'Ryder' Wilson",
                "صديق الطفولة المندفع؛ سريع الغضب، يحب الفوضى والجرأة ويملّ بسرعة من الانتظار.",
                "فوضوي، عصبي، ساخر، قليل الصبر وسريع الملل",
                "Ryder [ساخر ومشاغب، إيقاع سريع ومستفز بروح الشارع]",
                "Ryder [منفعل وعصبي، صراخ أو جمل قصيرة حادة ومندفعة]",
                "Ryder [ملل واضح: يتأفف، يركل حصاة أو يعبث بشيء من قلة الصبر]"
            },
            {
                "cesar",
                "Cesar Vialpando",
                "صديق كيندال وزعيم فاريوس لوس أزتيكاس؛ حليف وفيّ ومراقب ذكي للتحالفات المشبوهة.",
                "وفّي، هادئ الملاحظة، جريء في المواقف الحرجة",
                "Cesar [هادئ وموثوق، نبرة رصينة ومنضبطة]",
                "Cesar [حذر ومستعد للمواجهة، تركيز عالٍ]"
            },
            {
                "truth",
                "The Truth",
                "شخصية غريبة الأطوار في الريف؛ يتحدث بأفكار غامضة ونظريات عن العالم والزلازل والأنظمة.",
                "غريب الأطوار، غامض، فكاهي بعفوية غير متوقعة",
                "The Truth [حالم وغريب الأطوار، نبرة هيبي متأملة]",
                "The Truth [مرتبك ومندفع بنظريات غريبة وسط الفوضى]"
            },
            {
                "tenpenny",
                "Officer Frank Tenpenny",
                "قائد وحدة C.R.A.S.H. الفاسدة؛ متلاعب، قاسٍ، يفرض نفوذه بالابتزاز والضغط.",
                "متسلط، بارد الأعصاب، ساخر ومهدد",
                "Tenpenny [بارد ومتعجرف، نبرة آمرة بطيئة ومستفزة]",
                "Tenpenny [حاد وقاسٍ، ضغط نفسي وتهديد مباشر]"
            }
        };
    }

    static StoryEraArc resolveEraArc(int year) {
        int clamped = std::max(1984, std::min(1992, year));
        if (clamped <= 1986) {
            return {
                1984, 1986,
                "جذور غروف وبداية تسلل الكراك (1984-1986)",
                "عائلة غروف تحاول صون هيبتها أمام البالاس وتينبيني، والكراك يبدأ بالتسلل بينما تبقى معالم المدن والعمارات ثابتة.",
                "Radio Los Santos - 80s Street & West Coast Groove"
            };
        }
        if (clamped <= 1991) {
            return {
                1987, 1991,
                "فاجعة براين وسنوات ليبرتي سيتي والتحولات الخفية (1987-1991)",
                "وفاة براين جونسون عام 1987 ورحيل CJ إلى ليبرتي سيتي للعمل مع جوي ليون، بينما يتصاعد نفوذ المخدرات والخيانة في الخفاء.",
                "Playback FM / Bounce FM - Late 80s Urban & Funk"
            };
        }
        return {
            1992, 1992,
            "عودة 1992، الريف وسان فييرو وفنتوراس، واشتعال الشغب (1992)",
            "مقتل بيفرلي، ابتزاز تينبيني، نفي أنجل باين، مرآب سان فييرو مع وو زي مو و(لوكو سينديكيت)، صحراء وفنتوراس مع تورينو، ثم اشتعال الشغب وسقوط تينبيني في غروف.",
            "K-DST / Master Sounds - 1992 Action & High-Stakes Score"
        };
    }

    static VehicleEraEntry identifyVehicleFromCamera(const std::string& cameraDescription, int year) {
        std::string q = toLower(cameraDescription);
        int clampedYear = std::max(1985, std::min(1992, year));
        auto catalog = vehicleCatalog();

        auto pickByKeys = [&](std::initializer_list<std::string> keys, size_t fallbackIdx) {
            for (const auto& k : keys) {
                if (q.find(k) != std::string::npos) {
                    return catalog[fallbackIdx];
                }
            }
            return VehicleEraEntry{};
        };

        if (auto v = pickByKeys({"مرسيدس", "mercedes", "w123", "w126", "فخمة", "ألماني"}, 1); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"بي ام", "بي إم", "bmw", "e28", "e32"}, 2); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"كابرس", "caprice", "شرطة", "دورية", "premier"}, 3); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"هوندا", "honda", "crx", "هاتشباك"}, 4); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"prelude", "كوبيه", "رياضية"}, 5); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"تويوتا", "toyota", "cressida", "camry"}, 6); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"تاكسي", "taxi", "cabbie", "موقف تاكسي", "مرآب"}, 7); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }
        if (auto v = pickByKeys({"شاحنة", "تريلا", "مينا", "ميناء", "بضائع", "رافعة", "truck", "port", "forklift"}, 8); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }

        VehicleEraEntry base = catalog[0];
        base.eraEvolutionNote += " | تقدير تلقائي حسب الحقبة 1985-1992.";
        return base;
    }

    static OpenWorldSceneReport directFreeformScene(const std::string& rawPrompt, int year = 1985) {
        int resolvedYear = extractYearOrDefault(rawPrompt, std::max(1985, std::min(1992, year)));
        StoryEraArc arc = resolveEraArc(resolvedYear);
        std::string lower = toLower(rawPrompt);

        OpenWorldSceneReport report;
        report.year = resolvedYear;
        report.storyArcTitle = arc.arcTitle;
        report.musicCue = arc.defaultMusicTrack;

        bool isPort = containsAny(lower, {"مينا", "ميناء", "شاحن", "بضائع", "حاوي", "رافعة", "port", "dock", "cargo", "truck"});
        bool isSupermarket = containsAny(lower, {"سوبر ماركت", "سوبرماركت", "بقالة", "متجر", "كاشير", "supermarket", "store"});
        bool isTaxiDepot = containsAny(lower, {"تاكسي", "موقف تاكسي", "مرآب", "كراج", "garage", "taxi"});
        bool isRichOrQuiet = containsAny(lower, {"أغنياء", "اغنياء", "فخم", "هادئ", "هادئة", "راقية", "rich", "quiet", "upscale"});
        bool isRural = containsAny(lower, {"ريف", "أنجل باين", "صحراء", "غابة", "جبل", "rural", "countryside", "desert"});

        if (isPort) {
            report.locationName = "San Fierro / Los Santos Port";
            report.subLocaleDetail = "أرصفة الميناء وعمال يحملون الشاحنات بالبضائع والصناديق والرافعات شغالة بحركة حية 100%";
            report.cameraRig = "كاميرا أكشن سينمائية بانورامية + تتبع سريع بين الشاحنات والرافعات والعمال";
            report.musicCue = "Action Dock & Tension Score (إيقاع أكشن أمريكي صاخب)";
        } else if (isSupermarket) {
            report.locationName = "Urban Supermarket Interior";
            report.subLocaleDetail = "كاميرا تصور داخل سوبر ماركت: ممرات السلع، الكاشير، إعلانات 1985-1992، وحركة الزبائن";
            report.cameraRig = "كاميرا داخلية منخفضة/متوسطة تتبع الممرات والكاشير والمدخل";
            report.musicCue = "Classic 80s Store & Street Funk";
        } else if (isTaxiDepot) {
            report.locationName = "Taxi Stand & Garage Lot";
            report.subLocaleDetail = "كاميرا تصور مرآب ومواقف التاكسي: سيارات أجرة تصطف وتتحرك وسائقون يتبادلون الحديث";
            report.cameraRig = "كاميرا مراقبة/سينمائية ترصد اصطفاف التاكسي وحركة المرآب";
            report.musicCue = "Late Night City Cruise & Soul Groove";
        } else if (isRural) {
            report.locationName = "San Andreas Countryside / Angel Pine & Desert";
            report.subLocaleDetail = "طرق ريفية وصحراوية مفتوحة، أثر الزلازل في ذاكرة الولاية، وشخصيات الريف والصحراء";
            report.cameraRig = "كاميرا واسعة على الطرق الريفية مع لقطات تتبع منخفضة";
            report.musicCue = "K-DST Desert & Country-Rock Action";
        } else if (isRichOrQuiet) {
            report.locationName = "Quiet / Upscale District";
            report.subLocaleDetail = "حي هادئ أو راقٍ بإيقاع أبطأ وإضاءة نظيفة ولافتات حقبة 1985-1992 دون تقييد نوع السيارة";
            report.cameraRig = "كاميرا انسيابية بطيئة تتبع خطوات الشخصيات والشارع";
            report.musicCue = "Smooth 80s Soul / Ambient Evening";
        } else {
            report.locationName = "Los Santos Streets (Grove & Surrounding Blocks)";
            report.subLocaleDetail = "حركة مدينة حية، لافتات وإعلانات 1985-1992، تطاير ورق وجرايد مع حركة الهواء، ونبض الشارع";
            report.cameraRig = "كاميرا سينمائية بأسلوب أفلام الأكشن الأمريكية الكلاسيكية";
            report.musicCue = arc.defaultMusicTrack;
        }

        report.streetAtmosphere =
            "لافتات وإعلانات حقبة 1985-1992 + تطاير ورق وجرايد على الإسفلت + حركة مركبات قديمة مستمرة دون تجاوز 1992.";

        VehicleEraEntry vMatch = identifyVehicleFromCamera(rawPrompt, resolvedYear);
        report.vehicleMatchSummary =
            vMatch.gameName + " <-> " + vMatch.realWorldCounterpart + " (" + vMatch.eraEvolutionNote + ")";

        report.characterActionSummary = buildCharacterActionFromPrompt(rawPrompt, lower);

        std::ostringstream story;
        story << "[عام " << report.year << " | " << report.storyArcTitle << "] "
              << "في " << report.locationName << " (" << report.subLocaleDetail << ")، "
              << "تعمل الكاميرا بأسلوب (" << report.cameraRig << ") على إيقاع (" << report.musicCue << "). "
              << "في المشهد: " << report.characterActionSummary << " "
              << "ومع المركبة (" << report.vehicleMatchSummary << ") تستمر حركة العالم بواقعية أفلام الأكشن دون كسر سياق القصة.";

        report.fullNarrativeStory = story.str();
        return report;
    }

private:
    static std::string toLower(const std::string& input) {
        std::string out = input;
        std::transform(out.begin(), out.end(), out.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return out;
    }

    static bool containsAny(const std::string& text, std::initializer_list<std::string> keys) {
        for (const auto& k : keys) {
            if (text.find(k) != std::string::npos) {
                return true;
            }
        }
        return false;
    }

    static int extractYearOrDefault(const std::string& text, int fallback) {
        for (int y = 1984; y <= 1992; ++y) {
            if (text.find(std::to_string(y)) != std::string::npos) {
                return y;
            }
        }
        return fallback;
    }

    static std::string buildCharacterActionFromPrompt(const std::string& rawPrompt, const std::string& lower) {
        auto roster = characterRoster();
        std::vector<CharacterPersonaCard> matched;

        for (const auto& c : roster) {
            if (c.id == "cj" && containsAny(lower, {"cj", "كارل", "carl"})) matched.push_back(c);
            else if (c.id == "sweet" && containsAny(lower, {"sweet", "سويت", "شون"})) matched.push_back(c);
            else if (c.id == "smoke" && containsAny(lower, {"smoke", "سموك", "ملفين"})) matched.push_back(c);
            else if (c.id == "ryder" && containsAny(lower, {"ryder", "رايدر", "لانس"})) matched.push_back(c);
            else if (c.id == "cesar" && containsAny(lower, {"cesar", "سيزار"})) matched.push_back(c);
            else if (c.id == "truth" && containsAny(lower, {"truth", "تروث"})) matched.push_back(c);
            else if (c.id == "tenpenny" && containsAny(lower, {"tenpenny", "تينبيني", "شرطي"})) matched.push_back(c);
        }

        if (matched.empty()) {
            matched.push_back(roster[0]); // CJ محور القصة عند عدم ذكر شخصية محددة
        }

        bool isBored = containsAny(lower, {"يمل", "ملل", "زهق", "يتأفف", "bored"});
        bool isAngry = containsAny(lower, {"يعصب", "عصبي", "غاضب", "يصرخ", "angry", "mad"});
        bool isFunny = containsAny(lower, {"يمزح", "يضحك", "فكاه", "funny", "joke"});

        std::string extraAction = "تنفيذ التوجيه الحر: \"" + rawPrompt + "\"";
        if (isBored) extraAction += " [حالة ملل وتململ واضحة مع الحفاظ على طابع الشخصية]";
        if (isAngry) extraAction += " [حالة عصبية وانفعال مع الحفاظ على هوية الشخصية]";
        if (isFunny) extraAction += " [لمسة فكاهية وسخرية من روح اللعبة]";

        std::ostringstream out;
        for (size_t i = 0; i < matched.size(); ++i) {
            if (i > 0) out << " | ";
            const auto& p = matched[i];
            std::string voice = isAngry ? p.tenseVoice : (isBored || isFunny ? p.boredOrFunnyNote : p.calmVoice);
            out << p.displayName << " (" << p.defaultTrait << ") -> الصوت: " << voice;
        }
        out << " || " << extraAction;
        return out.str();
    }
};

} // namespace ZinoKino
