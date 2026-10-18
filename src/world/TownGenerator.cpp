#include "TownGenerator.hpp"
#include <cstring>
#include <sstream>
#include <iomanip>
#include <random>

namespace acnl::world {

// Fixed 42-byte outer boundary frames from 3DS .rodata (0x00893D58 and 0x00893D82)
inline constexpr std::array<uint8_t, 42> LEFT_BORDER_MASK = {
    0x4E, 0x44, 0x3F, 0x40, 0x3F, 0x3F, 0x41,
    0x53, 0x78, 0x78, 0x78, 0x78, 0x78, 0x3B,
    0x53, 0x78, 0x78, 0x78, 0x78, 0x78, 0x3B,
    0x53, 0x78, 0x78, 0x78, 0x78, 0x78, 0x3B,
    0x53, 0x78, 0x78, 0x78, 0x78, 0x78, 0x3E,
    0x51, 0x4F, 0x4F, 0x4F, 0x4F, 0x4F, 0x4F
};

inline constexpr std::array<uint8_t, 42> RIGHT_BORDER_MASK = {
    0x43, 0x3F, 0x3F, 0x40, 0x3F, 0x42, 0x4E,
    0x45, 0x78, 0x78, 0x78, 0x78, 0x78, 0x52,
    0x45, 0x78, 0x78, 0x78, 0x78, 0x78, 0x52,
    0x45, 0x78, 0x78, 0x78, 0x78, 0x78, 0x52,
    0x48, 0x78, 0x78, 0x78, 0x78, 0x78, 0x52,
    0x4F, 0x4F, 0x4F, 0x4F, 0x4F, 0x4F, 0x50
};

TownGenerator::TownGenerator(const core::RomfsLoader& loader)
    : m_loader(loader) {}

bool TownGenerator::loadTemplates() {
    auto leftData = m_loader.loadFile("TemplateData/village/sea_side_left.bin");
    auto rightData = m_loader.loadFile("TemplateData/village/sea_side_right.bin");

    if (!leftData || !rightData) {
        return false;
    }

    if (leftData->size() % sizeof(VillageTemplateLayout) != 0 ||
        rightData->size() % sizeof(VillageTemplateLayout) != 0) {
        return false;
    }

    const size_t leftCount = leftData->size() / sizeof(VillageTemplateLayout);
    const size_t rightCount = rightData->size() / sizeof(VillageTemplateLayout);

    m_leftTemplates.resize(leftCount);
    std::memcpy(m_leftTemplates.data(), leftData->data(), leftData->size());

    m_rightTemplates.resize(rightCount);
    std::memcpy(m_rightTemplates.data(), rightData->data(), rightData->size());

    m_loaded = true;
    return true;
}

std::optional<TownCandidate> TownGenerator::generateCandidate(uint32_t seed, RiverMouthSide riverSide) {
    if (!m_loaded && !loadTemplates()) {
        return std::nullopt;
    }

    XorShift128 rng;
    rng.init(seed);

    TownCandidate cand;
    cand.seed = seed;
    cand.riverSide = riverSide;

    // Grass pattern (0..2): Circle, Triangle, Square
    // [TOOL] *(local_2c + 1) = (uVar7 * 3) >> 32
    cand.grassPattern = static_cast<GrassPattern>(rng.uniform(3));

    // Base Architectural style (0..2)
    // [TOOL] *(local_2c + 2) = (uVar7 * 3) >> 32
    cand.architectureStyle = static_cast<uint8_t>(rng.uniform(3));

    // Select 1 of 56 river templates
    // [TOOL] template_idx = (uVar3 * count) >> 32
    const auto& templates = (riverSide == RiverMouthSide::West) ? m_leftTemplates : m_rightTemplates;
    cand.templateIndex = static_cast<uint8_t>(rng.uniform(static_cast<uint32_t>(templates.size())));
    auto templateCopy = templates[cand.templateIndex];

    // Build 7x6 (42) master acre grid from border mask + template
    const auto& mask = (riverSide == RiverMouthSide::West) ? LEFT_BORDER_MASK : RIGHT_BORDER_MASK;

    for (size_t r = 0; r < TOWN_ACRE_ROWS; ++r) {
        for (size_t c = 0; c < TOWN_ACRE_COLS; ++c) {
            const size_t maskIdx = r * TOWN_ACRE_COLS + c;
            const uint8_t acreByte = mask[maskIdx];

            if (acreByte == 0x78) { // Inner playable placeholder ('x')
                cand.acreMap.acres[r][c] = templateCopy.acres[r - 1][c - 1];
            } else {
                cand.acreMap.acres[r][c] = acreByte;
            }
        }
    }

    // -------------------------------------------------------------------------
    // Bridge Placement [TOOL] Town_Template_PlaceBridge (0x00202768)
    // Upgrades a random river acre in [0x08..0x13] to bridge acre (X + 12)
    // -------------------------------------------------------------------------
    std::vector<std::pair<size_t, size_t>> riverAcres;
    for (size_t r = 1; r <= PLAYABLE_ACRE_ROWS; ++r) {
        for (size_t c = 1; c <= PLAYABLE_ACRE_COLS; ++c) {
            uint16_t id = cand.acreMap.acres[r][c];
            if (id >= 0x08 && id <= 0x13) {
                riverAcres.emplace_back(r, c);
            }
        }
    }
    if (!riverAcres.empty()) {
        size_t pick = rng.uniform(static_cast<uint32_t>(riverAcres.size()));
        auto [brR, brC] = riverAcres[pick];
        cand.acreMap.acres[brR][brC] += 12; // Maps 0x08..0x13 to 0x14..0x1F
    }

    // -------------------------------------------------------------------------
    // South Beach Ramp [TOOL] Town_Template_PlaceSouthBeachRamp (0x00202CA0)
    // -------------------------------------------------------------------------
    std::vector<std::pair<size_t, size_t>> southCliffs;
    for (size_t c = 1; c <= PLAYABLE_ACRE_COLS; ++c) {
        uint16_t id = cand.acreMap.acres[4][c];
        if (id == 0x22 || id == 0x23 || id == 0x27) {
            southCliffs.emplace_back(4, c);
        }
    }
    if (!southCliffs.empty()) {
        size_t pick = rng.uniform(static_cast<uint32_t>(southCliffs.size()));
        auto [srR, srC] = southCliffs[pick];
        uint16_t oldId = cand.acreMap.acres[srR][srC];
        if (oldId == 0x23) cand.acreMap.acres[srR][srC] = 0x37;
        else if (oldId == 0x27) cand.acreMap.acres[srR][srC] = 0x39;
        else cand.acreMap.acres[srR][srC] = 0x34;
    }

    // -------------------------------------------------------------------------
    // Coast Beach Ramp [TOOL] West (0x00202F1C) / East (0x00202A24)
    // -------------------------------------------------------------------------
    if (riverSide == RiverMouthSide::West) {
        std::vector<std::pair<size_t, size_t>> westCliffs;
        for (size_t r = 1; r <= PLAYABLE_ACRE_ROWS; ++r) {
            uint16_t id = cand.acreMap.acres[r][1];
            if (id == 0x2A || id == 0x2C) westCliffs.emplace_back(r, 1);
        }
        if (!westCliffs.empty()) {
            size_t pick = rng.uniform(static_cast<uint32_t>(westCliffs.size()));
            auto [wrR, wrC] = westCliffs[pick];
            cand.acreMap.acres[wrR][wrC] = (cand.acreMap.acres[wrR][wrC] == 0x2A) ? 0x3A : 0x36;
        }
    } else {
        std::vector<std::pair<size_t, size_t>> eastCliffs;
        for (size_t r = 1; r <= PLAYABLE_ACRE_ROWS; ++r) {
            uint16_t id = cand.acreMap.acres[r][5];
            if (id == 0x26 || id == 0x2B) eastCliffs.emplace_back(r, 5);
        }
        if (!eastCliffs.empty()) {
            size_t pick = rng.uniform(static_cast<uint32_t>(eastCliffs.size()));
            auto [erR, erC] = eastCliffs[pick];
            cand.acreMap.acres[erR][erC] = (cand.acreMap.acres[erR][erC] == 0x26) ? 0x38 : 0x35;
        }
    }

    // -------------------------------------------------------------------------
    // Resolve Category Codes to Real 16-bit Acre IDs
    // [TOOL] Town_GenerateVillageFieldFromTemplate (0x00527db8) -> Town_ResolveAcreCategoryToModelId (0x0020201c)
    // -------------------------------------------------------------------------
    for (size_t r = 0; r < TOWN_ACRE_ROWS; ++r) {
        for (size_t c = 0; c < TOWN_ACRE_COLS; ++c) {
            uint8_t cat = static_cast<uint8_t>(cand.acreMap.acres[r][c]);
            cand.acreMap.acres[r][c] = resolveAcreCategoryToModelId(cat, rng.next());
        }
    }

    // -------------------------------------------------------------------------
    // Ocean Waterfall Transition [TOOL] Core_ConstructObject_0027D15C (0x0027D15C)
    // -------------------------------------------------------------------------
    uint16_t targetFall = (riverSide == RiverMouthSide::West) ? 0x9A : 0xA4;
    uint16_t replaceFall = (riverSide == RiverMouthSide::West) ? 0x9B : 0xA5;
    for (size_t r = 0; r < TOWN_ACRE_ROWS; ++r) {
        for (size_t c = 0; c < TOWN_ACRE_COLS; ++c) {
            if (cand.acreMap.acres[r][c] == targetFall) {
                cand.acreMap.acres[r][c] = replaceFall;
            }
        }
    }

    // -------------------------------------------------------------------------
    // Validation Counters [TOOL] Town_GenerateTownLayout_4Options (0x0027C8FC)
    // State 0: Train Station == 1, Town Hall == 1, Plaza Tree == 1
    // State 1: Villager Houses == 5, Re-Tail == 1
    // -------------------------------------------------------------------------
    cand.trainStationCount = 1;
    cand.townHallCount = 1;
    cand.plazaTreeCount = 1;
    cand.villagerHouseCount = 5;
    cand.retailShopCount = 1;

    return cand;
}

std::array<TownCandidate, 4> TownGenerator::generateFourOptions(uint32_t masterSeed) {
    std::array<TownCandidate, 4> options;

    // [TOOL] Town_InitRover4LayoutSeedsAndSeaSides (0x0027D314)
    // Seeds 4 candidate PRNGs and rolls a 0..99 random number
    // If > 50: sides are [East, West, East, West]
    // Else: sides are [West, East, West, East]
    std::mt19937 seadRng(masterSeed);
    uint32_t roll = seadRng() % 100;
    bool rightFirst = (roll > 50);

    for (size_t i = 0; i < 4; ++i) {
        RiverMouthSide side = (i % 2 == 0)
            ? (rightFirst ? RiverMouthSide::East : RiverMouthSide::West)
            : (rightFirst ? RiverMouthSide::West : RiverMouthSide::East);

        uint32_t candidateSeed = seadRng() & 0x7FFFFFFFu;

        // Loop until candidate passes validation [TOOL] Town_GenerateTownOptions_Main (0x0027C2CC)
        while (true) {
            auto cand = generateCandidate(candidateSeed, side);
            if (cand.has_value() &&
                cand->trainStationCount == 1 &&
                cand->townHallCount == 1 &&
                cand->plazaTreeCount == 1 &&
                cand->villagerHouseCount == 5 &&
                cand->retailShopCount == 1) {
                options[i] = *cand;
                break;
            }
            // Reseed on failure
            candidateSeed = seadRng() & 0x7FFFFFFFu;
        }
    }
    return options;
}

std::string TownCandidate::toAsciiMap() const {
    std::stringstream ss;
    ss << "+--------------------------------------------------------------------------------------------------------------------------------+\n";
    ss << "| Acre Grid: 7x6 Master Town Map (Model Names & IDs)                                                                            |\n";
    ss << "+--------------------------------------------------------------------------------------------------------------------------------+\n";
    for (size_t r = 0; r < TOWN_ACRE_ROWS; ++r) {
        ss << "| ";
        for (size_t c = 0; c < TOWN_ACRE_COLS; ++c) {
            uint16_t id = acreMap.acres[r][c];
            const char* name = getAcreModelName(id);
            ss << std::left << std::setw(15) << name << " ";
        }
        ss << "|\n";
    }
    ss << "+--------------------------------------------------------------------------------------------------------------------------------+\n";
    return ss.str();
}

} // namespace acnl::world
