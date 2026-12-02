#include <Geode/modify/CommentCell.hpp>

using namespace geode::prelude;

class $modify(MyCommentCell, CommentCell) {
	void loadFromComment(GJComment* comment) {
		CommentCell::loadFromComment(comment);

		auto Layer = this->getChildByType<CCLayer>(1);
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

		auto likesPosY = likesLabel->getPositionY();
		
		auto isCompact = this->m_compactMode;
		auto normalTimestamp = comment->m_uploadDate;
		auto timestampUnix = comment->m_uploadDateUnix;

		auto localTime = geode::localtime(timestampUnix);
		auto formattedTime = fmt::format("{:%Y-%m-%d %H:%M:%S}", localTime);
		auto dateString = fmt::format("{} ({} ago)", formattedTime.c_str(), normalTimestamp);

		dateLabel->setString(dateString.c_str());
		if (isCompact) {
			dateLabel->setPosition({280.f, likesPosY});
		}
	}
};