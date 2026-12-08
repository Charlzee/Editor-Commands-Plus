// copied from this so ty:
// https://github.com/membercatcousin/gd-qol-editor/blob/stable/src/settings.hpp

#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline SettingCache<bool> outlineEditorLayer{"outline-EditorLayer"};
    inline SettingCache<bool> outlineSnapGrid{"outline-SnapGrid"};
    inline SettingCache<bool> autoUIEditorLayer{"autoUI-EditorLayer"};
    inline SettingCache<bool> movementDetectionEditorLayer{"movementDetection-EditorLayer"};
    inline SettingCache<bool> movementDetectionSplitPlayers{"movementDetection-SplitPlayers"};
    inline SettingCache<bool> isDev{"developer-TestStuff"};
}