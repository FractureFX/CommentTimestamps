#include <Geode/modify/CommentCell.hpp>

using namespace geode::prelude;

class $modify(MyCommentCell, CommentCell) {
	void loadFromComment(GJComment* comment) {
		CommentCell::loadFromComment(comment);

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

		auto likesPosY = likesLabel->getPositionY();
		
		auto isCompact = this->m_compactMode;
		auto normalTimestamp = comment->m_uploadDate;
		auto timestampUnix = comment->m_uploadDateUnix;

		auto localTime = geode::localtime(timestampUnix);
		auto formattedTime = fmt::format("{:%Y-%m-%d %H:%M:%S}", localTime);
		auto dateString = fmt::format("{} ({} ago)", formattedTime.c_str(), normalTimestamp);

		if (isCompact) {
			if (lvlIdBtn) {
				dateLabel->setString(formattedTime.c_str());
				dateLabel->setScale(0.35f);
			}
			else if (!lvlIdBtn) {
				dateLabel->setString(dateString.c_str());
				dateLabel->setPosition({280.f, likesPosY});
			}
		}
	}
};