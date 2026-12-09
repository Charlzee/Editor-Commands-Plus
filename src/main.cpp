#include <Geode/Geode.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include "settings.hpp"
#include "helpers/Editor.hpp"

using namespace geode::prelude;

enum class CustomCommands {
    TestButton = 1000,
    CreateOutline = 1001,
    AutoUI = 1002,
    AutoEvent = 1003
};

void TestButtonFunc() {
    FLAlertLayer::create(
        "Extra Editor Commands",
        "Hello from Extra Editor Commands!",
        "OK"
    )->show();
};

void CreateOutline() {
    auto editor = LevelEditorLayer::get();
    cmds::editor::createKeyframes(4, settings::outlineEditorLayer, settings::outlineSnapGrid);

    Notification::create("Created outline!", NotificationIcon::Success, 2.f)->show();
}

void AutoUI() {
    auto editor = LevelEditorLayer::get();
    auto position = editor->m_editorUI->getGridSnappedPos(cmds::editor::getCameraCenter());

    int cameraId;
    int objectId;

    // setup camera guide (center)
    GameObject* cameraObj = editor->createObject(2016, position, true);
    if (settings::autoUINameGroups) {
        cameraId = cmds::editor::createNewGroupWithName("UI Center");
    } else {
        cameraId = cmds::editor::getNextFreeGroupID();
    }
    cameraObj->addToGroup(cameraId);

    // setup ui trigger
    EffectGameObject* uiObj = cmds::editor::createEffectObject(3613, position+CCPoint(0.f, 30.f), true);
    if (settings::autoUINameGroups) {
        objectId = cmds::editor::createNewGroupWithName("UI Objects");
    } else {
        objectId = cmds::editor::getNextFreeGroupID();
    }
    uiObj->setTargetID(objectId);
    uiObj->setTargetID2(cameraId);

    Notification::create(fmt::format("Camera Guide ID: {}\nUI Objects ID: {}", cameraId, objectId), NotificationIcon::Success, 4.f)->show();
}

class $modify(EditorCommandsPopup) {
    void onBuildWindowContent() {
        if (settings::isDev) {
            addCommandButton("Test Button", static_cast<EditorCommand>(CustomCommands::TestButton));
        }

        addCommandButton("Create Outline", static_cast<EditorCommand>(CustomCommands::CreateOutline));
        addCommandButton("Create New UI", static_cast<EditorCommand>(CustomCommands::AutoUI));
        EditorCommandsPopup::onBuildWindowContent();
    }

    void onCommand(CCObject* sender) {
        switch (sender->getTag()) {
            case static_cast<int>(CustomCommands::TestButton):
                TestButtonFunc();
                return;
            case static_cast<int>(CustomCommands::CreateOutline):
                CreateOutline();
                return;
            case static_cast<int>(CustomCommands::AutoUI):
                AutoUI();
                return;
            case static_cast<int>(CustomCommands::AutoEvent):
                return;
        }
        
        EditorCommandsPopup::onCommand(sender);
    }
};
