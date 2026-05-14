#include "Popup.hpp"
#include <Geode/binding/ButtonSprite.hpp>
#include <algorithm>
#include <sstream>

using namespace geode::prelude;

namespace def_real {
	struct ChangelogRow {
		std::string text;
		float scale = 0.38f;
		float height = 13.f;
		float x = 0.f;
		bool centered = false;
		ccColor3B color = ccc3(255, 255, 255);
	};

	class ChangelogScrollLayer : public CCLayer {
	public:
		static ChangelogScrollLayer* create(CCSize const& size) {
			auto ret = new ChangelogScrollLayer();

			if (ret && ret->init(size)) {
				ret->autorelease();
				return ret;
			}
			delete ret;
			return nullptr;
		}

		bool init(CCSize const& size) {
			if (!CCLayer::init())
				return false;

			m_size = size;

			this->setContentSize(size);
			this->setTouchEnabled(true);

			auto backing = CCLayerColor::create(ccc4(0, 0, 0, 78), size.width, size.height);
			backing->setAnchorPoint(ccp(0.f, 0.f));
			backing->setPosition(ccp(0.f, 0.f));
			this->addChild(backing);

			auto stencil = CCLayerColor::create(ccc4(255, 255, 255, 255), size.width, size.height);
			stencil->setAnchorPoint(ccp(0.f, 0.f));
			stencil->setPosition(ccp(0.f, 0.f));

			m_clip = CCClippingNode::create(stencil);
			m_clip->setContentSize(size);
			m_clip->setAnchorPoint(ccp(0.f, 0.f));
			m_clip->setPosition(ccp(0.f, 0.f));
			this->addChild(m_clip);

			m_content = CCLayer::create();
			m_content->setAnchorPoint(ccp(0.f, 0.f));
			m_content->setPosition(ccp(0.f, 0.f));
			m_clip->addChild(m_content);

			return true;
		}

		void registerWithTouchDispatcher() override {
			CCDirector::sharedDirector()
				->getTouchDispatcher()
				->addTargetedDelegate(this, -130, true);
		}

		CCLayer* getContentLayer() const {
			return m_content;
		}

		void setContentHeight(float height) {
			m_contentHeight = std::max(height, m_size.height);
			m_content->setContentSize(CCSizeMake(m_size.width, m_contentHeight));
			m_content->setPositionY(this->topOffset());
		}

		bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
			auto point = this->convertTouchToNodeSpace(touch);

			if (!CCRectMake(0.f, 0.f, m_size.width, m_size.height).containsPoint(point))
				return false;

			m_touchStartY = point.y;
			m_contentStartY = m_content->getPositionY();
			m_dragging = true;

			return true;
		}

		void ccTouchMoved(CCTouch* touch, CCEvent*) override {
			if (!m_dragging)
				return;

			auto point = this->convertTouchToNodeSpace(touch);
			auto delta = point.y - m_touchStartY;

			this->setOffset(m_contentStartY + delta);
		}

		void ccTouchEnded(CCTouch*, CCEvent*) override {
			m_dragging = false;
		}

		void ccTouchCancelled(CCTouch*, CCEvent*) override {
			m_dragging = false;
		}

	private:
		CCSize m_size;
		CCLayer* m_content = nullptr;
		CCClippingNode* m_clip = nullptr;

		float m_contentHeight = 0.f;
		float m_touchStartY = 0.f;
		float m_contentStartY = 0.f;
		bool m_dragging = false;

		float topOffset() const {
			return std::min(0.f, m_size.height - m_contentHeight);
		}

		float bottomOffset() const {
			return 0.f;
		}

		void setOffset(float val) {
			auto clamped = std::clamp(val, this->topOffset(), this->bottomOffset());
			m_content->setPositionY(clamped);
		}
	};

	std::vector<std::string> wrapWords(std::string const& text, size_t limit) {
		std::vector<std::string> lines;
		std::istringstream stream(text);

		std::string word;
		std::string line;

		while (stream >> word) {
			if (line.empty()) {
				line = word;
				continue;
			}

			if (line.size() + word.size() + 1 > limit) {
				lines.push_back(line);
				line = word;
				continue;
			}

			line += " " + word;
		}

		if (!line.empty())
			lines.push_back(line);

		return lines;
	}

	void addGap(std::vector<ChangelogRow>& rows, float height) {
		rows.push_back(ChangelogRow {
			.text = "",
			.height = height
		});
	}

	void addCentered(
		std::vector<ChangelogRow>& rows,
		std::string const& text,
		float scale,
		float height,
		ccColor3B color
	) {
		rows.push_back(ChangelogRow {
			.text = text,
			.scale = scale,
			.height = height,
			.x = 0.f,
			.centered = true,
			.color = color
		});
	}

	void addHeader(std::vector<ChangelogRow>& rows, std::string const& text) {
		addGap(rows, 5.f);

		rows.push_back(ChangelogRow {
			.text = text,
			.scale = 0.48f,
			.height = 18.f,
			.x = 14.f,
			.centered = false,
			.color = ccc3(255, 220, 120)
		});

		addGap(rows, 2.f);
	}

	void addBullet(std::vector<ChangelogRow>& rows, std::string const& text) {
		auto lines = wrapWords(text, 62);

		if (lines.empty())
			return;

		rows.push_back(ChangelogRow {
			.text = "- " + lines.front(),
			.scale = 0.39f,
			.height = 13.f,
			.x = 18.f,
			.centered = false,
			.color = ccc3(255, 255, 255)
		});

		for (size_t i = 1; i < lines.size(); i++) {
			rows.push_back(ChangelogRow {
				.text = lines.at(i),
				.scale = 0.39f,
				.height = 13.f,
				.x = 30.f,
				.centered = false,
				.color = ccc3(255, 255, 255)
			});
		}

		addGap(rows, 3.f);
	}

	std::vector<ChangelogRow> makeRows(PatchNote const& note) {
		std::vector<ChangelogRow> rows;

		addCentered(
			rows,
			note.subtitle,
			0.39f,
			16.f,
			ccc3(225, 225, 225)
		);

		addGap(rows, 4.f);

		for (auto const& section : note.sections) {
			addHeader(rows, section.name);

			for (auto const& line : section.lines)
				addBullet(rows, line);
		}

		addGap(rows, 4.f);

		addCentered(
			rows,
			"Certified by absolutely nobody.",
			0.31f,
			14.f,
			ccc3(180, 180, 180)
		);

		return rows;
	}

	ChangelogPopup* ChangelogPopup::create(PatchNote const& note) {
		auto ret = new ChangelogPopup();

		if (ret && ret->init(note)) {
			ret->autorelease();
			return ret;
		}

		delete ret;
		return nullptr;
	}

	bool ChangelogPopup::init(PatchNote const& note) {
		m_note = note;

		if (!Popup::init(340.f, 235.f))
			return false;

		this->buildPopup();

		return true;
	}

	void ChangelogPopup::buildPopup() {
		auto title = CCLabelBMFont::create(m_note.title.c_str(), "bigFont.fnt");
		title->setPosition(ccp(170.f, 205.f));
		title->limitLabelWidth(285.f, 0.54f, 0.25f);
		m_mainLayer->addChild(title);

		auto scroll = ChangelogScrollLayer::create(CCSizeMake(300.f, 140.f));
		scroll->setPosition(ccp(20.f, 54.f));
		m_mainLayer->addChild(scroll);

		auto rows = makeRows(m_note);

		float contentHeight = 16.f;
		for (auto const& row : rows)
			contentHeight += row.height;

		contentHeight += 10.f;
		scroll->setContentHeight(contentHeight);

		auto content = scroll->getContentLayer();
		auto y = contentHeight - 10.f;

		for (auto const& row : rows) {
			if (!row.text.empty()) {
				auto label = CCLabelBMFont::create(row.text.c_str(), "chatFont.fnt");
				label->setColor(row.color);
				label->setScale(row.scale);

				if (row.centered) {
					label->setAnchorPoint(ccp(0.5f, 1.f));
					label->setPosition(ccp(150.f, y));
				}
				else {
					label->setAnchorPoint(ccp(0.f, 1.f));
					label->setPosition(ccp(row.x, y));
				}

				content->addChild(label);
			}

			y -= row.height;
		}

		auto btnMenu = CCMenu::create();
		btnMenu->setPosition(ccp(0.f, 0.f));
		m_mainLayer->addChild(btnMenu, 20);

		auto btnSprite = ButtonSprite::create(m_note.button.c_str());
		btnSprite->setScale(0.60f);

		auto btn = CCMenuItemSpriteExtra::create(
			btnSprite,
			this,
			menu_selector(ChangelogPopup::onCloseButton)
		);

		btn->setPosition(ccp(170.f, 25.f));
		btnMenu->addChild(btn);
	}

	void ChangelogPopup::onCloseButton(CCObject* sender) {
		this->onClose(sender);
	}
}