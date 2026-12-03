#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <initializer_list>
#include <functional>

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
    std::string atomicMicroBeat;
    std::string buildingAndMapEvolution;
    std::string npcAndGangStyling;
    std::string paintAndBodyTiming;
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
                "كلاسيكية صندوقية أصيلة مستمرة منذ منتصف الثمانينات؛ تبقى عاملة في الشوارع والريف حتى 1992."
            },
            {
                "Admiral",
                "1985-1988 Mercedes-Benz W123 / W126",
                1985, 1992,
                "Executive / Luxury Sedan",
                "مرسيدس كلاسيكية بخطوط الثمانينات؛ تستمر كسيارة صامدة أو مستعملة حتى 1992 دون تقييد مكان."
            },
            {
                "Sentinel",
                "1986-1989 BMW 5-Series (E28) / 7-Series (E32)",
                1986, 1992,
                "Sports & Executive Sedan",
                "بي إم دبليو رياضية من الثمانينات؛ تبقى حاضرة وتستمر ضمن السقف الزمني 1992."
            },
            {
                "Premier",
                "1985-1990 Chevrolet Caprice Classic",
                1985, 1992,
                "Full-Size Sedan / Cruiser",
                "كابرس كلاسيك أمريكية عريضة للطرقات والمدن والدوريات؛ مستمرة في الخدمة حتى 1992."
            },
            {
                "Blista Compact",
                "1985-1988 Honda CRX (1st/2nd Gen)",
                1985, 1992,
                "Compact Hatchback",
                "هوندا مدمجة خفيفة الحركة؛ تبقى شغالة في المدن والأسواق حتى 1992."
            },
            {
                "Previon",
                "1986-1991 Honda Prelude",
                1986, 1992,
                "Sport Coupe",
                "كوبيه هوندا بطابع الثمانينات وبداية التسعينات مع الحفاظ على القديمة واستبعاد ما بعد 1992."
            },
            {
                "Emperor",
                "1986-1990 Toyota Cressida / Camry",
                1986, 1992,
                "Reliable Sedan",
                "سيدان يابانية عملية وموثوقة؛ تستمر على الطرق حتى 1992."
            },
            {
                "Taxi / Cabbie",
                "1985-1991 Chevrolet Caprice Taxi / Checker Marathon",
                1985, 1992,
                "Taxi & Depot Fleet",
                "مركبات التاكسي والمواقف والمرآب؛ سيارات قديمة تواصل العمل حتى 1992."
            },
            {
                "Linerunner / Mule / Forklift",
                "1985-1990 Mack / Ford Cargo Trucks & Port Forklifts",
                1985, 1992,
                "Port, Factory & Cargo Fleet",
                "شاحنات نقل ورافعات الميناء والمصانع؛ مستمرة في نقل وتحميل البضائع حتى 1992."
            },
            {
                "Sultan / Elegy-Era Classic",
                "1989-1992 Early 90s Sports & Street Tuning",
                1989, 1992,
                "Late-Era Street Performance",
                "تطور أواخر المرحلة المسموحة (1989-1992) فقط؛ يمنع تماماً أي سيارة من منتصف أو أواخر التسعينات."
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
                "catalina",
                "Catalina",
                "شخصية حادة ومنفعلة من الريف والسباقات؛ تتسم بالجرأة والحدة والتحولات السريعة.",
                "حادة، مندفاعة، صريحة بقسوة، ذات طابع سينمائي متفجر",
                "Catalina [حادة ومباشرة، نبرة متوترة ومليئة بالتحدي]",
                "Catalina [غاضبة ومندفعة بقوة، إيقاع سريع وصادم]",
                "Catalina [سخرية لاذعة أو ملاحظة سريعة حاسمة]"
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
                "شخصية غريبة الأطوار في الريف والمزارع؛ يتحدث بأفكار غامضة ونظريات عن العالم والزلازل والأعشاب والمصانع.",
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
                "عائلة غروف تحاول صون هيبتها أمام البالاس وتينبيني، والكراك يبدأ بالتسلل بينما تتطور المباني والإنشاءات تدريجياً عبر السنوات.",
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
        if (auto v = pickByKeys({"شاحنة", "تريلا", "مينا", "ميناء", "بضائع", "رافعة", "مصنع", "truck", "port", "forklift"}, 8); !v.gameName.empty()) {
            v.eraEvolutionNote += " | مطابقة للكاميرا في سنة " + std::to_string(clampedYear) + " ضمن حد 1992.";
            return v;
        }

        VehicleEraEntry base = catalog[0];
        base.eraEvolutionNote += " | تقدير تلقائي حسب الحقبة 1985-1992 مع استمرارية السيارات القديمة.";
        return base;
    }

    static std::string describeBuildingEvolution(const std::string& lower, int year, const std::string& locale) {
        bool mentionsConstruction = containsAny(lower, {
            "قيد الإنشاء", "قيد الانشاء", "تحت الإنشاء", "تحت الانشاء",
            "عمارة", "بناء", "مبنى", "مباني", "خزق", "شبر", "خريطة", "construction", "building", "map"
        });

        std::string phase;
        if (year <= 1986) {
            phase = "مرحلة الثمانينات المبكرة (1984-1986): بعض العمارات والمنشآت قد تكون قيد الإنشاء أو هيكلاً غير مكتمل وتكتمل لاحقاً، بينما تعمل المباني القائمة فعلاً مع إمكانية الإضافات المحدودة جداً على الخريطة.";
        } else if (year <= 1990) {
            phase = "مرحلة التطور المتوسطة (1987-1990): استكمال تشطيب بعض المباني التي كانت قيد الإنشاء سابقاً واستمرار حركة الخريطة بكل شبر فيها مع الإضافات المحدودة جداً.";
        } else {
            phase = "مرحلة 1992: المباني المقررة مكتملة في صورتها الزمنية ضمن الخريطة مع الحفاظ على كل شبر وتفصيل مضاف بعناية دون إخلال بالهوية.";
        }

        if (mentionsConstruction) {
            return "تطور مباني وخريطة (" + locale + ") في سنة " + std::to_string(year) + ": " + phase +
                   " [ملاحظة إنشائية: رصد حالة البناء/الإنشاء في الموضع المطلوب حسب السنة].";
        }
        return "تطور مباني وخريطة (" + locale + ") في سنة " + std::to_string(year) + ": " + phase;
    }

    static std::string describeNpcAndGangVariety(const std::string& rawPrompt, const std::string& lower, int year) {
        size_t seed = std::hash<std::string>{}(rawPrompt + std::to_string(year));

        static const char* npcOutfits[] = {
            "سترة خفيفة مفتوحة وقميص عملي",
            "تيشيرت قديم مع بنطال جينز أو كاكي وملامح متعبة من العمل",
            "قبعة شارع ونظارة شمسية وحركة جانبية غير متكررة",
            "معطف عمل بسيط وحقيبة يد أو أوراق متناثرة"
        };
        static const char* npcMoods[] = {
            "يمشي على مهل ويتلفت حوله",
            "يتوقف لحديث سريع مع عابر آخر",
            "منشغل بهاتفه/أغراضه ولا يكرر حركة غيره",
            "يراقب الشارع من زاوية هادئة"
        };

        std::string outfit = npcOutfits[seed % 4];
        std::string mood = npcMoods[(seed / 4) % 4];

        std::string gangNote;
        if (containsAny(lower, {"غروف", "جروف", "grove", "أخضر", "اخضر", "عصابة", "عصابات", "بالاس", "ballas", "gang"})) {
            if (year <= 1986) {
                gangNote = "تركيبة العصابات (1984-1986): غروف ستريت تبرز بلمسات خضراء واقعية في موضة الشارع (سترات، قمصان، أو أربطة/تفاصيل خضراء متفرقة) من دون لبس موحد ساذج أو مبالغ فيه، وبصدامات مبكرة مع البالاس.";
            } else if (year <= 1991) {
                gangNote = "تركيبة العصابات (1987-1991): تحولات واضحة في أسلوب العصابات وموضتها مع تسلل المخدرات وتبدّل موازين الشارع وتباعد صفوف غروف.";
            } else {
                gangNote = "تركيبة العصابات (1992): موضة شارع ناضجة ولمسات خضراء طبيعية لغروف وسط صراع محتدم مع البالاس وتصاعد التوتر في المدينة.";
            }
        } else {
            gangNote = "موضة الشارع والعصابات متدرجة عبر 1984-1992 (لمسات خضراء واقعية لغروف دون زيّ موحد مبالغ فيه عند ظهورها).";
        }

        return "تنويع الـ NPCs (شكل عشوائي غير مكرر): [" + std::string(outfit) + " | " + std::string(mood) + "] || " + gangNote;
    }

    static std::string describePaintAndBodyTiming(const std::string& lower) {
        bool policeOrAction = containsAny(lower, {
            "شرطة", "مطاردة", "ملاحقة", "أكشن", "اكشن", "هروب", "police", "chase", "action"
        });
        bool paintOrBody = containsAny(lower, {
            "دهان", "صبغ", "بودي", "سمكرة", "مرآب", "كراج", "ورشة", "paint", "body", "spray", "garage"
        });

        if (policeOrAction) {
            return "توقيت البودي والدهان في ملاحقة الشرطة / لقطات الأكشن: ضغط سينمائي سريع (بحدود ساعة واحدة أو إيقاع فيلم أكشن) لخدمة المطاردة والحبكة دون تعطيل إيقاع المشهد.";
        }
        if (paintOrBody) {
            return "توقيت البودي والدهان في الحالة الطبيعية: يستغرق يومين إلى ثلاثة أيام (تحضير، معالجة البودي/السمكرة، الدهان، والتجفيف) وليس بنفس اللحظة.";
        }
        return "القاعدة الزمنية للبودي والدهان: يومين إلى ثلاثة أيام في الحالة العادية، وتُضغط إلى ساعة في ملاحقة الشرطة ولقطات الأكشن.";
    }

    static OpenWorldSceneReport directFreeformScene(const std::string& rawPrompt, int year = 1985) {
        int resolvedYear = extractYearOrDefault(rawPrompt, std::max(1985, std::min(1992, year)));
        StoryEraArc arc = resolveEraArc(resolvedYear);
        std::string lower = toLower(rawPrompt);

        OpenWorldSceneReport report;
        report.year = resolvedYear;
        report.storyArcTitle = arc.arcTitle;
        report.musicCue = arc.defaultMusicTrack;

        bool hasHandoverOrGarageKey = containsAny(lower, {"مفتاح", "ملكية", "مرآب", "كراج", "ميدالية", "شعار", "سباق", "كاتالينا", "سان فييرو", "key", "garage", "race"});
        bool hasClothingChange = containsAny(lower, {"ملابس", "تغيير", "لبس", "محاسبة", "كاشير", "دفع", "clothes", "outfit", "shop"});
        bool hasPhoneShop = containsAny(lower, {"تلفون", "هاتف", "موبايل", "phone", "mobile"});
        bool hasTireShop = containsAny(lower, {"إطار", "اطار", "إطارات", "اطارات", "عجلات", "كفرات", "tire", "tyre", "wheel"});
        bool hasRuralFarmOrCafe = containsAny(lower, {"قرية", "قرى", "ريف", "أرياف", "مزرع", "مزارع", "دخان", "تبغ", "خضار", "خضروات", "حشيش", "أعشاب", "مقهى", "مقاهي", "قهوة", "صباح", "rural", "farm", "cafe"});
        bool hasFactory = containsAny(lower, {"مصنع", "مصانع", "معمل", "إنتاج", "factory", "plant", "industrial"});
        bool isPort = containsAny(lower, {"مينا", "ميناء", "شاحن", "بضائع", "حاوي", "رافعة", "port", "dock", "cargo", "truck"});
        bool isSupermarket = containsAny(lower, {"سوبر ماركت", "سوبرماركت", "بقالة", "متجر", "supermarket", "store"});
        bool isTaxiDepot = containsAny(lower, {"تاكسي", "موقف تاكسي", "taxi"});
        bool isRichOrQuiet = containsAny(lower, {"أغنياء", "اغنياء", "فخم", "هادئ", "هادئة", "راقية", "rich", "quiet", "upscale"});

        if (hasHandoverOrGarageKey) {
            report.locationName = "Race Finish -> San Fierro Garage Handover";
            report.subLocaleDetail = "نهاية السباق وتسليم ورقة الملكية ومفتاح مرآب سان فييرو مع ميدالية تحمل شعار المكان بتفصيل سينمائي دقيق";
            report.atomicMicroBeat = "لقطة مقربة على ورقة الملكية والمفتاح والميدالية ذات الشعار المميز (عند إضافتها أو طلبها) عند الانتقال إلى سان فييرو";
            report.cameraRig = "كاميرا سينمائية تركز على اليد والمفتاح والميدالية ثم تتسع إلى واجهة المرآب والأجواء";
            report.musicCue = "Cinematic Action Transition & Suspense Score (إيقاع فيلم أكشن أمريكي)";
        } else if (hasClothingChange) {
            report.locationName = "Clothing Store & Fitting / Checkout Flow";
            report.subLocaleDetail = "دخول محل الملابس، أنيميشن تغيير الملابس بعيداً عن التصوير المباشر أمام الكاميرا، ثم جمع القطع والمحاسبة عليها";
            report.atomicMicroBeat = "أنيميشن تغيير -> جمع الملابس -> المحاسبة بإيقاع أسرع شحطة من المعتاد وموسيقى فيلم";
            report.cameraRig = "كاميرا تتبع بإيقاع سريع شحطة عن العادي من الممر إلى منطقة القياس/الجمع ثم الكاشير";
            report.musicCue = "Brisk Action Film Montage Beat (إيقاع أسرع شحطة من العادي)";
        } else if (hasPhoneShop) {
            report.locationName = "Limited Era Phone Shop (1985-1992)";
            report.subLocaleDetail = "محل هواتف غير منتشر بكثرة بطابع عادي يتطور تدريجياً عبر السنوات ضمن حدود 1985-1992";
            report.atomicMicroBeat = "عرض محدود لأجهزة الفترة وتطورها التدريجي مع السنة بدون قفزات مستقبلية";
            report.cameraRig = "كاميرا واجهة وممر متجر هادئة تلتقط التفاصيل الواقعية للمكان";
            report.musicCue = "80s Urban Street & Shop Ambience";
        } else if (hasTireShop) {
            report.locationName = "Tire & Wheel Service Bay";
            report.subLocaleDetail = "محل تغيير وفحص إطارات السيارات، فك وتركيب وموازنة العجلات بأجواء عمل واقعية";
            report.atomicMicroBeat = "فحص الإطارات وتغييرها وتجهيز العجلات بوضوح وحركة ميكانيكية حية";
            report.cameraRig = "كاميرا منخفضة قرب الع
                        report.musicCue = "Garage & Action Film Rhythm";
        } else if (hasRuralFarmOrCafe) {
            report.locationName = "Villages, Countryside, Morning Cafes & Farms";
            report.subLocaleDetail = "حياة القرى والأرياف: مقاهي الصباح، مزارع التبغ/الدخان والخضروات والأعشاب حسب سياق القصة، وأثر الزلازل في ذاكرة الولاية";
            report.atomicMicroBeat = "بداية الصباح في المقهى الريفي مع حركة المزارع والحقول وتفاصيل القرية الحية";
            report.cameraRig = "كاميرا سينمائية واسعة تتنقل بين المقهى الصباحي وحقول المزارع والطرق الريفية";
            report.musicCue = "K-DST / Morning Countryside & Action Score";
        } else if (hasFactory) {
            report.locationName = "Village, Countryside & City Industrial Plants";
            report.subLocaleDetail = "مصانع ومنشآت القرى والريف والمدن من اللعبة مع حركة العمال ونقل المواد والمنتجات";
            report.atomicMicroBeat = "تشغيل خطوط العمل والمصانع وحركة الشاحنات والعمال ضمن هوية المنطقة في اللعبة";
            report.cameraRig = "كاميرا صناعية سينمائية تجمع بين اتساع المصنع وحركة العمال";
            report.musicCue = "Heavy Industrial & Action Film Score";
        } else if (isPort) {
            report.locationName = "San Fierro / Los Santos Port";
            report.subLocaleDetail = "أرصفة الميناء وعمال يحملون الشاحنات بالبضائع والصناديق والرافعات شغالة بحركة حية 100%";
            report.atomicMicroBeat = "تنزيل وتحميل البضائع على الشاحنات وتنسيق حركة الميناء لحظة بلحظة";
            report.cameraRig = "كاميرا أكشن سينمائية بانورامية + تتبع سريع بين الشاحنات والرافعات والعمال";
            report.musicCue = "Action Dock & Tension Score (إيقاع أكشن أمريكي صاخب)";
        } else if (isSupermarket) {
            report.locationName = "Urban Supermarket & Stock Unloading";
            report.subLocaleDetail = "كاميرا تصور داخل سوبر ماركت وتنزيل البضائع، ممرات السلع، الكاشير، وإعلانات 1985-1992";
            report.atomicMicroBeat = "تفريغ صناديق البضائع وتنظيم الأرفف وحركة المتسوقين";
            report.cameraRig = "كاميرا داخلية منخفضة/متوسطة تتبع الممرات والكاشير ومنطقة التفريغ";
            report.musicCue = "Classic 80s Store & Street Funk";
        } else if (isTaxiDepot) {
            report.locationName = "Taxi Stand & Garage Lot";
            report.subLocaleDetail = "كاميرا تصور مرآب ومواقف التاكسي: سيارات أجرة تصطف وتتحرك وسائقون يتبادلون الحديث";
            report.atomicMicroBeat = "اصطفاف سيارات التاكسي وتبادل الإشارات في المرآب والموقف";
            report.cameraRig = "كاميرا مراقبة/سينمائية ترصد اصطفاف التاكسي وحركة المرآب";
            report.musicCue = "Late Night City Cruise & Soul Groove";
        } else if (isRichOrQuiet) {
            report.locationName = "Quiet / Upscale District";
            report.subLocaleDetail = "حي هادئ أو راقٍ بإيقاع أبطأ وإضاءة نظيفة ولافتات حقبة 1985-1992 دون تقييد نوع السيارة";
            report.atomicMicroBeat = "إيقاع هادئ ومراقبة دقيقة للتفاصيل في الشارع";
            report.cameraRig = "كاميرا انسيابية بطيئة تتبع خطوات الشخصيات والشارع";
            report.musicCue = "Smooth 80s Soul / Ambient Evening";
        } else {
            report.locationName = "Los Santos Streets (Grove & Surrounding Blocks)";
            report.subLocaleDetail = "حركة مدينة حية، لافتات وإعلانات 1985-1992، تطاير ورق وجرايد مع حركة الهواء، وتفريغ بضائع المحلات";
            report.atomicMicroBeat = "تفاصيل الشارع الدقيقة والحيوية المستمرة في عالم مفتوح لا يتوقف";
            report.cameraRig = "كاميرا سينمائية بأسلوب أفلام الأكشن الأمريكية الكلاسيكية";
            report.musicCue = arc.defaultMusicTrack;
        }

        report.buildingAndMapEvolution = describeBuildingEvolution(lower, resolvedYear, report.locationName);
        report.npcAndGangStyling = describeNpcAndGangVariety(rawPrompt, lower, resolvedYear);
        report.paintAndBodyTiming = describePaintAndBodyTiming(lower);

        report.streetAtmosphere =
            "لافتات وإعلانات حقبة 1985-1992 + تطاير ورق وجرايد مع الهواء + استمرارية السيارات القديمة دون تجاوز 1992 + ترحيب دائم بأي تفصيل جديد.";

        VehicleEraEntry vMatch = identifyVehicleFromCamera(rawPrompt, resolvedYear);
        report.vehicleMatchSummary =
            vMatch.gameName + " <-> " + vMatch.realWorldCounterpart + " (" + vMatch.eraEvolutionNote + ")";

        report.characterActionSummary = buildCharacterActionFromPrompt(rawPrompt, lower);

        std::ostringstream story;
        story << "[عام " << report.year << " | " << report.storyArcTitle << "] "
              << "في " << report.locationName << " (" << report.subLocaleDetail << ")، "
              << "التفصيلة الدقيقة: [" << report.atomicMicroBeat << "]، "
              << "وتعمل الكاميرا بأسلوب (" << report.cameraRig << ") على إيقاع (" << report.musicCue << "). "
              << "في المشهد: " << report.characterActionSummary << " "
              << "ومع المركبة (" << report.vehicleMatchSummary << ") "
              << "| " << report.buildingAndMapEvolution << " "
              << "| " << report.npcAndGangStyling << " "
              << "| " << report.paintAndBodyTiming;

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
            else if (c.id == "catalina" && containsAny(lower, {"catalina", "كاتالينا"})) matched.push_back(c);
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

        std::string extraAction = "تنفيذ التوجيه المفتوح بدقة: \"" + rawPrompt + "\"";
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
