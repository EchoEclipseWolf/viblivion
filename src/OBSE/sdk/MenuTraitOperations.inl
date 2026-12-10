// Included with the tile operations. The UI owns traits and fade timers.
void Trait(NativeMods::GameCall& c, Tile* tile)
{
    const std::string trait = c.text(1);
    if (trait.empty() || trait.size() > 255) return;
    auto id = Tile::TextToTrait(trait.c_str());
    auto* value = id >= Tile::eFirstTrait ? tile->GetValue(id) : nullptr;
    if (c.name == "ui.get") {
        if (!value) return;
        if (TileValue_IsNum(value)) c.add(value->GetFloat());
        else c.string(value->xString.m_data);
    } else if (c.name == "ui.set" && c.input.size() >= 3) {
        if (!value && c.id(3)) {
            if (!id && trait.size() > 1 && trait.front() == '_' && Tile::xTextTableUser.GetSize() < 10000)
                id = Tile::AddNewTrait(trait.c_str(), -1);
            if (id >= Tile::eFirstTrait) value = tile->GetOrCreateValue(id);
        }
        if (!value) return;
        if (std::holds_alternative<double>(c.input[2])) value->Set(float(c.number(2)));
        else value->Set(c.text(2));
        c.add(1);
    } else if (value && TileValue_IsNum(value)) {
        if (c.name == "ui.stopFade") {
            auto* active = tile->FindFadeControl(id);
            if (active) { InterfaceManager::ClearTimer(active); active->Terminate(); }
            c.add(active != nullptr);
        } else if (c.name == "ui.fade" && c.number(4) > 0) {
            tile->AddFadeControl(id, float(c.number(2)), float(c.number(3)), float(c.number(4)));
            c.add(tile->FindFadeControl(id) != nullptr);
        }
    }
}
