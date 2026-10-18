#pragma once
#include <cstdint>
#include <vector>
#include <optional>
#include <array>
#include <string>
#include "../../types/TerrainTile.h"
#include "../../types/AcreModelTable.h"
#include "../core/RomfsLoader.hpp"

namespace acnl::world {

/**
 * @brief 128-bit XorShift PRNG state matching Nintendo's ACNL engine.
 * [TOOL] Core_Prng_InitXorShift128 (0x0055bb14), Core_Prng_NextXorShift128 (0x0055bbb0)
 */
struct XorShift128 {
    std::array<uint32_t, 4> state;

    void init(uint32_t seed) {
        uint32_t s0 = (seed ^ (seed >> 30)) * 0x6c078965u + 1;
        uint32_t s1 = (s0 ^ (s0 >> 30)) * 0x6c078965u + 2;
        state[0] = s0;
        state[1] = s1;
        uint32_t s2 = (s1 ^ (s1 >> 30)) * 0x6c078965u + 3;
        state[2] = s2;
        state[3] = (s2 ^ (s2 >> 30)) * 0x6c078965u + 4;
    }

    uint32_t next() {
        uint32_t s0 = state[0];
        uint32_t s1 = state[1];
        uint32_t s2 = state[2];
        uint32_t s3 = state[3];

        uint32_t t = s0 ^ (s0 << 11);
        t ^= (t >> 8) ^ s3 ^ (s3 >> 19);

        state[0] = s1;
        state[1] = s2;
        state[2] = s3;
        state[3] = t;
        return t;
    }

    // Uniform random integer in [0, max - 1]
    uint32_t uniform(uint32_t max) {
        return static_cast<uint32_t>((static_cast<uint64_t>(max) * next()) >> 32);
    }
};

struct TownCandidate {
    uint32_t seed{0};
    GrassPattern grassPattern{GrassPattern::Circle};
    uint8_t architectureStyle{0}; // Station / Town Hall base style variant (0..2)
    RiverMouthSide riverSide{RiverMouthSide::West};
    uint8_t templateIndex{0};
    TownAcreMap acreMap{};

    // Validated structure counters
    uint8_t trainStationCount{0};
    uint8_t townHallCount{0};
    uint8_t plazaTreeCount{0};
    uint8_t villagerHouseCount{0};
    uint8_t retailShopCount{0};

    // ASCII visualization helper
    [[nodiscard]] std::string toAsciiMap() const;
};

class TownGenerator {
public:
    explicit TownGenerator(const core::RomfsLoader& loader);

    [[nodiscard]] bool loadTemplates();

    /**
     * @brief Generates a candidate layout using the 3-state pipeline.
     * [TOOL] Town_GenerateTownLayout_4Options (0x0027C8FC)
     */
    [[nodiscard]] std::optional<TownCandidate> generateCandidate(uint32_t seed, RiverMouthSide riverSide);

    /**
     * @brief Generates the 4 candidate town options for Rover's train conversation.
     * [TOOL] Town_InitRover4LayoutSeedsAndSeaSides (0x0027D314) + Town_GenerateTownOptions_Main (0x0027C2CC)
     */
    [[nodiscard]] std::array<TownCandidate, 4> generateFourOptions(uint32_t masterSeed);

private:
    const core::RomfsLoader& m_loader;
    std::vector<VillageTemplateLayout> m_leftTemplates;
    std::vector<VillageTemplateLayout> m_rightTemplates;
    bool m_loaded{false};
};

} // namespace acnl::world
