#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AntiLagLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if (Mod::get()->getSettingValue<bool>("enabled")) {
            CCDirector::sharedDirector()->setAnimationInterval(1.0 / 60.0);

            if (m_player1 && m_player1->m_regularTrail) {
                m_player1->m_regularTrail->setVisible(false);
            }
            if (m_player2 && m_player2->m_regularTrail) {
                m_player2->m_regularTrail->setVisible(false);
            }
        }
    }
};
