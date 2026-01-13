#include "../headers/includes.h"

struct selectable_state_t
{
    float alpha;
    c_vec4 text;
};

bool selectable(std::string name, bool is_selected)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    selectable_state_t* state = gui->anim_container<selectable_state_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { gui->content_avail().x, SCALE(elements->selectable.height) };
    c_rect rect = { pos, pos + size };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool pressed = gui->button_behavior(rect, id, nullptr, nullptr);

    gui->easing(state->alpha, is_selected ? 1.f : 0.f, 7.f, static_easing);
    gui->easing(state->text, is_selected ? clr->white.Value : clr->text.Value, 24.f, dynamic_easing);

    draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->white, 0.0075f * state->alpha), SCALE(elements->dropdown.rounding));

    draw->text_clipped(window->DrawList, font->get(inter_medium, 12), rect.Min + SCALE(elements->selectable.padding), rect.Max, draw->get_clr(state->text), name.data(), 0, 0, { 0, 0.5 });

    return pressed;
}

struct dropdown_state_t
{
    bool open;
    float alpha;
    float arrow;
};

bool dropdown_ex(std::string name, std::string preview)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    dropdown_state_t* state = gui->anim_container<dropdown_state_t>(id);
    
    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = { gui->content_avail().x, SCALE(elements->dropdown.height) };
    c_rect rect = { pos, pos + size };
    c_rect inner = { rect.Min + SCALE(elements->dropdown.padding), rect.Max - SCALE(elements->dropdown.padding) };
    c_rect button = { inner.GetBL() - SCALE(0, elements->dropdown.button), inner.GetBR() };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool pressed = gui->button_behavior(button, id, nullptr, nullptr);

    if (pressed)
    {
        state->open = !state->open;
    }

    gui->easing(state->alpha, state->open ? 1.f : 0.f, 7.f, static_easing);
    gui->easing(state->arrow, state->open ? 180.f : 0.f, 24.f, dynamic_easing);

    draw->text_clipped(window->DrawList, font->get(inter_medium, 13), inner.Min, inner.Max, draw->get_clr(clr->white), name.data(), 0, 0, { 0, 0 });

    draw->rect_filled(window->DrawList, button.Min, button.Max, draw->get_clr(clr->widget), SCALE(elements->dropdown.rounding));

    draw->text_clipped(window->DrawList, font->get(inter_medium, 12), button.Min + SCALE(elements->dropdown.spacing), button.Max, draw->get_clr(clr->text), preview.data(), 0, 0, { 0, 0.5 });

    c_rect arrow = { button.GetTR() - c_vec2{ button.GetHeight(), 0 }, button.Max };

    draw->rotate_start(window->DrawList);
    draw->text_clipped(window->DrawList, font->get(icon_font, 7), arrow.Min, arrow.Max, draw->get_clr(clr->white), "K", 0, 0, { 0.5, 0.5 });
    draw->rotate_end(window->DrawList, state->arrow, arrow.GetCenter());

    if (gui->content_avail().y > 0)
    {
        draw->line(window->DrawList, rect.GetBL(), rect.GetBR(), draw->get_clr(clr->stroke));
    }

    if (state->alpha > 0)
    {
        gui->push_var(style_var_alpha, state->alpha * var->style.alpha);
        gui->push_var(style_var_window_padding, { 0, 0 });
        gui->push_var(style_var_item_spacing, { 0, 0 });

        gui->set_next_window_pos(button.GetBL() + SCALE(0, elements->dropdown.padding.y));
        gui->set_next_window_size({ button.GetWidth(), 0 });

        gui->begin(name + "##dropdown_window", nullptr, window_flags_no_decoration | window_flags_no_background | window_flags_no_saved_settings | window_flags_no_move | window_flags_always_auto_resize);
        {
            gui->set_window_focus();

            window = gui->get_window();
            rect = window->Rect();

            draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->widget), SCALE(elements->dropdown.rounding));

            if (!gui->is_window_hovered(0) && (gui->mouse_clicked(0) || GetIO().MouseWheel != 0))
            {
                state->open = false;
            }
        }

        return true;
    }

    return false;
}

void end_dropdown_ex()
{
    gui->end();
    gui->pop_var(3);
}

bool c_widgets::dropdown(std::string name)
{
    dropdown_t* data = &cfg->get<dropdown_t>(name);
    if (!data)
    {
        return false;
    }

    bool value_changed = false;

    if (dropdown_ex(data->name, data->variants[data->callback]))
    {
        for (int i = 0; i < data->variants.size(); ++i)
        {
            if (selectable(data->variants[i], data->callback == i))
            {
                data->callback = i;
                value_changed = true;
            }
        }

        end_dropdown_ex();
    }

    return value_changed;
}

bool c_widgets::multi_dropdown(std::string name)
{
    multi_dropdown_t* data = &cfg->get<multi_dropdown_t>(name);
    if (!data)
    {
        return false;
    }

    bool value_changed = false;

    std::string preview = "None";

	for (int i = 0; i < data->variants.size(); ++i) {

		if (data->callback[i])
		{
			if (preview == "None")
				preview = data->variants[i];
			else
				preview += (", ") + data->variants[i];
		}
	}

    if (dropdown_ex(data->name, preview))
    {
        for (int i = 0; i < data->variants.size(); ++i)
        {
            if (selectable(data->variants[i], data->callback[i]))
            {
                data->callback[i] = !data->callback[i];
                value_changed = true;
            }
        }

        end_dropdown_ex();
    }

    return value_changed;
}