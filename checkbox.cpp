#include "../headers/includes.h"

struct checkbox_state_t
{
    c_vec4 text;
    float alpha;
    c_vec4 gear;
};

bool checkbox_ex(std::string name, bool* callback, bool warning, keybind_t* keybind_data, colorpicker_t* colorpicker_data)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    checkbox_state_t* state = gui->anim_container<checkbox_state_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { gui->content_avail().x, SCALE(elements->checkbox.height) };
    c_rect rect = { pos, pos + size };
    c_rect button = { rect.Max.x - SCALE(elements->checkbox.padding.x + elements->checkbox.button.x), rect.GetCenter().y - SCALE(elements->checkbox.button.y) / 2, rect.Max.x - SCALE(elements->checkbox.padding.x), rect.GetCenter().y + SCALE(elements->checkbox.button.y) / 2 };

    c_vec2 gear_size = gui->text_size(font->get(icon_font, 13), "B");
    c_rect keybind_rect = { button.GetTL() - SCALE(elements->checkbox.padding) - c_vec2{ gear_size.x, 0 }, button.GetBL() - SCALE(elements->checkbox.padding) };
    c_rect color_rect = keybind_data->enabled ? c_rect{ keybind_rect.GetTL() - SCALE(elements->checkbox.padding) - SCALE(elements->checkbox.color * 2, 0), keybind_rect.GetBL() - SCALE(elements->checkbox.padding) }
                        : c_rect{ button.GetTL() - SCALE(elements->checkbox.padding) - SCALE(elements->checkbox.color * 2, 0), button.GetBL() - SCALE(elements->checkbox.padding) };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool pressed;
    if (keybind_data->enabled && keybind_rect.Contains(gui->mouse_pos()) && gui->is_window_hovered(0))
    {
        gui->easing(state->gear, clr->white.Value, 24.f, dynamic_easing);
        pressed = false;
    }
    else if (colorpicker_data->enabled && color_rect.Contains(gui->mouse_pos()) && gui->is_window_hovered(0))
    {
        gui->easing(state->gear, clr->text.Value, 24.f, dynamic_easing);
        pressed = false;
    }
    else
    {
        gui->easing(state->gear, clr->text.Value, 24.f, dynamic_easing);
        pressed = gui->button_behavior(rect, id, nullptr, nullptr);
    }

    if (pressed)
    {
        *callback = !*callback;
    }

    gui->easing(state->alpha, *callback ? 1.f : 0.f, 24.f, dynamic_easing);
    gui->easing(state->text, *callback ? clr->white.Value : clr->text.Value, 24.f, dynamic_easing);

    if (warning)
    {
        draw->text_clipped(window->DrawList, font->get(icon_font, 13), rect.Min + SCALE(elements->checkbox.padding), rect.Max, draw->get_clr(clr->text), "C", 0, 0, { 0, 0.5 });
    }
    
    c_vec2 text_distance = warning ? SCALE(elements->checkbox.padding * 3.3f) : SCALE(elements->checkbox.padding); 
    draw->text_clipped(window->DrawList, font->get(inter_medium, 13), rect.Min + text_distance, rect.Max, draw->get_clr(state->text), name.data(), 0, 0, { 0, 0.5 });

    draw->rect_filled(window->DrawList, button.Min, button.Max, draw->get_clr(clr->widget), SCALE(elements->checkbox.button_rouding));
    draw->rect_filled(window->DrawList, button.GetCenter() - (button.GetSize() / 2) * state->alpha, button.GetCenter() + (button.GetSize() / 2) * state->alpha, draw->get_clr(clr->accent, state->alpha), SCALE(elements->checkbox.button_rouding));
  
    draw->circle_filled(window->DrawList, button.GetCenter(), SCALE(elements->checkbox.circle) * state->alpha, draw->get_clr(clr->black, state->alpha));

    if (gui->content_avail().y > 0)
    {
        draw->line(window->DrawList, rect.GetBL(), rect.GetBR(), draw->get_clr(clr->stroke));
    }

    if (keybind_data->enabled)
    {
        draw->text_clipped(window->DrawList, font->get(icon_font, 13), keybind_rect.Min, keybind_rect.Max, draw->get_clr(state->gear), "B", 0, 0, { 0.5, 0.5 });
        
        bool keybind_pressed = keybind_rect.Contains(gui->mouse_pos()) && gui->is_window_hovered(0) && gui->mouse_clicked(0);
        widgets->keybind(name + "##keybind", keybind_data, keybind_pressed, keybind_rect.Min);
    }

    if (colorpicker_data->enabled)
    {
        draw->circle_filled(window->DrawList, color_rect.GetCenter(), SCALE(elements->checkbox.color), draw->get_clr(colorpicker_data->color));
    
        bool colorpicker_pressed = color_rect.Contains(gui->mouse_pos()) && gui->is_window_hovered(0) && gui->mouse_clicked(0);
        widgets->colorpicker(name + "##colorpicker", colorpicker_data, colorpicker_pressed, color_rect.Min);
    }

    return pressed;
}

bool c_widgets::checkbox(std::string name)
{
    checkbox_t* data = &cfg->get<checkbox_t>(name);
    if (!data) 
    {
        return false;
    }
    return checkbox_ex(data->name, &data->callback, data->warning, &data->keybind, &data->colorpicker);
}