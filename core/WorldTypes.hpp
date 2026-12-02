#pragma once
#include <string>
#include <vector>

namespace ZinoKino {

enum class CityZone {
    LosSantos,
    SanFierro,
    LasVenturas,
    LibertyCity
};

enum class DistrictType {
    PoorNeighborhood,
    SuburbanGrove,
    CommercialCenter,
    IndustrialOrConstruction,
    HighRiskCrimeZone
};

enum class VehicleRarity {
    Standard,
    EraModel, // 1984-1994 موديلات ضمن فترة
    RareStoryCar // سيارات نادرة خاصة بالقصة
};

enum class ActorType {
    Character,
    Vehicle
};

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct CharacterProfile {
    std::string id;
    std::string name;
    int birthYear = 1970;
    int currentAge = 14;
    std::string outfitStyle;
    std::string voiceProfileId;
};

struct VehicleProfile {
    std::string id;
    std::string modelName;
    std::string realWorldInspiration;
    int modelYear = 1986;
    VehicleRarity rarity = VehicleRarity::Standard;
};

struct WorldContext {
    int year = 1986;
    int hourOfDay = 16;
    CityZone city = CityZone::LosSantos;
    DistrictType district = DistrictType::SuburbanGrove;
    int crimeLevel = 2;
    bool policeActive = true;
    bool ambulanceActive = true;
    bool streetSweepersActive = true;
};

} // namespace ZinoKino

using ZinoKino::ActorType;
