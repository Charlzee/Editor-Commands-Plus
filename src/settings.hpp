// copied from this so ty:
// https://github.com/membercatcousin/gd-qol-editor/blob/stable/src/settings.hpp

#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline ValueCache<int> outlineEditorLayer{"outline-EditorLayer"};
    inline ValueCache<bool> outlineSnapGrid{"outline-SnapGrid"};

    inline ValueCache<int> autoUIEditorLayer{"autoUI-EditorLayer"};
    inline ValueCache<bool> autoUINameGroups{"autoUI-NameGroups", false};

    inline ValueCache<int> autoEventEditorLayer{"autoEvent-EditorLayer"};
    inline ValueCache<bool> autoEventSplitPlayers{"autoEvent-SplitPlayers"};
    inline ValueCache<bool> autoEventNameGroups{"autoEvent-NameGroups", false};
}