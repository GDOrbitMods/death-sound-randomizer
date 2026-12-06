#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <random>

using namespace geode::prelude;

// Creates the sounds folder automatically when the mod loads
$on_mod(Loaded) {
    auto soundsDir = Mod::get()->getSaveDir() / "sounds";
    if (!std::filesystem::exists(soundsDir)) {
        std::filesystem::create_directories(soundsDir);
    }
}

// Mutes the default Geometry Dash explosion sound
class $modify(FMODAudioEngine) {
    int playEffect(gd::string path, float speed, float unknown, float volume) {
        if (path == "explode_11.ogg") {
            return 0;
        }
        return FMODAudioEngine::playEffect(path, speed, unknown, volume);
    }
};

// Picks and plays a random sound when the player dies
class $modify(PlayerObject) {
    void playerDestroyed(bool noEffects) {
        PlayerObject::playerDestroyed(noEffects);

        // Prevents playing two sounds at once in dual mode
        if (noEffects) return;

        auto soundsDir = Mod::get()->getSaveDir() / "sounds";
        std::vector<std::filesystem::path> audioFiles;

        if (std::filesystem::exists(soundsDir)) {
            for (const auto& entry : std::filesystem::directory_iterator(soundsDir)) {
                auto ext = entry.path().extension().string();
                if (ext == ".mp3" || ext == ".wav" || ext == ".ogg") {
                    audioFiles.push_back(entry.path());
                }
            }
        }

        if (!audioFiles.empty()) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<size_t> dist(0, audioFiles.size() - 1);
            auto chosen = audioFiles[dist(rng)];

            FMODAudioEngine::sharedEngine()->playEffect(chosen.string());
        }
    }
};
