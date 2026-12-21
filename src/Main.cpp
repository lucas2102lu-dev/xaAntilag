#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AntiLagLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if (Mod::get()->getSettingValue<bool>("enabled")) {
            // Trava em 60 FPS estaveis para o celular nao esquentar nem engasgar
            CCDirector::sharedDirector()->setAnimationInterval(1.0 / 60.0);

            // Desativa a atualizacao pesada do rastro do player sem sumir com o cenario
            if (m_player1 && m_player1->m_regularTrail) {
                m_player1->m_regularTrail->stopSystem();
            }
            if (m_player2 && m_player2->m_regularTrail) {
                m_player2->m_regularTrail->stopSystem();
            }
        }
    }
};
