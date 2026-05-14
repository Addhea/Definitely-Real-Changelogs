#include "Data.hpp"
#include <Geode/utils/file.hpp>
#include <algorithm>
#include <random>

using namespace geode::prelude;

namespace def_real {
	std::mt19937& DRandom() {
		static std::mt19937 engine { std::random_device{}() };
		return engine;
	}

	std::string pickString(std::vector<std::string> const& vals, std::string fallback) {
		if (vals.empty())
			return fallback;

		std::uniform_int_distribution<size_t> dist(0, vals.size() - 1);
		return vals.at(dist(DRandom()));
	}

	std::vector<std::string> readStringArray(matjson::Value const& obj, char const* key) {
		std::vector<std::string> strings;

		auto mVal = obj.get(key);
		if (!mVal)
			return strings;

		auto val = mVal.unwrap();
		if (!val.isArray())
			return strings;

		auto mArr = val.asArray();
		if (!mArr)
			return strings;

		for (auto const& entry : mArr.unwrap()) {
			if (!entry.isString())
				continue;

			auto mStr = entry.asString();
			if (!mStr)
				continue;

			auto str = mStr.unwrap();
			if (!str.empty())
				strings.push_back(str);
		}

		return strings;
	}

	std::optional<PatchCategory> readCategory(matjson::Value const& val) {
		if (!val.isObject())
			return std::nullopt;

		auto mName = val.get("name");
		if (!mName)
			return std::nullopt;

		auto nVal = mName.unwrap();
		if (!nVal.isString())
			return std::nullopt;

		auto mNameStr = nVal.asString();
		if (!mNameStr)
			return std::nullopt;

		auto name = mNameStr.unwrap();
		auto lines = readStringArray(val, "lines");

		if (name.empty() || lines.empty())
			return std::nullopt;

		return PatchCategory {
			.name = name,
			.lines = lines
		};
	}

	std::vector<PatchCategory> readCategories(matjson::Value const& obj) {
		std::vector<PatchCategory> cats;

		auto mVal = obj.get("categories");
		if (!mVal)
			return cats;

		auto val = mVal.unwrap();
		if (!val.isArray())
			return cats;

		auto mArr = val.asArray();
		if (!mArr)
			return cats;

		for (auto const& entry : mArr.unwrap()) {
			auto cat = readCategory(entry);
			if (cat)
				cats.push_back(cat.value());
		}

		return cats;
	}

	std::optional<PatchFile> ChangelogData::load(std::string const& name) {
		auto path = Mod::get()->getResourcesDir() / fmt::format("{}.json", name);

		auto mText = file::readString(path);
		if (!mText) {
			log::warn("Failed to read changelog file '{}'", path.string());
			return std::nullopt;
		}

		auto mRoot = matjson::parse(mText.unwrap());
		if (!mRoot) {
			log::warn("Failed to parse changelog JSON '{}'", path.string());
			return std::nullopt;
		}

		auto root = mRoot.unwrap();
		if (!root.isObject())
			return std::nullopt;

		PatchFile file {
			.titles = readStringArray(root, "titles"),
			.subtitles = readStringArray(root, "subtitles"),
			.buttons = readStringArray(root, "buttons"),
			.categories = readCategories(root)
		};

		if (file.categories.empty())
			return std::nullopt;

		return file;
	}

	PatchNote ChangelogData::build(PatchFile const& file, int maxLines) {
		auto title = pickString(file.titles, "Geometry Dash Update");
		auto subtitle = pickString(file.subtitles, "Totally Real Patch Notes");
		auto button = pickString(file.buttons, "Thanks Rob");

		auto cats = file.categories;
		std::shuffle(cats.begin(), cats.end(), DRandom());

		std::vector<PatchSection> sections;
		auto remaining = std::max(1, maxLines);

		for (auto cat : cats) {
			if (remaining <= 0)
				break;

			auto lines = cat.lines;
			if (lines.empty())
				continue;

			std::shuffle(lines.begin(), lines.end(), DRandom());

			auto count = std::min<int>(remaining, std::min<int>(3, lines.size()));
			if (count <= 0)
				continue;

			PatchSection section {
				.name = cat.name
			};

			for (auto i = 0; i < count; i++) {
				section.lines.push_back(lines.at(i));
				remaining--;
			}

			sections.push_back(section);
		}

		return PatchNote {
			.title = title,
			.subtitle = subtitle,
			.button = button,
			.sections = sections
		};
	}
}