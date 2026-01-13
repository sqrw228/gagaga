#include "../headers/includes.h"

struct config_button_state_t
{
    float load_text_size;
    c_vec4 button;
    c_vec4 text;
};

config_button_t c_widgets::config_button(int idx, std::string name, std::string created, bool loaded)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return { false, false, false };
    }

    c_id id = window->GetID(std::string(std::to_string(idx) + "##" + name).data());
    config_button_state_t* state = gui->anim_container<config_button_state_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { elements->child.width, SCALE(elements->config_button.height) };
    c_rect rect = { pos, pos + size };
    c_rect inner = { rect.Min + SCALE(elements->config_button.padding), rect.Max - SCALE(elements->config_button.padding) };
    
    float load_text_size = gui->text_size(font->get(inter_medium, 12), loaded ? "Loaded" : "Load").x + SCALE(elements->config_button.padding.x) * 2; 
    gui->easing(state->load_text_size, load_text_size, 24.f, dynamic_easing);

    c_rect button = { inner.GetTR() - c_vec2{ state->load_text_size, 0 }, inner.Max };

    c_rect del_rect = { button.GetTL() - SCALE(elements->config_button.padding.x + 15, 0), button.GetBL() - SCALE(elements->config_button.padding.x, 0) };
    c_rect import_rect = { del_rect.GetTL() - SCALE(elements->config_button.padding.x + 15, 0), del_rect.GetBL() - SCALE(elements->config_button.padding.x, 0) };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool pressed = gui->button_behavior(button, id, nullptr, nullptr);

    gui->easing(state->button, loaded ? clr->accent.Value : clr->widget.Value, 24.f, dynamic_easing);
    gui->easing(state->text, loaded ? clr->black.Value : clr->text.Value, 24.f, dynamic_easing);

    draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->child), SCALE(elements->config_button.rounding));

    draw->text_clipped(window->DrawList, font->get(inter_medium, 12), inner.Min, inner.Max, draw->get_clr(clr->white), name.data(), 0, 0, { 0, 0 });
    draw->text_clipped(window->DrawList, font->get(inter_medium, 12), inner.Min, inner.Max, draw->get_clr(clr->text), created.data(), 0, 0, { 0, 1 });

    draw->rect_filled(window->DrawList, button.Min, button.Max, draw->get_clr(state->button), SCALE(elements->config_button.button_rounding));
    draw->text_clipped(window->DrawList, font->get(inter_medium, 12), button.Min, button.Max, draw->get_clr(state->text), loaded ? "Loaded" : "Load", 0, 0, { 0.5, 0.5 });

    draw->text_clipped(window->DrawList, font->get(icon_font, 15), del_rect.Min, del_rect.Max, draw->get_clr(clr->accent), "M", 0, 0, { 0.5, 0.5 });
    draw->text_clipped(window->DrawList, font->get(icon_font, 15), import_rect.Min, import_rect.Max, draw->get_clr(clr->text), "N", 0, 0, { 0.5, 0.5 });

    bool import_pressed = import_rect.Contains(gui->mouse_pos()) && gui->mouse_clicked(0) && gui->is_window_hovered(0);
    bool delete_pressed = del_rect.Contains(gui->mouse_pos()) && gui->is_window_hovered(0) && gui->mouse_clicked(0);

    return { pressed, import_pressed, delete_pressed };
}

struct create_button_t
{

};

bool c_widgets::create_button(std::string name)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    create_button_t* state = gui->anim_container<create_button_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { gui->content_avail().x, SCALE(elements->config_text_field.size.y) };
    c_rect rect = { pos, pos + size };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool pressed = gui->button_behavior(rect, id, nullptr, nullptr);

    draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->accent), SCALE(elements->config_text_field.rounding));

    draw->text_clipped(window->DrawList, font->get(inter_medium, 13), rect.Min, rect.Max, draw->get_clr(clr->black), name.data(), 0, 0, { 0.5, 0.5 });
    
    return pressed;
}

struct tab_button_t 
{
    float width;
    float alpha;
    c_vec4 icon;
};

bool c_widgets::tab_button(std::string name, std::string icon, int tab)
{
    c_window* window = gui->get_window();
    if (window->SkipItems) 
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    tab_button_t* state = gui->anim_container<tab_button_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { state->width + SCALE(elements->tab_button.size.x), SCALE(elements->tab_button.size.y) };
    c_rect rect = { pos, pos + size };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool pressed = gui->button_behavior(rect, id, nullptr, nullptr);
    
    if (pressed) {
        var->gui.tab_stored = tab;
    }

    bool is_selected = var->gui.tab_current == tab && var->gui.tab_stored == tab;

    c_vec2 name_size = gui->text_size(font->get(inter_medium, 13), name.data()) + SCALE(elements->tab_button.spacing);
    gui->easing(state->width, is_selected ? name_size.x : 0.f, 24.f, dynamic_easing);
    gui->easing(state->alpha, is_selected ? 1.f : 0.f, 7.f, static_easing);
    gui->easing(state->icon, is_selected ? clr->accent.Value : clr->text.Value, 24.f, dynamic_easing);

    draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->widget, 0.5f + 0.5f * state->alpha), SCALE(elements->tab_button.rounding));

    draw->text_clipped(window->DrawList, font->get(icon_font, 16), rect.Min, rect.Min + SCALE(elements->tab_button.size), draw->get_clr(state->icon), icon.data(), 0, 0, { 0.5, 0.5 });

    draw->text_clipped(window->DrawList, font->get(inter_medium, 13), rect.Min + SCALE(elements->tab_button.size.x, 0), rect.Max, draw->get_clr(clr->white), name.data(), 0, 0, { 0, 0.5 });

    return pressed;
}