#include <Geode/modify/CommentCell.hpp>

using namespace geode::prelude;

class $modify(MyCommentCell, CommentCell) {
	void loadFromComment(GJComment* comment) {
		CommentCell::loadFromComment(comment);

		auto is12hr = Mod::get()->getSettingValue<bool>("use12hr");
		auto isOtherDate = Mod::get()->getSettingValue<bool>("otherDateformat");
		auto isOgTimeDisabled = Mod::get()->getSettingValue<bool>("ogTimeDisabled");

		auto Layer = this->m_mainLayer;
		if (!Layer) {
			return;
		}
		auto dateLabel = static_cast<CCLabelBMFont*>(
    		Layer->getChildByID("date-label")
		);
		if (!dateLabel) {
			return;
		}
		auto likesLabel = Layer->getChildByID("likes-label");
		if (!likesLabel) {
			return;
		}
		auto mainMenu = Layer->getChildByID("main-menu");
		if (!mainMenu) {
			return;
		}
		auto lvlIdBtn = mainMenu->getChildByID("level-id-button");
		auto delBtn = mainMenu->getChildByID("delete-button");

		auto likesPosY = likesLabel->getPositionY();
		
		auto isCompact = this->m_compactMode;
		auto normalTimestamp = comment->m_uploadDate;
		auto timestampUnix = comment->m_uploadDateUnix;

		auto localTime = geode::localtime(timestampUnix);

		auto time12hr = fmt::format("{:%I:%M:%S %p}", localTime);
		auto time24hr = fmt::format("{:%H:%M:%S}", localTime);

		auto dateMDY = fmt::format("{:%m/%d/%Y}", localTime);
		auto dateUniv = fmt::format("{:%Y-%m-%d}", localTime);

		auto finalDate = isOtherDate ? dateMDY : dateUniv;
		auto finalTime = is12hr ? time12hr : time24hr;

		auto relativeTime = isOgTimeDisabled ? "" : fmt::format(" ({} ago)", normalTimestamp);

		auto finalFormat = fmt::format("{} {}{}", finalDate, finalTime, relativeTime);
		auto finalFormatForIdBtn = fmt::format("{} {}", finalDate, finalTime);

		if (isCompact) {
			if (lvlIdBtn || delBtn) {
				dateLabel->setString(finalFormatForIdBtn.c_str());
				dateLabel->setScale(0.35f);
			}
			else {
				dateLabel->setString(finalFormat.c_str());
				dateLabel->setPosition({280.f, likesPosY});
			}
		}
		else {
			dateLabel->setString(finalFormat.c_str());
		}
	}
};