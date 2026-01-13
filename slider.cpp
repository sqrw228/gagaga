#include "../headers/includes.h"

struct slider_state_t
{
    float pos;
};

template <typename T>
bool slider_ex(std::string name, T* callback, T min, T max, std::string format)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    slider_state_t* state = gui->anim_container<slider_state_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { gui->content_avail().x, SCALE(elements->slider.height) };
    c_rect rect = { pos, pos + size };
    c_rect inner = { rect.Min + SCALE(elements->slider.padding), rect.Max - SCALE(elements->slider.padding) };
    c_rect button = { inner.GetBL() - SCALE(0, elements->slider.button), inner.GetBR() };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool held, pressed = gui->button_behavior(rect, id, nullptr, &held);

    float normalized = ImSaturate(( gui->mouse_pos().x - button.Min.x ) / button.GetWidth());

    if (held)
    {
        *callback = min + (max - min) * normalized;
    }

	gui->easing(state->pos, ImSaturate(static_cast<float>(*callback - min) / static_cast<float>(max - min)), 24.f, dynamic_easing);

    draw->text_clipped(window->DrawList, font->get(inter_medium, 13), inner.Min, inner.Max, draw->get_clr(clr->white), name.data(), 0, 0, { 0, 0 });

    char value_buf[64];
    gui->get_fmt(value_buf, callback, format);

    draw->text_clipped(window->DrawList, font->get(inter_medium, 13), inner.Min, inner.Max, draw->get_clr(clr->white), value_buf, 0, 0, { 1, 0 });

    draw->rect_filled(window->DrawList, button.Min, button.Max, draw->get_clr(clr->widget), SCALE(elements->slider.rounding));

    float width = button.GetWidth() * state->pos;
    width = ImClamp(width, SCALE(elements->slider.button), button.GetWidth());
    draw->rect_filled(window->DrawList, button.Min, button.Min + c_vec2{ width, SCALE(elements->slider.button) }, draw->get_clr(clr->accent), SCALE(elements->slider.rounding));

    c_vec2 circle_pos = { button.Min.x + width - SCALE(elements->slider.circle + elements->slider.spacing), button.GetCenter().y };
    draw->circle_filled(window->DrawList, circle_pos, SCALE(elements->slider.circle), draw->get_clr(clr->black));

    if (gui->content_avail().y > 0)
    {
        draw->line(window->DrawList, rect.GetBL(), rect.GetBR(), draw->get_clr(clr->stroke));
    }

    return held;
}

bool c_widgets::slider_int(std::string name)
{
    slider_int_t* data = &cfg->get<slider_int_t>(name);
    if (!data)
    {
        return false;
    }
    return slider_ex(data->name, &data->callback, data->min, data->max, data->format);
}

bool c_widgets::slider_float(std::string name)
{
    slider_float_t* data = &cfg->get<slider_float_t>(name);
    if (!data)
    {
        return false;
    }
    return slider_ex(data->name, &data->callback, data->min, data->max, data->format);
}