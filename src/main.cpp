#include <Geode/Geode.hpp>
#include <Geode/modify/LevelPage.hpp>

using namespace geode::prelude;

// ID del livello -> chiave dell'impostazione in mod.json
// Clubstep (14), ToE 2 (18) e Deadlocked (20) sono esclusi.
static char const* settingKey(int levelID) {
    switch (levelID) {
        case 1: return "stereo-madness";
        case 2: return "back-on-track";
        case 3: return "polargeist";
        case 4: return "dry-out";
        case 5: return "base-after-base";
        case 6: return "cant-let-go";
        case 7: return "jumper";
        case 8: return "time-machine";
        case 9: return "cycles";
        case 10: return "xstep";
        case 11: return "clutterfunk";
        case 12: return "theory-of-everything";
        case 13: return "electroman-adventures";
        case 15: return "electrodynamix";
        case 16: return "hexagon-force";
        case 17: return "blast-processing";
        case 19: return "geometrical-dominator";
        case 21: return "fingerdash";
        case 22: return "dash";
        default: return nullptr;
    }
}

// Nome della difficolta -> immagine usata dal gioco
static char const* frameName(std::string const& difficulty) {
    if (difficulty == "Easy") return "diffIcon_01_btn_001.png";
    if (difficulty == "Normal") return "diffIcon_02_btn_001.png";
    if (difficulty == "Hard") return "diffIcon_03_btn_001.png";
    if (difficulty == "Harder") return "diffIcon_04_btn_001.png";
    if (difficulty == "Insane") return "diffIcon_05_btn_001.png";
    if (difficulty == "Easy Demon") return "diffIcon_07_btn_001.png";
    if (difficulty == "Medium Demon") return "diffIcon_08_btn_001.png";
    return nullptr;
}

class $modify(LevelPage) {
    void updateDynamicPage(GJGameLevel* level) {
        LevelPage::updateDynamicPage(level);

        if (!level || !m_difficultySprite) return;

        auto key = settingKey(level->m_levelID.value());
        if (!key) return;

        auto name = frameName(Mod::get()->getSettingValue<std::string>(key));
        if (!name) return;

        if (auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name)) {
            m_difficultySprite->setDisplayFrame(frame);
        }
    }
};
