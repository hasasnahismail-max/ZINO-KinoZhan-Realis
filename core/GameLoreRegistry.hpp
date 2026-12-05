#pragma once

#include "WorldTypes.hpp"
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace ZinoKino {

struct BridgeCheckResult {
    bool ok = false;
    std::string message;
};

class GameBridgeRegistry {
public:
    explicit GameBridgeRegistry(std::string expectedToken = "ZINO-BRIDGE-V1")
        : expectedToken_(std::move(expectedToken)) {}

    // حساب بصمة تحقق FNV-1a لضمان سلامة واكتمال محتوى اللعبة المنقول
    static std::string computeChecksum(const std::string& rawPayload) {
        uint32_t hash = 2166136261u;
        for (unsigned char ch : rawPayload) {
            hash ^= static_cast<uint32_t>(ch);
            hash *= 16777619u;
        }
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%08x", hash);
        return std::string(buf);
    }

    // توحيد نص البيانات قبل التحقق من البصمة
    static std::string serializeForCheck(const LinkedWorldData& data) {
        std::string out = data.sourceTitle + "|" + data.sourceSummary + "|" + data.eraOrMoodTag;
        for (const auto& tag : data.tags) {
            out += "|T:" + tag;
        }
        for (const auto& ent : data.entities) {
            out += "|E:" + ent.id + ":" + ent.label + ":" + ent.referenceTag;
        }
        return out;
    }

    // التحقق من الرمز وسلامة البيانات ثم ربط اللعبة بالتطبيق
    BridgeCheckResult linkGameWorld(const LinkedWorldData& incoming) {
        if (incoming.bridgeToken != expectedToken_) {
            return {false, "رمز الربط غير مطابق (Invalid Bridge Token)"};
        }

        const std::string expectedSum = computeChecksum(serializeForCheck(incoming));
        if (!incoming.checksum.empty() && incoming.checksum != expectedSum) {
            return {false, "بيانات ملف اللعبة ناقصة أو تغيرت أثناء النقل (Checksum Mismatch)"};
        }

        activeWorld_ = incoming;
        if (activeWorld_.checksum.empty()) {
            activeWorld_.checksum = expectedSum;
        }
        isLinked_ = true;

        return {true, "تم شبك اللعبة بنجاح: " + activeWorld_.sourceTitle};
    }

    bool hasLinkedWorld() const {
        return isLinked_;
    }

    const LinkedWorldData& activeWorld() const {
        return activeWorld_;
    }

    void reset() {
        activeWorld_ = LinkedWorldData{};
        isLinked_ = false;
    }

private:
    std::string expectedToken_;
    LinkedWorldData activeWorld_;
    bool isLinked_ = false;
};

} // namespace ZinoKino
