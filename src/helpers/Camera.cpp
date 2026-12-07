#include <Geode/Geode.hpp>
#include <Geode/cocos/CCDirector.h>
#include "helpers/Camera.hpp"

using namespace geode::prelude;

namespace cmds::helpers::camera {
    cocos2d::CCPoint getCameraCenter() {
        auto editor = LevelEditorLayer::get();
        auto winSize = CCDirector::get()->getWinSize();

        return editor->m_objectLayer->convertToNodeSpace(winSize / 2.f + CCPoint{0.f, 2.f});
    }
}