#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AntiLagLayer, PlayLayer) {
    bool enabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if (enabled()) {
            // Trava em 60 FPS estaveis para o celular nao esquentar nem engasgar
            CCDirector::sharedDirector()->setAnimationInterval(1.0 / 60.0);

            // Desativa rastros dos players
            if (m_player1) {
                if (m_player1->m_regularTrail) m_player1->m_regularTrail->setVisible(false);
                if (m_player1->m_waveTrail) m_player1->m_waveTrail->setVisible(false);
            }
            if (m_player2) {
                if (m_player2->m_regularTrail) m_player2->m_regularTrail->setVisible(false);
                if (m_player2->m_waveTrail) m_player2->m_waveTrail->setVisible(false);
            }
        }
    }

    void postUpdate(float dt) {
        if (enabled()) {
            if (m_player1 && m_player1->m_regularTrail) m_player1->m_regularTrail->setVisible(false);
            if (m_player2 && m_player2->m_regularTrail) m_player2->m_regularTrail->setVisible(false);

            if (m_objectLayer && m_objectLayer->getChildren()) {
                for (auto* child : CCArrayExt<CCNode>(m_objectLayer->getChildren())) {
                    if (typeinfo_cast<CCParticleSystem*>(child)) {
                        child->setVisible(false);
                    }
                }
            }
        }
        PlayLayer::postUpdate(dt);
    }
};
