#include "Manager.hpp"
#include "Data.hpp"
#include "Popup.hpp"
#include <Geode/Geode.hpp>
#include <algorithm>
#include <random>

using namespace geode::prelude;

namespace def_real {
	bool startupShown = false;

	std::mt19937& mRandom() {
		static std::mt19937 engine { std::random_device{}() };
		return engine;
	}

	int settingInt(char const* key, int fallback) {
		try {
			return static_cast<int>(Mod::get()->getSettingValue<int64_t>(key));
		}
		catch (...) {
			return fallback;
		}
	}

	bool settingBool(char const* key, bool fallback) {
		try {
			return Mod::get()->getSettingValue<bool>(key);
		}
		catch (...) {
			return fallback;
		}
	}

	bool ChangelogManager::rollChance(int chance) {
		if (chance <= 0)
			return false;

		if (chance >= 100)
			return true;

		std::uniform_int_distribution<int> dist(1, 100);
		return dist(mRandom()) <= chance;
	}

	void ChangelogManager::show(std::string const& file) {
		auto data = ChangelogData::load(file);

		if (!data && file != "manual")
			data = ChangelogData::load("manual");

		if (!data) {
			FLAlertLayer::create(
				"Definitely Real Changelogs",
				"Patch notes failed to load.\n\nThis is prob RobTop's fault ngl.",
				"Of Course"
			)->show();

			return;
		}

		auto maxLines = std::clamp(settingInt("notes-per-popup", 10), 3, 24);
		auto note = ChangelogData::build(data.value(), maxLines);

		ChangelogPopup::create(note)->show();
	}

	void ChangelogManager::maybeShowStartup() {
		if (startupShown)
			return;

		startupShown = true;

		if (!settingBool("show-on-startup", true))
			return;

		auto chance = std::clamp(settingInt("startup-chance", 40), 0, 100);
		if (!rollChance(chance))
			return;

		show("startup");
	}
}