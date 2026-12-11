#include <Geode/Geode.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include "settings.hpp"
#include "helpers/Editor.hpp"

using namespace geode::prelude;

enum class CustomCommands {
    CreateOutline = 1000,
    AutoUI = 1001,
    AutoEvent = 1002,
    AutoKeyframe = 1003
};

void CreateOutline() {
    auto editor = LevelEditorLayer::get();
    cmds::editor::createKeyframes(4, settings::outlineEditorLayer, settings::outlineSnapGrid);

    Notification::create("Created outline.", NotificationIcon::Success, 2.f)->show();
}

void AutoUI() {
    auto editor = LevelEditorLayer::get();
    auto position = editor->m_editorUI->getGridSnappedPos(cmds::editor::getCameraCenter());

    int cameraId;
    int objectId;

    // setup camera guide (center)
    GameObject* cameraObj = editor->createObject(2016, position, true);
    if (settings::autoUIEditorLayer > -1) {
        cameraObj->m_editorLayer = settings::autoUIEditorLayer;
    }

    if (settings::autoUINameGroups) {
        cameraId = cmds::editor::createNewGroupWithName("UI Center");
    } else {
        cameraId = cmds::editor::getNextFreeGroupID();
    }
    cameraObj->addToGroup(cameraId);

    // setup ui trigger
    EffectGameObject* uiObj = cmds::editor::createEffectObject(3613, position+CCPoint(0.f, 30.f), true);
    if (settings::autoUIEditorLayer > -1) {
        uiObj->m_editorLayer = settings::autoUIEditorLayer;
    }

    if (settings::autoUINameGroups) {
        objectId = cmds::editor::createNewGroupWithName("UI Objects");
    } else {
        objectId = cmds::editor::getNextFreeGroupID();
    }
    uiObj->setTargetID(objectId);
    uiObj->setTargetID2(cameraId);

    Notification::create(fmt::format("Camera Guide ID: {}\nUI Objects ID: {}", cameraId, objectId), NotificationIcon::Success, 4.f)->show();
}

void AutoEvent() {
    auto editor = LevelEditorLayer::get();
    auto position = editor->m_editorUI->getGridSnappedPos(cmds::editor::getCameraCenter());

    struct Events {
        int id;
        std::string_view name;
    };

    constexpr std::array<Events, 6> ids = {{
        {69, "JumpPush"},
        {70, "JumpRelease"},
        {71, "LeftPush"},
        {72, "LeftRelease"},
        {73, "RightPush"},
        {74, "RightRelease"},
    }};

    auto createTriggers = [&](int player) {
        for (const auto& [id, name] : ids) {
            position -= CCPoint(0, 30);

            EventLinkTrigger* obj = static_cast<EventLinkTrigger*>(editor->createObject(3604, position, true));
            if (settings::autoEventEditorLayer > -1) {
                obj->m_editorLayer = settings::autoEventEditorLayer;
            }

            obj->m_eventIDs = {id};
            obj->m_extraID2 = player;
            if (settings::autoEventNameGroups) {
                if (player == 0) {
                    obj->m_targetGroupID = cmds::editor::createNewGroupWithName(fmt::format("{}", name));
                } else {
                    obj->m_targetGroupID = cmds::editor::createNewGroupWithName(fmt::format("Player{}{}", player, name));
                }
            } else {
                obj->m_targetGroupID = cmds::editor::getNextFreeGroupID();
            }
        }
    };

    if (settings::autoEventSplitPlayers) {
        createTriggers(1);
        createTriggers(2);
        Notification::create("Created event triggers for P1 and P2.", NotificationIcon::Success, 2.f)->show();
    } else {
        createTriggers(0);
        Notification::create("Created event triggers.", NotificationIcon::Success, 2.f)->show();
    }
}

//TODO: this
void AutoKeyframe() {
    auto editor = LevelEditorLayer::get();
    
}

class $modify(EditorCommandsPopup) {
    void onBuildWindowContent() {
        addCommandButton("Create Outline", static_cast<EditorCommand>(CustomCommands::CreateOutline));
        addCommandButton("Create New UI", static_cast<EditorCommand>(CustomCommands::AutoUI));
        addCommandButton("Create Player Event Triggers", static_cast<EditorCommand>(CustomCommands::AutoEvent));
        EditorCommandsPopup::onBuildWindowContent();
    }

    void onCommand(CCObject* sender) {
        switch (sender->getTag()) {
            case static_cast<int>(CustomCommands::CreateOutline):
                CreateOutline();
                return;
            case static_cast<int>(CustomCommands::AutoUI):
                AutoUI();
                return;
            case static_cast<int>(CustomCommands::AutoEvent):
                AutoEvent();
                return;
            case static_cast<int>(CustomCommands::AutoKeyframe):
                log::warn("not added yet");
                return;
        }
        
        EditorCommandsPopup::onCommand(sender);
    }
};
