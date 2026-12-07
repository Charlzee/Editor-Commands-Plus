#include <Geode/Geode.hpp>
#include <Geode/utils/casts.hpp>

using namespace geode::prelude;

enum class CustomCommands {
    TestButton = 1000
};

void TestButtonFunc() {
    FLAlertLayer::create(
        "Geode",
        "Hello World from my Custom Mod!",
        "OK"
    )->show();
};

#include <Geode/modify/EditorCommandsPopup.hpp>
class $modify(EditorCommandsPopup) {
    void onBuildWindowContent() {
        addCommandButton("adasdada", static_cast<EditorCommand>(CustomCommands::TestButton));
        EditorCommandsPopup::onBuildWindowContent();
    }

    void onCommand(CCObject* sender) {
        switch (sender->getTag()) {
            case static_cast<int>(CustomCommands::TestButton):
                TestButtonFunc();
                return;
        }
        
        EditorCommandsPopup::onCommand(sender);
    }
};
