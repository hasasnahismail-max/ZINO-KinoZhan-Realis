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
                "Carl 'CJ' Johnson",
                "الشخصية المحورية في القصة والحركة، يتفاعل مع الزمان والمكان والأدوات والمحيط.",
                "حذر وعملي وسريع البديهة، يتأقلم بين الهدوء والحركة والمطاردات والمواقف اليومية.",
                "هادئ ومتزن وبنبرة حوار طبيعية",
                "متوتر وحازم وسريع الاستجابة",
                "يتأفف أو يعلق بنبرة ساخرة عند الانتظار الطويل أو الروتين المتكرر"
            },
            {
                "sweet",
                "Sean 'Sweet' Johnson",
                "الأخ الأكبر وقائد الحي والمنطقة في لوس سانتوس ضمن أجواء الثمانينات وبداية التسعينات.",
                "حمائي ومباشر ومنضبط في شؤون الحي والولاء المحلي.",
                "حازم وواضح بنبرة أخ قيادي",
                "مشحون ومندفع لحماية الفريق والحي",
                "يستعجل أو يعلق بجدية على تضييع الوقت"
            },
            {
                "smoke",
                "Melvin 'Big Smoke' Harris",
                "شخصية ذات نبرة عميقة وهادئة الظاهر، حاضرة في الحوارات والصفقات والقرارات.",
                "هادئ الظاهر، محسوب الكلمات، يراقب التفاصيل ويخفي نواياه.",
                "رخيم وهادئ بنبرة فلسفية بطيئة",
                "بارد الأعصاب ومحسوب بدقة",
                "يعلق بجملة هادئة أو فلسفية قصيرة وسط الزحام"
            },
            {
                "ryder",
                "Lance 'Ryder' Wilson",
                "شخصية حادة وحيوية من الحي، يظهر في مواقف الشارع والانتظار والحوارات السريعة.",
                "سريع الملل، كثير التعليق، متقلب المزاج بين المزاح والضجر.",
                "ساخر وخفيف الظل بنبرة شارع سريعة",
                "متوتر وعصبي ومندفع",
                "يمل ويتأفف بوضوح جنب السيارة عند طول الانتظار أو رتابة المشهد"
            },
            {
                "catalina",
                "Catalina",
                "شخصية حادة ومتهورة في مرحلة السباقات والصفقات والمغامرات حتى عام 1992.",
                "اندفاعية، حادة الطباع، سريعة الانفعال، تتعامل في السباقات والمقايضات والملكية.",
                "حادة ومباشرة وبنبرة تحدٍ",
                "منفعلة وشرسة ومندفعة في السباق والمواجهة",
                "تسخر أو تضغط بسرعة لاتخاذ القرار وتسليم الأوراق أو المفاتيح"
            },
            {
                "cesar",
                "Cesar Vialpando",
                "شخصية واعية وذكية وحذرة، يراقب التفاصيل ويوازن المواقف الدقيقة.",
                "مخلص، دقيق الملاحظة، يتصرف بهدوء وحنكة في اللحظات الحرجة.",
                "هادئ وواثق بنبرة رفيق موثوق",
                "مركّز وحذر وسريع التقدير",
                "يعلق بملاحظة ذكية أو هادئة عند تغير الأجواء"
            },
            {
                "truth",
                "The Truth",
                "شخصية غريبة الأطوار وطريفة في الريف، تتحدث بأفكار غير تقليدية وتأملات حرة.",
                "عشوائي ومبتكر في كلامه، يربط الأمور بطريقته الخاصة.",
                "حالم وغريب الأطوار بنبرة متأملة",
                "مرتبك ومستعجل بأسلوب طريف",
                "يلقي جملة فلسفية غير متوقعة وسط الموقف"
            },
            {
                "tenpenny",
                "Officer Frank Tenpenny",
                "شخصية ذات نفوذ وضغط في جهاز الشرطة ضمن أجواء السلطة والمراقبة.",
                "متسلط، بارد الأعصاب، يمارس الضغط ويوجه الرسائل المباشرة.",
                "بارد ومسيطر بنبرة آمرة",
                "حاد ومهدد وببرود محسوب",
                "يسخر ببرود من محاولات الهروب أو المماطلة"
            }
        };
    }

    static StoryEraArc resolveEraArc(int year) {
        int clamped = std::max(1985, std::min(1992, year));
        if (clamped <= 1986) {
            return {
                1985, 1986,
                "Arc I: 1985-1986 Street Roots & Neighborhood Beats",
                "بداية المرحلة في الحي والمدينة والريف؛ سيارات كلاسيكية قديمة، تطور تدريجي للمباني، وحوارات الشارع.",
                "80s West Coast Street Groove & Ambient Bed"
            };
        }
        if (clamped <= 1989) {
            return {
                1987, 1989,
                "Arc II: 1987-1989 Expanding Roads, Port & Urban Shift",
                "توسع حركة المرور والورش والموانئ وتغير بعض واجهات المباني مع بقاء السيارات القديمة واستبعاد ما بعد 1992.",
                "Late-80s Synth-Funk & Urban Drive Score"
            };
        }
        return {
            1990, 1992,
            "Arc III: 1990-1992 High-Stakes Races, Deals & Era Ceiling",
            "ذروة المرحلة المسموحة حتى 1992؛ سباقات، عقود ومفاتيح وأوسمة، نشاط ميناء ومصانع، وسقف صارم لا يتجاوز 1992.",
            "1990-1992 Action & Tension Cinema Score"
        };
    }

    static VehicleEraEntry identifyVehicleFromCamera(const std::string& cameraDescription, int year) {
        std::string q = toLower(cameraDescription);
        int clampedYear = std::max(1985, std::min(1992, year));
        auto catalog = vehicleCatalog();

        auto pickByKeys = [&](std::initializer_list<std::string> keys, size_t fallbackIdx) -> VehicleEraEntry {
            for (const auto& k : keys) {
                if (q.find(k) != std::string::npos) {
                    return catalog[fallbackIdx];
                }
            }
            return VehicleEraEntry{};
        };

        if (auto v = pickByKeys({"greenwood", "غرينوود", "مونتي كارلو", "monte carlo"}, 0); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + " (الحد الأقصى 1992).";
            return v;
        }
        if (auto v = pickByKeys({"admiral", "أدميرال", "مرسيدس", "mercedes", "w123", "w126"}, 1); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"sentinel", "سنتينل", "بي ام", "bmw", "e28", "e32"}, 2); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"premier", "بريميير", "كابرس", "caprice"}, 3); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"blista", "بليستا", "هوندا", "honda", "crx"}, 4); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"previon", "بريفيون", "prelude"}, 5); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"emperor", "إمبيرور", "تويوتا", "toyota", "cressida", "camry"}, 6); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"taxi", "cabbie", "تاكسي", "مرآب"}, 7); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }
        if (auto v = pickByKeys({"truck", "شاحنة", "شاحنات", "forklift", "رافعة", "ميناء", "بضائع"}, 8); !v.gameName.empty()) {
            v.eraEvolutionNote += " | متابعة الكاميرا في سنة " + std::to_string(clampedYear) + ".";
            return v;
        }

        VehicleEraEntry fallback = catalog[0];
        fallback.eraEvolutionNote = "لقطة عامة متوافقة مع حقبة 1985-1992 في سنة " + std::to_string(clampedYear) + " مع الحفاظ على السيارات القديمة واستبعاد ما بعد 1992.";
        return fallback;
    }
    static std::string describeBuildingEvolution(const std::string& promptLower, int year) {
        int clamped = std::max(1985, std::min(1992, year));
        if (containsAny(promptLower, {"بناء", "تعمير", "مبنى", "ورشة", "قيد الإنشاء", "construction", "building"})) {
            return "تطور تدريجي للمباني في عام " + std::to_string(clamped) + " (هيكل إنشائي أو أعمال تشطيب أو تجديد واجهات دون قفزات مفاجئة).";
        }
        return "استقرار معماري تدريجي في عام " + std::to_string(clamped) + " مع تغير طفيف في اللافتات والمحلات والورش ضمن حدود 1985-1992.";
    }

    static std::string describeNpcAndGangStyling(const std::string& promptLower, int year) {
        int clamped = std::max(1985, std::min(1992, year));
        std::string gangNote = containsAny(promptLower, {"grove", "غروف", "الحي", "عصابة"})
            ? "تنوع في ملابس أفراد الحي والمارة مع لمسات خضراء متفرقة وواقعية في عام " + std::to_string(clamped) + " وليس زياً موحداً مصطنعاً."
            : "تنوع واضح في شخصيات المارة والعمال والسكان وملابسهم حسب الدور والمكان وعام " + std::to_string(clamped) + ".";
        return gangNote;
    }

    static std::string describePaintAndBodyTiming(const std::string& promptLower, bool isAction) {
        if (isAction || containsAny(promptLower, {"مطاردة", "ملاحقة", "سباق", "أكشن", "chase", "pursuit", "race"})) {
            return "توقيت سينمائي مضغوط (إيقاع ساعة/مشهد) أثناء المطاردة أو السباق أو الأكشن لضبط إيقاع اللقطة والسرعة.";
        }
        return "السمكرة والدهان وتصليح الهيكل تستغرق عادة من يومين إلى ثلاثة أيام عمل واقعية ما لم يفرض المشهد إيقاع أكشن سريعاً.";
    }

    static OpenWorldSceneReport directFreeformScene(const std::string& rawPrompt, int fallbackYear = 1985) {
        std::string lower = toLower(rawPrompt);
        int year = extractYearOrDefault(lower, fallbackYear);
        StoryEraArc arc = resolveEraArc(year);

        OpenWorldSceneReport report;
        report.year = year;
        report.storyArcTitle = arc.arcTitle;

        bool hasHandoverOrGarageKey = containsAny(lower, {
            "سباق", "race", "ملكية", "ورقة", "مفتاح", "مرآب", "garage", "ميدالية", "medal", "كاتالينا", "catalina"
        });
        bool hasClothingChange = containsAny(lower, {
            "ملابس", "محل ملابس", "تغيير", "قياس", "محاسبة", "clothes", "clothing", "fitting"
        });
        bool hasPhoneShop = containsAny(lower, {
            "هاتف", "هواتف", "موبايل", "phone", "phones"
        });
        bool hasTireShop = containsAny(lower, {
            "إطارات", "عجلات", "كفرات", "بنشر", "tire", "tires", "wheel"
        });
        bool hasRuralFarmOrCafe = containsAny(lower, {
            "ريف", "قرية", "مزرعة", "مقهى", "rural", "farm", "village", "cafe"
        });
        bool hasFactory = containsAny(lower, {
            "مصنع", "مصانع", "معمل", "factory", "industrial"
        });
        bool isPort = containsAny(lower, {
            "ميناء", "موانئ", "بضائع", "شاحنات", "رافعة", "port", "dock", "cargo"
        });
        bool isSupermarket = containsAny(lower, {
            "سوبر ماركت", "سوبرماركت", "بقالة", "متجر", "supermarket", "grocery"
        });
        bool isTaxiDepot = containsAny(lower, {
            "موقف تكسي", "تكسي", "تاكسي", "taxi"
        });
        bool isRichOrQuiet = containsAny(lower, {
            "أغنياء", "أثرياء", "فخم", "هادئ", "upscale", "quiet"
        });

        bool isAction = containsAny(lower, {
            "مطاردة", "ملاحقة", "سباق", "أكشن", "سرعة", "شحطة", "chase", "pursuit", "race", "action"
        });

        if (hasHandoverOrGarageKey) {
            report.locationName = "Race Finish -> San Fierro Garage Handover";
            report.subLocaleDetail = "تسليم ورقة الملكية ومفتاح مرآب سان فييرو وميدالية تحمل شعار المكان بتفصيل دقيق";
            report.atomicMicroBeat = "لحظة تسليم الأوراق أو المفاتيح أو الميدالية عند الانتقال إلى سان فييرو";
            report.cameraRig = "كاميرا قريبة على اليد والأوراق والمفتاح والميدالية ثم تتسع إلى زاوية درامية";
            report.musicCue = "Cinematic Action Transition & Suspense Score";
        } else if (hasClothingChange) {
            report.locationName = "Clothing Store & Fitting / Checkout Flow";
            report.subLocaleDetail = "عناصر أمام الكاميرا ثم قطع والمحاسبة عليها";
            report.atomicMicroBeat = "حركة وتغيير وجمع الملابس والمحاسبة بإيقاع أسرع شحطة وموسيقى فيلم أكشن";
            report.cameraRig = "تنقل سريع من العامل إلى القفص إلى البيع ثم الكاشير";
            report.musicCue = "Brisk Action Film Montage Beat";
        } else if (hasPhoneShop) {
            report.locationName = "Limited Era Phone Shop (1985-1992)";
            report.subLocaleDetail = "تواجد تدريجي للسنوات ضمن حدود 1985-1992";
            report.atomicMicroBeat = "تطويرها التدريجي مع السنة بدون قفزات مستقبلية";
            report.cameraRig = "زاوية واجهة وممر متجر هادئة تلتقط التفاصيل الواقعية للمكان";
            report.musicCue = "80s Urban Street & Shop Ambience";
        } else if (hasTireShop) {
            report.locationName = "Tire & Wheel Service Bay";
            report.subLocaleDetail = "معدات وتركيب وموازنة العجلات بأسلوب عمل واقعي";
            report.atomicMicroBeat = "ورشة وتجهيز العجلات بوضوح وحركة ميكانيكية حية";
            report.cameraRig = "كاميرا منخفضة قرب العجلات والرافعات مع لقطات حركة سريعة";
            report.musicCue = "Garage & Action Film Rhythm";
        } else if (hasRuralFarmOrCafe) {
            report.locationName = "Villages, Countryside, Morning Cafes";
            report.subLocaleDetail = "مزارع ومقاهي الصباح والأجواء الريفية في فترة النهاية";
            report.atomicMicroBeat = "مقهى صباحي مع حركة المزارع والحقول وتفاصيل القرية الحية";
            report.cameraRig = "كاميرا مفتوحة تتنقل بين المقهى الصباحي وحقول المزارع والطريق الريفي";
            report.musicCue = "K-DST / Morning Countryside & Action Score";
        } else if (hasFactory) {
            report.locationName = "Village, Countryside & City Industrial Zones";
            report.subLocaleDetail = "حركة العمل في المصنع مع حركة العمال ونقل المواد والمنتجات";
            report.atomicMicroBeat = "حركة الساحات والعمال ضمن هوية المنطقة في المدة";
            report.cameraRig = "كاميرا سينمائية ميدانية تجمع بين اتساع المصنع وحركة العمال";
            report.musicCue = "Heavy Industrial & Action Film Score";
        } else if (isPort) {
            report.locationName = "San Fierro / Los Santos Port";
            report.subLocaleDetail = "ساحات البضائع والصناديق والرافعات حالة معركة حية";
            report.atomicMicroBeat = "تفاعل العمال على الشاحنات والمركبات وطرق حركة المياه لحملة متكاملة";
            report.cameraRig = "كاميرا بانورامية + تتبع سريع بين الشاحنات والرافعات والعمال";
            report.musicCue = "Action Dock & Tension Score";
        } else if (isSupermarket) {
            report.locationName = "Urban Supermarket & Stock Unloading";
            report.subLocaleDetail = "حركة تفريغ وتنزيل البضائع ممرات البيع والتخزين والمحاسبة";
            report.atomicMicroBeat = "وضع وترتيب صناديق البضائع وتنظيم الأرفف وحركة المتسوقين";
            report.cameraRig = "كاميرا شخصية/متوسطة تتبع الممرات والأرفف ومنطقة التفريغ";
            report.musicCue = "Classic 80s Store & Street Funk";
        } else if (isTaxiDepot) {
            report.locationName = "Taxi Stand & Garage Lot";
            report.subLocaleDetail = "تواجد سيارات أجرة مستقلة وتتحرك وسائقون يتناولون الحديث";
            report.atomicMicroBeat = "تواجد سيارات التاكسي وتبادل الإشارات في الطرق والمواقف";
            report.cameraRig = "كاميرا مراقبة/سينمائية ترصد اصطفاف التاكسي وحركة الركاب";
            report.musicCue = "Late Night City Cruise & Soul Groove";
        } else if (isRichOrQuiet) {
            report.locationName = "Quiet / Upscale District";
            report.subLocaleDetail = "حدود الأحداث ضمن 1985-1992 دون تقييد نوع السيارة";
            report.atomicMicroBeat = "إيقاع هادئ ومراقبة دقيقة للتفاصيل في الشارع";
            report.cameraRig = "كاميرا انسيابية هادئة تبرز جماليات الشخصيات والشوارع";
            report.musicCue = "Smooth 80s Soul / Ambient Evening";
        } else {
            report.locationName = "Los Santos Streets (Grove & Surroundings)";
            report.subLocaleDetail = "حركة الشارع والحي وحوارات الشخصيات وتفاصيل اليوم";
            report.atomicMicroBeat = "لقطة قصصية دقيقة والحيوية اليومية في عالم مفتوح لا يتوقف";
            report.cameraRig = "كاميرا سينمائية بأسلوب أفلام الأكشن الكلاسيكية";
            report.musicCue = arc.defaultMusicTrack;
        }

        report.buildingAndMapEvolution = describeBuildingEvolution(lower, year);
        report.npcAndGangStyling = describeNpcAndGangStyling(lower, year);
        report.paintAndBodyTiming = describePaintAndBodyTiming(lower, isAction);

        report.streetAtmosphere = containsAny(lower, {"ورق", "جرايد", "هواء", "رياح", "paper", "wind"})
            ? "حركة هواء وتطاير أوراق وجرائد خفيفة في الشارع + استمرارية السيارات القديمة دون تجاوز 1992 + برمجة دائم بأي تفصيل جديد"
            : "استمرارية السيارات القديمة دون تجاوز 1992 + برمجة دائم بأي تفصيل جديد";

        VehicleEraEntry vMatch = identifyVehicleFromCamera(rawPrompt, year);
        report.vehicleMatchSummary = vMatch.gameName + " <-> " + vMatch.realWorldCounterpart + " | " + vMatch.eraEvolutionNote;

        report.characterActionSummary = buildCharacterActionFromPrompt(rawPrompt, lower);

        std::ostringstream story;
        story << "[عام " << report.year << " | " << report.storyArcTitle << "] "
              << "في " << report.locationName << " (" << report.subLocaleDetail << ") "
              << "-- اللقطة الدقيقة: [" << report.atomicMicroBeat << "]. "
              << "تتحرك الكاميرا (" << report.cameraRig << ") بإيقاع (" << report.musicCue << ") "
              << "في مشهد: " << report.characterActionSummary << " "
              << "ومع المركبة: (" << report.vehicleMatchSummary << ") "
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
                return std::max(1985, std::min(1992, y));
            }
        }
        return std::max(1985, std::min(1992, fallback));
    }

    static std::string buildCharacterActionFromPrompt(const std::string& rawPrompt, const std::string& lower) {
        auto roster = characterRoster();
        std::vector<CharacterPersonaCard> matched;

        for (const auto& c : roster) {
            if (c.id == "cj" && containsAny(lower, {"cj", "سي جي", "كارل"})) matched.push_back(c);
            else if (c.id == "sweet" && containsAny(lower, {"sweet", "سويت"})) matched.push_back(c);
            else if (c.id == "smoke" && containsAny(lower, {"smoke", "سموك"})) matched.push_back(c);
            else if (c.id == "ryder" && containsAny(lower, {"ryder", "رايدر"})) matched.push_back(c);
            else if (c.id == "catalina" && containsAny(lower, {"catalina", "كاتالينا"})) matched.push_back(c);
            else if (c.id == "cesar" && containsAny(lower, {"cesar", "سيزار"})) matched.push_back(c);
            else if (c.id == "truth" && containsAny(lower, {"truth", "تروث"})) matched.push_back(c);
            else if (c.id == "tenpenny" && containsAny(lower, {"tenpenny", "تنبيني"})) matched.push_back(c);
        }

        if (matched.empty()) {
            matched.push_back(roster[0]);
        }

        bool isBored = containsAny(lower, {"يمل", "ملل", "زهق", "يتأفف", "أف", "bored"});
        bool isAngry = containsAny(lower, {"غاضب", "معصب", "عصبي", "يصرخ", "angry"});
        bool isFunny = containsAny(lower, {"طريف", "يمزح", "يضحك", "نكتة", "funny"});

        std::string extraAction = "تنفيذ الموقف المطلوب بدقة (\"" + rawPrompt + "\")";
        if (isBored) extraAction += " [ملل وتأفف واضح مع الحفاظ على طابع الشخصية]";
        if (isAngry) extraAction += " [حدة وعصبية وانفعال مع الحفاظ على هوية الشخصية]";
        if (isFunny) extraAction += " [لمسة فكاهية وسخرية من روح الحي]";

        std::ostringstream out;
            for (size_t i = 0; i < matched.size(); ++i) {
            if (i > 0) out << " + ";
            const auto& p = matched[i];
            std::string voice = isAngry ? p.tenseVoice : (isBored || isFunny ? p.boredOrFunnyNote : p.calmVoice);
            out << p.displayName << " (" << p.defaultTrait << ") -> الصوت: [" << voice << "]";
        }

        out << " || " << extraAction;
        return out.str();
    }
};

} // namespace ZinoKino
