#pragma once
#include <Geode/Geode.hpp>

namespace cmds::helpers::editor {
    cocos2d::CCPoint getCameraCenter();
    float getToolbarOffset();
    cocos2d::CCArray* createKeyframes(int amount, int editorLayer, bool snap);
}