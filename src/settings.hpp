// copied from this so ty:
// https://github.com/membercatcousin/gd-qol-editor/blob/stable/src/settings.hpp

#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline SettingCache<int> outlineEditorLayer{"outline-EditorLayer"};
    inline SettingCache<bool> outlineSnapGrid{"outline-SnapGrid"};

    inline SettingCache<int> autoUIEditorLayer{"autoUI-EditorLayer"};
    inline SettingCache<bool> autoUINameGroups{"autoUI-NameGroups"};

    inline SettingCache<int> autoEventEditorLayer{"autoEvent-EditorLayer"};
    inline SettingCache<bool> autoEventSplitPlayers{"autoEvent-SplitPlayers"};
    inline SettingCache<bool> autoEventNameGroups{"autoEvent-NameGroups"};

    inline SettingCache<bool> isDev{"developer-TestStuff"}; // this does basically nothing rn
}