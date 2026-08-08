#include <Geode/modify/GJScoreCell.hpp>

using namespace geode::prelude;

bool shouldExclude() {
	// mod settings
	if (!Mod::get()->getSettingValue<bool>("enabled")) return true;
	// raydeeux.playercolorgradientleaderboards/dont-add-gradient
	// ignores the user flag if type inherits from LeaderboardsLayer
	if (CCScene::get()->getUserFlag("dont-add-gradient"_spr) && !CCScene::get()->getChildByType<LeaderboardsLayer>(0)) return true;
	return false;
}

class $modify(MyGJScoreCell, GJScoreCell) {

	void loadFromScore(GJUserScore* score) {
		GJScoreCell::loadFromScore(score);
		addOnEnterCallback([this] {
			if (shouldExclude()) return;
			addGradientBackground();
		});
	}

	void addGradientBackground() {
		if (!m_backgroundLayer || !m_score) return;
		GameManager* gm = GameManager::get();
		const cocos2d::ccColor3B pc = gm->colorForIdx(m_score->m_color1);
		const cocos2d::ccColor3B pc2 = gm->colorForIdx(m_score->m_color2);

		const int opacityP1 = std::clamp<int>(Mod::get()->getSettingValue<int>("gradientOpacityP1"), 0, 255);
		const int opacityP2 = std::clamp<int>(Mod::get()->getSettingValue<int>("gradientOpacityP2"), 0, 255);

		CCLayerGradient* background = CCLayerGradient::create(ccColor4B{pc.r, pc.g, pc.b, static_cast<GLubyte>(opacityP1)}, ccColor4B{pc2.r, pc2.g, pc2.b, static_cast<GLubyte>(Mod::get()->getSettingValue<bool>("showPlayerColor2") ? static_cast<GLubyte>(opacityP2) : 0)});
		background->setAnchorPoint({.5, .5});
		background->setContentSize(m_backgroundLayer->getContentSize());

		const float angle = CC_DEGREES_TO_RADIANS(std::clamp<int>(Mod::get()->getSettingValue<int>("gradientAngle"), 0, 359));
		background->setVector(CCPoint{std::sinf(angle), std::cosf(angle)});

		if (Mod::get()->getSettingValue<bool>("showPlayerColorGlow") && m_score->m_special == 2 && m_score->m_color3 > -1) {
			m_backgroundLayer->setColor(gm->colorForIdx(m_score->m_color3));
			background->setScaleX(.975f);
		}

		m_backgroundLayer->addChild(background);
	}
};