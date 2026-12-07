#include <Geode/Geode.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include "settings.hpp"
#include "helpers/Camera.hpp"

using namespace geode::prelude;

enum class CustomCommands {
    TestButton = 1000,
    CreateOutline = 1001
};

void TestButtonFunc() {
    FLAlertLayer::create(
        "Extra Editor Commands",
        "Hello from Extra Editor Commands!",
        "OK"
    )->show();
};

// unfinished
void CreateOutline() {
    auto levelEditor = LevelEditorLayer::get();
    auto cameraCenter = cmds::helpers::camera::getCameraCenter();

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
