#pragma once
#include "Data.hpp"
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>

namespace def_real {
	class ChangelogPopup : public geode::Popup {
	public:
		static ChangelogPopup* create(PatchNote const& note);

	protected:
		bool init(PatchNote const& note);

	private:
		PatchNote m_note;
		void buildPopup();
		void onCloseButton(cocos2d::CCObject* sender);
	};
}