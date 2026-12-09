#pragma once
#include <Geode/Geode.hpp>

namespace cmds::editor {
    cocos2d::CCPoint getCameraCenter();
    float getToolbarOffset();

    int getNextFreeGroupID();
    void setIDName(int id, const std::string &name, int type);
    int createNewGroupWithName(const std::string &name, bool autoFix = true);

    cocos2d::CCArray* createKeyframes(int amount, int editorLayer, bool snap);
    EffectGameObject* createEffectObject(int id, cocos2d::CCPoint position, bool noUndo);
}