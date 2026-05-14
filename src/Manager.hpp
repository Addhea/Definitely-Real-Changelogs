#pragma once
#include <string>

namespace def_real {
	class ChangelogManager {
	public:
		static void show(std::string const& file);
		static void maybeShowStartup();
		static bool rollChance(int chance);
	};
}