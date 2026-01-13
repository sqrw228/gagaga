#include "../headers/includes.h"

bool input_rgb_hex(const char* label, ImVec4* color) {

    char buf[10];
    bool alpha = false;

    if (alpha)
        snprintf(buf, sizeof(buf), "#%02X%02X%02X%02X",
            (int)(color->x * 255.0f),
            (int)(color->y * 255.0f),
            (int)(color->z * 255.0f),
            (int)(color->w * 255.0f));
    else
        snprintf(buf, sizeof(buf), "#%02X%02X%02X",
            (int)(color->x * 255.0f),
            (int)(color->y * 255.0f),
            (int)(color->z * 255.0f));

    bool value_changed = widgets->hex_editor(label, buf, sizeof(buf));

    if (value_changed)
    {
        if (buf[0] != '#')
        {
            memmove(buf + 1, buf, sizeof(buf) - 2);
            buf[0] = '#';
        }

        for (int i = 1; i < sizeof(buf) - 1; ++i)
        {
            if (buf[i] == '\0' || !isxdigit(buf[i]))
            {
                buf[i] = 'F';
            }
        }

        if (alpha && strlen(buf) < 9)
        {
            for (int i = strlen(buf); i < 9; ++i)
                buf[i] = 'F';
            buf[9] = '\0';
        }
        else if (!alpha && strlen(buf) < 7)
        {
            for (int i = strlen(buf); i < 7; ++i)
                buf[i] = 'F';
            buf[7] = '\0';
        }

        int r, g, b, a = 255;
        if (alpha)
            sscanf(buf, "#%02X%02X%02X%02X", &r, &g, &b, &a);
        else
            sscanf(buf, "#%02X%02X%02X", &r, &g, &b);

        color->x = r / 255.0f;
        color->y = g / 255.0f;
        color->z = b / 255.0f;
        color->w = a / 255.0f;
    }

    return value_changed;
}

struct hue_editor_state_t
{
    float pos;
};

bool hue_editor(std::string name, float* h)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    hue_editor_state_t* state = gui->anim_container<hue_editor_state_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = SCALE(elements->hue_editor.size);
    c_rect rect = { pos, pos + size };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool held, pressed = gui->button_behavior(rect, id, nullptr, &held);

    float normalized = ImSaturate(( gui->mouse_pos().y - rect.Min.y ) / rect.GetHeight());

    if (held) {
        *h = normalized;
    }

    gui->easing(state->pos, *h, 24.f, dynamic_easing);

    const ImColor col_hues[7] = { ImColor(255, 0, 0), ImColor(255, 255, 0), ImColor(0, 255, 0), ImColor(0, 255, 255), ImColor(0, 0, 255), ImColor(255, 0, 255), ImColor(255, 0, 0) };

    for (int i = 0; i < 6; ++i) {
        float rounding = (i == 0) || (i == 5) ? SCALE(elements->hue_editor.rounding) : 0;
        draw_flags flags = (i == 0) ? draw_flags_round_corners_top : (i == 5) ? draw_flags_round_corners_bottom : 0;
        draw->rect_filled_multi_color(window->DrawList, ImVec2(rect.Min.x, roundf(rect.Min.y + i * (rect.GetHeight() / 6))), ImVec2(rect.Max.x, roundf(rect.Min.y + (i + 1) * (rect.GetHeight() / 6))), draw->get_clr(col_hues[i]), draw->get_clr(col_hues[i]), draw->get_clr(col_hues[i + 1]), draw->get_clr(col_hues[i + 1]), rounding, flags);
    }

    float y = rect.GetHeight() * state->pos;
    y = ImClamp(y, SCALE(elements->hue_editor.circle), rect.GetHeight() - SCALE(elements->hue_editor.circle));
    draw->circle(window->DrawList,
        { rect.GetCenter().x, rect.Min.y + y }, SCALE(elements->sv_editor.circle), draw->get_clr(clr->white), 0, SCALE(2));


    return held;
}

struct saturation_value_editor_state_t
{
    c_vec2 pos;
};

bool saturation_value_editor(std::string name, float h, float* s, float* v)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    saturation_value_editor_state_t* state = gui->anim_container<saturation_value_editor_state_t>(id);

    c_vec2 pos = window->DC.CursorPos;
    c_vec2 size = SCALE(elements->sv_editor.size);
    c_rect rect = { pos, pos + size };

    gui->item_add(rect, id);
    gui->item_size(rect);

    bool held, pressed = gui->button_behavior(rect, id, nullptr, &held);

    float s_normalized = ImSaturate(( gui->mouse_pos().x - rect.Min.x ) / rect.GetWidth());
    float v_normalized = ImSaturate(( gui->mouse_pos().y - rect.Min.y ) / rect.GetHeight());

    if (held) {
        *s = s_normalized;
        *v = 1.f - v_normalized;
    }

    gui->easing(state->pos.x, *s, 24.f, dynamic_easing);
    gui->easing(state->pos.y, 1.f - *v, 24.f, dynamic_easing);

    draw->rect_filled_multi_color(window->DrawList,
        rect.Min, rect.Max, draw->get_clr(ImColor(255, 255, 255)),
        draw->get_clr(ImColor::HSV(h, 1.f, 1.f)), draw->get_clr(ImColor::HSV(h, 1.f, 1.f)),
        draw->get_clr(ImColor(255, 255, 255)), SCALE(elements->sv_editor.rounding));

    draw->rect_filled_multi_color(window->DrawList,
        rect.Min, rect.Max, draw->get_clr(ImColor(0, 0, 0), 0), draw->get_clr(ImColor(0, 0, 0), 0),
        draw->get_clr(ImColor(0, 0, 0)), draw->get_clr(ImColor(0, 0, 0)),
        SCALE(elements->sv_editor.rounding - 1));

    c_vec2 clamped_pos = rect.GetSize() * state->pos;
    clamped_pos.x = ImClamp(clamped_pos.x, SCALE(elements->sv_editor.circle), rect.GetWidth() - SCALE(elements->sv_editor.circle));
    clamped_pos.y = ImClamp(clamped_pos.y, SCALE(elements->sv_editor.circle), rect.GetHeight() - SCALE(elements->sv_editor.circle));
    draw->circle(window->DrawList,
        rect.Min + clamped_pos, SCALE(elements->sv_editor.circle), draw->get_clr(clr->white), 0, SCALE(2));

    return held;
}

struct colorpicker_state_t
{
    bool open;
    float alpha;

    bool init_val;
    float h, s, v;
};

bool c_widgets::colorpicker(std::string name, colorpicker_t* colorpicker_data, bool pressed, c_vec2 pos)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    colorpicker_state_t* state = gui->anim_container<colorpicker_state_t>(id);

    if (!state->init_val)
    {
        ImGui::ColorConvertRGBtoHSV(colorpicker_data->color.x, colorpicker_data->color.y, colorpicker_data->color.z, state->h, state->s, state->v);
        state->init_val = true;
    }
    ImGui::ColorConvertHSVtoRGB(state->h, state->s, state->v, colorpicker_data->color.x, colorpicker_data->color.y, colorpicker_data->color.z);

    if (pressed)
    {
        state->open = !state->open;
    }

    gui->easing(state->alpha, state->open ? 1.f : 0.f, 7.f, static_easing);

    if (state->alpha > 0)
    {
        gui->push_var(style_var_alpha, state->alpha * var->style.alpha);
        gui->push_var(style_var_window_padding, SCALE(elements->colorpicker.padding));
        gui->push_var(style_var_item_spacing, SCALE(elements->colorpicker.padding));

        gui->set_next_window_size(SCALE(elements->colorpicker.size));
        gui->set_next_window_pos(pos);

        gui->begin(name, nullptr, window_flags_no_move | window_flags_no_background | window_flags_no_decoration | window_flags_no_scroll_with_mouse | window_flags_no_scrollbar);
        {
            gui->set_window_focus();

            window = gui->get_window();
            c_rect rect = window->Rect();

            draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->child), SCALE(elements->colorpicker.rounding));
            draw->rect(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->stroke), SCALE(elements->colorpicker.rounding));

            gui->begin_group();
            {
                saturation_value_editor(name + "##sv_editor", state->h, &state->s, &state->v);

                c_vec4 stored_color = colorpicker_data->color;
                if (input_rgb_hex("##hex_input", &stored_color))
                {
                    ColorConvertRGBtoHSV(stored_color.x, stored_color.y, stored_color.z, state->h, state->s, state->v);
                }
            }
            gui->end_group();

            gui->sameline();

            hue_editor(name + "##hue_editor", &state->h);

            if (!rect.Contains(gui->mouse_pos()) && (gui->mouse_clicked(0) || GetIO().MouseWheel != 0) && state->alpha > 0.5f)
            {
                state->open = false;
            }
        }
        gui->end();

        gui->pop_var(3);

        return true;
    }

    return false;
}