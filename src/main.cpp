#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <random>

using namespace geode::prelude;

// Creates the sounds folder and hooks the "Open Folder" settings button
$on_mod(Loaded) {
    auto soundsDir = Mod::get()->getSaveDir() / "sounds";
    (void)file::createDirectoryAll(soundsDir);

    SettingChangedEventV3(Mod::get(), "open-folder").listen([soundsDir](std::shared_ptr<SettingV3>) {
        file::openFolder(soundsDir);
    }).leak();
}

// Mutes the default Geometry Dash explosion sound if enabled in settings
class $modify(FMODAudioEngine) {
    int playEffect(ZStringView path, float speed, float unknown, float volume) {
        if (Mod::get()->getSettingValue<bool>("enabled") &&
            Mod::get()->getSettingValue<bool>("mute-default") &&
            path == "explode_11.ogg") {
            return 0;
        }
        return FMODAudioEngine::playEffect(path, speed, unknown, volume);
    }
};

// Picks and plays a random sound when the player dies
class $modify(PlayerObject) {
    void playerDestroyed(bool noEffects) {
        PlayerObject::playerDestroyed(noEffects);

        if (!Mod::get()->getSettingValue<bool>("enabled")) return;
        if (noEffects) return;

        auto soundsDir = Mod::get()->getSaveDir() / "sounds";
        std::vector<std::string> audioFiles;

        if (auto res = file::readDirectory(soundsDir)) {
            for (const auto& entry : *res) {
                auto ext = entry.extension();
                if (ext == ".mp3" || ext == ".wav" || ext == ".ogg") {
                    audioFiles.push_back(entry.string());
                }
            }
        }

        if (!audioFiles.empty()) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<size_t> dist(0, audioFiles.size() - 1);
            auto chosen = audioFiles[dist(rng)];

            FMODAudioEngine::sharedEngine()->playEffect(chosen);
        }
    }
};


