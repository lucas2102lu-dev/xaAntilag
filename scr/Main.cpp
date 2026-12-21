#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AntiLagLayer, PlayLayer) {
    bool enabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (enabled()) {
            
            CCDirector::sharedDirector()->setAnimationInterval(1.0 / 60.0);

            
            if (m_player1) {
                if (m_player1->m_regularTrail) m_player1->m_regularTrail->setVisible(false);
                if (m_player1->m_waveTrail) m_player1->m_waveTrail->setVisible(false);
            }
            if (m_player2) {
                if (m_player2->m_regularTrail) m_player2->m_regularTrail->setVisible(false);
                if (m_player2->m_waveTrail) m_player2->m_waveTrail->setVisible(false);
            }
        }

        return true;
    }

    void postUpdate(float dt) {
        if (enabled()) {
            
            if (m_player1 && m_player1->m_regularTrail) m_player1->m_regularTrail->setVisible(false);
            if (m_player2 && m_player2->m_regularTrail) m_player2->m_regularTrail->setVisible(false);

            
            if (m_objectLayer) {
                for (auto* child : CCArrayExt<CCNode*>(m_objectLayer->getChildren())) {
                    if (typeinfo_cast<CCParticleSystem*>(child)) {
                        child->setVisible(false);
                    }
                }
            }
        }
        PlayLayer::postUpdate(dt);
    }
};
