#include "Oblivion/Misc/Main.h"
#include "Oblivion/Interface/TileImage.h"
#include "../../../../sdk/native/include/viblivion_world_map.h"

namespace {
// Children of the world page share its visibility, menu fit and cursor coordinates.
// Resolve prefabs from the player's installed UI, without replacing map_menu.xml.
constexpr char playbackLayout[] = R"xml(
<rect name="path_controls">
    <locus> &true; </locus><depth> 160 </depth>
    <x> 646 </x><y> 22 </y><width> 470 </width><height> 78 </height>
    <rect name="path_toggle">
        <id> 8101 </id><target> &true; </target><locus> &true; </locus>
        <x> 0 </x><y> 32 </y><width> 38 </width><height> 44 </height><depth> 5 </depth>
        <text name="path_chevron">
            <justify> &center; </justify><x> 15 </x><y> -2 </y><depth> 3 </depth>
            <red> <copy src="parent()" trait="mouseover"/><mul> 100 </mul><add> 117 </add></red>
            <green> 59 </green><blue> 33 </blue>
        </text>
    </rect>
    <rect name="path_body">
        <locus> &true; </locus><depth> 2 </depth>
        <text name="path_title">
            <x> 148 </x><y> -1 </y><justify> &center; </justify>
            <red> 51 </red><green> 79 </green><blue> 142 </blue>
        </text>
        <text name="path_time">
            <x> 361 </x><y> 3 </y><font> 3 </font><justify> &center; </justify>
            <red> 117 </red><green> 59 </green><blue> 33 </blue>
        </text>
        <image name="path_play">
<include src="button_short.xml"/>
            <id> 8102 </id><x> 41 </x><y> 32 </y><user0> Play </user0><user2> 3 </user2>
        </image>
        <rect name="path_minus">
            <id> 8103 </id><target> &true; </target><locus> &true; </locus>
            <x> 151 </x><y> 32 </y><width> 38 </width><height> 44 </height>
            <text name="path_minus_text">
                <justify> &center; </justify><x> 16 </x><y> 4 </y><depth> 3 </depth><font> 3 </font>
                <red> <copy src="parent()" trait="mouseover"/><mul> 100 </mul><add> 117 </add></red>
                <green> 59 </green><blue> 33 </blue>
            </text>
        </rect>
        <text name="path_speed">
            <x> 218 </x><y> 36 </y><font> 3 </font><justify> &center; </justify>
            <red> 51 </red><green> 79 </green><blue> 142 </blue>
        </text>
        <rect name="path_plus">
            <id> 8104 </id><target> &true; </target><locus> &true; </locus>
            <x> 248 </x><y> 32 </y><width> 38 </width><height> 44 </height>
            <text name="path_plus_text">
                <justify> &center; </justify><x> 16 </x><y> 4 </y><depth> 3 </depth><font> 3 </font>
                <red> <copy src="parent()" trait="mouseover"/><mul> 100 </mul><add> 117 </add></red>
                <green> 59 </green><blue> 33 </blue>
            </text>
        </rect>
        <image name="path_timeline">
<include src="fill_bar.xml"/>
            <id> 8105 </id><target> &true; </target>
            <x> 287 </x><y> 35 </y><user1> 1 </user1>
        </image>
    </rect>
</rect>
)xml";

struct JournalPlayback {
    MapMenu* owner = nullptr;
    Tile *root = nullptr, *body = nullptr, *toggle = nullptr, *arrow = nullptr, *play = nullptr,
         *minus = nullptr, *plus = nullptr, *bar = nullptr, *title = nullptr, *time = nullptr, *speed = nullptr;
    unsigned frame = 0;
    int action = VIB_MAP_NONE;
    float fraction = 0;

    // Keep the original bevel and shadow at native scale by using both
    // ends of the journal button, omitting only its plain middle.
    static void button(Tile* target)
    {
        for (int side = 0; side < 2; ++side) {
            auto* tile = new TileImage;
            tile->Init(target, side ? "frame_right" : "frame_left", nullptr);
            tile->Set(Tile::eFilename, "Menus\\Shared\\shared_button_short_off.dds");
            tile->Set(Tile::eCropx, side ? 89 : 0);
            tile->Set(Tile::eWidth, 20);
            tile->Set(Tile::eHeight, 44);
            tile->Set(Tile::eX, 20 * side);
            tile->Set(Tile::eDepth, 1);
            tile->Set(Tile::eAlpha, 255);
        }
    }

    void attach(MapMenu* menu, Tile* layout)
    {
        owner = menu;
        root = layout->ReadXMLText("MapPlayback.xml", playbackLayout);
        if (!root) return;
        body = root->GetChildByName("path_body");
        toggle = root->GetChildByName("path_toggle");
        arrow = root->GetChildByName("path_chevron");
        play = root->GetChildByName("path_play");
        minus = root->GetChildByName("path_minus");
        plus = root->GetChildByName("path_plus");
        bar = root->GetChildByName("path_timeline");
        title = root->GetChildByName("path_title");
        time = root->GetChildByName("path_time");
        speed = root->GetChildByName("path_speed");
        if (!body || !toggle || !arrow || !play || !minus || !plus || !bar || !title || !time || !speed) {
            hide();
            root = nullptr;
            return;
        }
        if (auto* caption = play->GetChildByName("button_short_text"))
            caption->Set(Tile::eY, caption->GetFloat(Tile::eY) + 4.f);
        // At large UI scales the stock book extends above the screen.
        // Include both pages in the existing menu fit instead of measuring
        // just the bottom-anchored left page. Leave other layouts alone.
        auto* book = layout->GetParent() ? layout->GetParent()->GetParent() : nullptr;
        auto* page = layout->GetParent();
        auto* cover = page ? page->GetChildByName("map_page_2_extension") : nullptr;
        auto* journal = menu->GetMenuTile();
        if (InterfaceManager::QUIScale() > 1 && book && cover && journal &&
            (root->GetRealY() < 0 || root->GetRealX() + root->GetFloat(Tile::eWidth) > InterfaceManager::GetScreenWidth())) {
            const float w = cover->GetRealX() + cover->GetFloat(Tile::eWidth) - book->GetRealX();
            // Keep the row of page tabs clear of the lower HUD ribbons.
            const float h = book->GetFloat(Tile::eHeight) + 88.f;
            if (w > 0 && h > 0) {
                journal->Set(Tile::eWidth, w);
                journal->Set(Tile::eHeight, h);
                journal->Set(Tile::eX, (InterfaceManager::GetScreenWidth() - w) * .5f - book->GetFloat(Tile::eX));
                journal->Set(Tile::eY, (InterfaceManager::GetScreenHeight() - h) * .5f - book->GetFloat(Tile::eY));
                journal->SetNeedsUpdate(journal->GetNeedsUpdate() | 1);
            }
        }
        button(toggle);
        button(minus);
        button(plus);
        // A bare minus in XML is interpreted as a numeric value.
        if (auto* t = minus->GetChildByName("path_minus_text")) label(t, "-");
        if (auto* t = plus->GetChildByName("path_plus_text")) label(t, "+");
        root->UpdateChildren(false);
    }

    void hide()
    {
        root->Set(Tile::eVisible, 1);
        action = VIB_MAP_NONE;
    }

    void scrub()
    {
        // fill_bar.xml uses a 156 unit ribbon starting 23 units into its frame.
        const float x = JournalCursor(bar, true) - bar->GetRealX();
        fraction = x <= 25 ? 0.f : x >= 175 ? 1.f : (x - 23.f) / 156.f;
        action = VIB_MAP_SEEK;
    }

    bool press(MapMenu* menu, Tile* target, bool release)
    {
        if (menu != owner || !root || !target) return false;
        if (target == bar) { scrub(); return true; }
        if (release) {
            if (target == toggle) action = VIB_MAP_TOGGLE;
            else if (target == play) action = VIB_MAP_PLAY;
            else if (target == minus) action = VIB_MAP_SLOWER;
            else if (target == plus) action = VIB_MAP_FASTER;
            else return false;
            return true;
        }
        return false;
    }

    static void label(Tile* tile, const char* value, int trait = Tile::eString)
    {
        if (!tile) return;
        const char* old = tile->GetString(trait);
        if (!old || strcmp(old, value)) tile->Set(trait, value);
    }

    void update(const VibMapPlayback& state)
    {
        frame = Main::QFrameCount();
        root->Set(Tile::eVisible, 2);
        for (Tile* target : {toggle, minus, plus}) {
            const bool hover = target->GetFloat(Tile::eMouseOver) != 0;
            const char* image = hover ? "Menus\\Shared\\shared_button_short_on.dds"
                                      : "Menus\\Shared\\shared_button_short_off.dds";
            label(target->GetChildByName("frame_left"), image, Tile::eFilename);
            label(target->GetChildByName("frame_right"), image, Tile::eFilename);
        }
        body->Set(Tile::eVisible, state.expanded ? 2 : 1);
        label(arrow, state.expanded ? "<" : ">");
        if (!state.expanded) return;
        label(title, state.title);
        label(play, state.playing ? "Pause" : "Play", Tile::eUser0);
        play->Set(Tile::eUser1, state.duration_ms ? 2 : 1);
        char text[64];
        snprintf(text, sizeof(text), "%gx", state.speed);
        label(speed, text);
        unsigned a = state.position_ms / 1000, b = state.duration_ms / 1000;
        if (b < 3600)
            snprintf(text, sizeof(text), "%u:%02u / %u:%02u", a/60, a%60, b/60, b%60);
        else
            snprintf(text, sizeof(text), "%u:%02u:%02u / %u:%02u:%02u", a/3600, a/60%60, a%60, b/3600, b/60%60, b%60);
        label(time, text);
        bar->Set(Tile::eUser0, state.duration_ms ? float(state.position_ms) / state.duration_ms : 0.f);
    }
} playbackUI;
}

int MapMenu::Playback(const VibMapPlayback& state, float& seek)
{
    settingsui::MapView view{};
    if (!GetWorldMapView(view)) return VIB_MAP_NONE;
    auto* menu = static_cast<MapMenu*>(Tile::GetMenuByClass(Interface::eMapMenu)->GetMenu());
    if (!menu->pWorldMapWindow || !menu->pWorldMapWindow->GetParent()) return VIB_MAP_NONE;
    auto& ui = playbackUI;
    if (ui.owner != menu) {
        ui = {};
        ui.attach(menu, menu->pWorldMapWindow->GetParent());
    }
    if (!ui.root) return VIB_MAP_NONE;
    ui.update(state);
    seek = ui.fraction;
    int action = ui.action;
    ui.action = VIB_MAP_NONE;
    return action;
}
