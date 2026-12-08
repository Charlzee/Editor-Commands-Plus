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
    cmds::helpers::editor::createKeyframes(4, settings::outlineEditorLayer, settings::outlineSnapGrid);
}

class $modify(EditorCommandsPopup) {
    void onBuildWindowContent() {
        if (settings::isDev) {
            addCommandButton("Test Button", static_cast<EditorCommand>(CustomCommands::TestButton));
        }

        addCommandButton("Create Outline", static_cast<EditorCommand>(CustomCommands::CreateOutline));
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
            
        }
        
        EditorCommandsPopup::onCommand(sender);
    }
};
