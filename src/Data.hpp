#pragma once
#include <Geode/Geode.hpp>
#include <optional>
#include <string>
#include <vector>

namespace def_real {
	struct PatchCategory {
		std::string name;
		std::vector<std::string> lines;
	};

	struct PatchFile {
		std::vector<std::string> titles;
		std::vector<std::string> subtitles;
		std::vector<std::string> buttons;
		std::vector<PatchCategory> categories;
	};

	struct PatchSection {
		std::string name;
		std::vector<std::string> lines;
	};

	struct PatchNote {
		std::string title;
		std::string subtitle;
		std::string button;
		std::vector<PatchSection> sections;
	};

	class ChangelogData {
	public:
		static std::optional<PatchFile> load(std::string const& name);
		static PatchNote build(PatchFile const& file, int maxLines);
	};
}