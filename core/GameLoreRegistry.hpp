#pragma once
#include "WorldTypes.hpp"
#include <string>
#include <vector>

namespace ZinoKino {

struct EraRule {
    int startYear = 1984;
    int endYear = 1994;
    bool allowModernCars = false; // يمنع ظهور سيارات حديثة خارج حقبة القصة
    int maxRareStoryCars = 3;     // حصر السيارات النادرة جداً في القصة
};

struct StoryBeat {
    std::string id;
    std::string title;
    int year = 1986;
    CityZone city = CityZone::LosSantos;
    DistrictType district = DistrictType::SuburbanGrove;
    std::string summary;
    std::string microDetails; // تفاصيل يومية ومواقف دقيقة
    std::string comedyOrTensionNote;
};

class GameLoreRegistry {
public:
    static EraRule defaultEra() {
        return EraRule{1984, 1994, false, 3};
    }

    static std::vector<VehicleProfile> sampleVehicles() {
        return {
            {"veh_rare_01", "Rare Ghost Coupe", "Classic Coupe Inspiration", 1985, VehicleRarity::RareStoryCar},
            {"veh_era_01", "Greenwood Classic", "American Full-Size Sedan", 1986, VehicleRarity::EraModel},
            {"veh_era_02", "Sentinel Euro Sedan", "European Sports Sedan", 1989, VehicleRarity::EraModel},
            {"veh_service_police", "LSPD Patrol Cruiser", "80s-90s Patrol Sedan", 1988, VehicleRarity::Standard},
            {"veh_service_medic", "Emergency Ambulance", "Classic Utility Ambulance", 1987, VehicleRarity::Standard},
            {"veh_service_sweeper", "Street Sweeper Truck", "Municipal Cleaning Truck", 1986, VehicleRarity::Standard}
        };
    }

    static std::vector<StoryBeat> coreBeats() {
        return {
            {
                "beat_1984_early_cj",
                "Early Grove Street & Young CJ",
                1984,
                CityZone::LosSantos,
                DistrictType::SuburbanGrove,
                "بداية مبكرة تسلط الضوء على الأحياء والشارع قبل 1992 مع ملامح وصوت يناسبان العمر الصغير.",
                "كنس باب المحل، التسوق من السوبر ماركت، حلاقة الذقن في المنزل بشكل منطقي، ومواقف مع حيوانات وأحداث يومية.",
                "مواقف يومية عفوية وطريفة تحافظ على روح العالم المفتوح."
            },
            {
                "beat_sf_quake_wang",
                "San Fierro Quake & Garage Rise",
                1991,
                CityZone::SanFierro,
                DistrictType::IndustrialOrConstruction,
                "آثار الزلزال في سان فييرو وتطور معرض السيارات والمرآب وبداية تشكل المسارات.",
                "حركة مركبات، إصلاحات، طرق متضررة، وتنقل الشخصيات بين المدن.",
                "توتر درامي مع لمسات مواقف غير متوقعة."
            },
            {
                "beat_return_roadblocks",
                "Return & Corrupt Patrol Checkpoints",
                1992,
                CityZone::LosSantos,
                DistrictType::HighRiskCrimeZone,
                "إغلاق الطرق وتشديد الرقابة عند العودة ومحاولة المرور أو الفرار أو التنكر.",
                "تقاطعات مراقبة، مركبات شرطة، وتدقيق الهوية.",
                "مواقف كوميدية حادة عندما تفشل محاولات التنكر أو الهروب بطريقة غير متوقعة."
            }
        };
    }
};

} // namespace ZinoKino
