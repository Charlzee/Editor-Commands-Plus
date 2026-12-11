// copied from this so ty:
// https://github.com/membercatcousin/gd-qol-editor/blob/stable/src/settings.hpp

#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline ValueCache<int> outlineEditorLayer{"outline-EditorLayer", -1};
    inline ValueCache<bool> outlineSnapGrid{"outline-SnapGrid", true};

    inline ValueCache<int> autoUIEditorLayer{"autoUI-EditorLayer", -1};
    inline ValueCache<bool> autoUINameGroups{"autoUI-NameGroups", false};

    inline ValueCache<int> autoEventEditorLayer{"autoEvent-EditorLayer", -1};
    inline ValueCache<bool> autoEventSplitPlayers{"autoEvent-SplitPlayers", false};
    inline ValueCache<bool> autoEventNameGroups{"autoEvent-NameGroups", false};
}