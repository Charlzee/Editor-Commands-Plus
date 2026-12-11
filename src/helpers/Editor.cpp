#include <Geode/Geode.hpp>
#include <Geode/cocos/CCDirector.h>
#include "helpers/Editor.hpp"

using namespace geode::prelude;

namespace cmds::editor {
    cocos2d::CCPoint getCameraCenter() {
        auto editor = LevelEditorLayer::get();
        auto winSize = CCDirector::get()->getWinSize();

        auto pos = editor->m_objectLayer->convertToNodeSpace(winSize / 2.f) + CCPoint(0.f, cmds::editor::getToolbarOffset());

        return pos;
    }

    float getToolbarOffset() {
        auto editor = LevelEditorLayer::get();
        auto offset = editor->m_editorUI->m_toolbarHeight / (editor->m_objectLayer->m_fScaleY * 2.f);

        return offset;
    }

    // these are just shortened forms of the original function
    EffectGameObject* createEffectObject(int id, cocos2d::CCPoint position, bool noUndo) {
        auto editor = LevelEditorLayer::get();
        EffectGameObject* obj = static_cast<EffectGameObject*>(editor->createObject(id, position, noUndo));

        return obj;
    }

    KeyframeGameObject* createKeyframeObject(cocos2d::CCPoint position, bool noUndo) {
        auto editor = LevelEditorLayer::get();
        KeyframeGameObject* obj = static_cast<KeyframeGameObject*>(editor->createObject(3032, position, noUndo));

        return obj;
    }

    int getNextFreeGroupID() {
        auto editor = LevelEditorLayer::get();
        int id = editor->getNextFreeGroupID(std::unordered_set<int>());

        return id;
    }

    void setIDName(int id, const std::string &name, int type) {
        auto editor = LevelEditorLayer::get();
        #if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_ANDROID)
            editor->m_levelSettings->setIDName(id, name, type);
        #else
            log::info("setIDName doesnt exist on the current platform");
        #endif
    }

    int createNewGroupWithName(const std::string &name, bool autoFix) {
        int id = cmds::editor::getNextFreeGroupID();
        if (autoFix) {
            cmds::editor::setIDName(id, fmt::format("{}_{}", name, id), 1);
        } else {
            cmds::editor::setIDName(id, name, 1);
        }

        return id;
    }

    // outline helper
    cocos2d::CCArray* createKeyframes(int amount, int editorLayer, bool snap) {
        auto editor = LevelEditorLayer::get();
        auto position = cmds::editor::getCameraCenter();
        
        if (snap) {
            position = editor->m_editorUI->getGridSnappedPos(position);
            log::debug("Snapped to {}", position);
        } else {
            log::debug("Snapping not enabled. position: {}", position);
        }
        
        auto thisAnim = editor->createNewKeyframeAnim()->getTag();
        
        auto offsets = [](int i) {
            float distance = 30.f;
            float x = 0.f;
            float y = 0.f;

            if (i % 4 == 1 || i % 4 == 2) {
                x = distance;
            };
            if (i % 4 < 2) {
                y = distance;
            };

            log::debug("Returning: {}", CCPoint{x, y});

            return CCPoint{x, y};
        };

        CCArray* baseArray = CCArray::create();
        for (int i = 0; i < amount; i++) {
            log::debug("Index: {}", i);

            auto currentObj = cmds::editor::createKeyframeObject(position + offsets(i), true);
            editor->removeKeyframe(currentObj); // fixes bugs with linking

            currentObj->m_keyframeGroup = thisAnim;
            currentObj->m_keyframeIndex = i;
            currentObj->m_previewArt = true;
            
            if (i == amount-1) {
                currentObj->m_closeLoop = true;
            }
            if (editorLayer > -1) {
                currentObj->m_editorLayer = editorLayer;
            }

            editor->addKeyframe(currentObj);
            baseArray->addObject(currentObj);
        }

        editor->groupStickyObjects(baseArray); // link controls
        
        return baseArray;
    }

}