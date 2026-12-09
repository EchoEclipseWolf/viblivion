bool validPageText(const std::string& text, size_t maxBytes)
{
    return text.size() <= maxBytes && std::none_of(text.begin(), text.end(),
        [](unsigned char ch) { return ch < 32 || ch == 127; });
}

std::string encodeText(const std::string& text)
{
    static const char hex[] = "0123456789abcdef";
    std::string result;
    for (unsigned char c : text) { result += hex[c >> 4]; result += hex[c & 15]; }
    return result;
}

bool decodeText(const std::string& hex, std::string& out)
{
    if (hex.size() > 256 || hex.size() % 2) return false;
    for (size_t i = 0; i < hex.size(); i += 2) {
        unsigned byte;
        auto end = hex.data() + i + 2;
        auto result = std::from_chars(end - 2, end, byte, 16);
        if (result.ec != std::errc{} || result.ptr != end) return false;
        out.push_back(char(byte));
    }
    return validPageText(out, 128);
}

int VIB_MOD_CALL addPageRow(void* owner, const char* key, uint32_t kind, const char* label, const char* text, double fraction)
{
    if (!owner || !key || !validId(key) || !label || !text || kind > VIB_PAGE_TEXT ||
        !validPageText(label, 96) || !validPageText(text, kind == VIB_PAGE_TEXT ? 128 : 1024) ||
        !(fraction >= 0 && fraction <= 1)) return 0;
    auto& p = *static_cast<Package*>(owner);
    auto& page = p.page;
    if (p.state != State::Loading || page.rows.size() >= 128 || page.indices.count(key)) return 0;
    bool existing = p.settings.count(key) != 0;
    for (const auto& option : p.options) existing |= std::strcmp(key, scaleKeys[option.first]) == 0;
    if ((kind == VIB_PAGE_OPTION) != existing) return 0;
    if ((kind == VIB_PAGE_BUTTON || kind == VIB_PAGE_TEXT || kind == VIB_PAGE_SECTION) && !*label) return 0;
    MenuOption row{};
    row.key = key; row.label = label; row.kind = kind; row.text = text; row.fraction = fraction;
    if (kind == VIB_PAGE_TEXT) {
        auto& saved = textPreferences[p.id];
        if (auto it = saved.find(key); it != saved.end()) row.text = it->second;
    }
    page.indices.emplace(key, page.rows.size());
    page.rows.push_back(std::move(row));
    return 1;
}

int VIB_MOD_CALL addPageControl(void* owner, const char* key, const char* const* labels, uint32_t count)
{
    if (!owner || !key || count > 8 || (count != 0) != (labels != nullptr)) return 0;
    auto& p = *static_cast<Package*>(owner);
    auto it = p.settings.find(key);
    if (it == p.settings.end() || it->second.binding) return 0;
    auto& setting = it->second;
    if (count && count != 1u + (setting.maximum - setting.minimum) / setting.step) return 0;
    std::vector<std::string> names;
    for (uint32_t i = 0; i < count; ++i) {
        if (!labels[i] || !*labels[i] || !validPageText(labels[i], 64)) return 0;
        names.emplace_back(labels[i]);
    }
    if (!addPageRow(owner, key, VIB_PAGE_OPTION, "", "", 0)) return 0;
    setting.slider = count == 0;
    setting.segments = std::move(names);
    return 1;
}

int VIB_MOD_CALL updatePageRow(void* owner, const char* key, const char* text, double fraction)
{
    if (!owner || !key || !text || std::this_thread::get_id() != mainThread ||
        std::strlen(text) > 1024 || !(fraction >= 0 && fraction <= 1)) return 0;
    auto& page = static_cast<Package*>(owner)->page;
    auto* row = page.find(key);
    if (row && row->kind == VIB_PAGE_BUTTON) {
        if (!*text || !validPageText(text, 96)) return 0;
        if (row->label != text) { row->label = text; ++page.revision; }
        return 1;
    }
    if (!row || (row->kind != VIB_PAGE_STATUS && row->kind != VIB_PAGE_PROGRESS)) return 0;
    if (row->text != text || row->fraction != fraction) {
        row->text = text; row->fraction = fraction; ++page.revision;
    }
    return 1;
}

int VIB_MOD_CALL takePagePress(void* owner, const char* key)
{
    if (!owner || !key || std::this_thread::get_id() != mainThread) return 0;
    auto& presses = static_cast<Package*>(owner)->page.presses;
    auto it = presses.find(key);
    if (it == presses.end() || !it->second) return 0;
    --it->second;
    return 1;
}

const char* VIB_MOD_CALL pageText(void* owner, const char* key)
{
    if (!owner || !key || std::this_thread::get_id() != mainThread) return nullptr;
    auto* row = static_cast<Package*>(owner)->page.find(key);
    return row && row->kind == VIB_PAGE_TEXT ? row->text.c_str() : nullptr;
}
