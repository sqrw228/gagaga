#include "../headers/includes.h"

const char* const keys[] = { "Tab", "Left", "Right", "Up", "Down", "Page Up", "Page Down", "Home", "End", "Insert", "Delete", "Backspace", "Space", "Enter", "Escape", "Ctrl", "Shift", "Alt", "Super", "Ctrl", "Shift", "Alt", "Super", "Menu", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12", "F13", "F14", "F15", "F16", "F17", "F18", "F19", "F20", "F21", "F22", "F23", "F24", "Apostrophe", "Comma", "Minus", "Period", "Slash", "Semicolon", "Equal", "Left Bracket", "Backslash", "Right Bracket", "Grave Accent", "Caps Lock", "Scroll Lock", "Num Lock", "Print Screen", "Pause", "Keypad 0", "Keypad 1", "Keypad 2", "Keypad 3", "Keypad 4", "Keypad 5", "Keypad 6", "Keypad 7", "Keypad 8", "Keypad 9", "Keypad .", "Keypad /", "Keypad *", "Keypad -", "Keypad +", "Keypad Enter", "Keypad =", "App Back", "App Forward", "Gamepad Start", "Gamepad Back", "Gamepad Face Left", "Gamepad Face Right", "Gamepad Face Up", "Gamepad Face Down", "Gamepad Dpad Left", "Gamepad Dpad Right", "Gamepad Dpad Up", "Gamepad Dpad Down", "Gamepad L1", "Gamepad R1", "Gamepad L2", "Gamepad R2", "Gamepad L3", "Gamepad R3", "Gamepad L Stick Left", "Gamepad L Stick Right", "Gamepad L Stick Up", "Gamepad L Stick Down", "Gamepad R Stick Left", "Gamepad R Stick Right", "Gamepad R Stick Up", "Gamepad R Stick Down", "Mouse 1", "Mouse 2", "Mouse 3", "Mouse 4", "Mouse 5", "Mouse Wheel X", "Mouse Wheel Y", "Ctrl", "Shift", "Alt", "Super" };

const char* get_key_name(ImGuiKey key)
{
    if (key == ImGuiKey_None)
        return "None";

    return keys[key - ImGuiKey_NamedKey_BEGIN];
}

struct keybind_state_t
{
    bool active; 
    float timer;
    bool open;
    float alpha;
    c_vec4 hold, toggle;
};

bool c_widgets::keybind(std::string name, keybind_t* keybind_data, bool pressed, c_vec2 pos)
{
    c_window* window = gui->get_window();
    if (window->SkipItems)
    {
        return false;
    }

    c_id id = window->GetID(name.data());
    keybind_state_t* state = gui->anim_container<keybind_state_t>(id);

    if (pressed)
    {
        state->open = !state->open;
    }

    gui->easing(state->alpha, state->open ? 1.f : 0.f, 7.f, static_easing);
    gui->easing(state->toggle, keybind_data->mode == 0 ? clr->text.Value : clr->white.Value, 24.f, dynamic_easing);
    gui->easing(state->hold, keybind_data->mode == 0 ? clr->white.Value : clr->text.Value, 24.f, dynamic_easing);

    if (state->alpha > 0)
    {
        gui->push_var(style_var_alpha, state->alpha * var->style.alpha);
        gui->push_var(style_var_window_padding, SCALE(elements->keybind.padding));
        gui->push_var(style_var_item_spacing, SCALE(elements->keybind.padding));

        gui->set_next_window_size(SCALE(elements->keybind.size));
        gui->set_next_window_pos(pos);

        gui->begin(name, nullptr, window_flags_no_move | window_flags_no_background | window_flags_no_decoration | window_flags_no_scroll_with_mouse | window_flags_no_scrollbar);
        {
            gui->set_window_focus();

            window = gui->get_window();
            c_rect rect = window->Rect();

            draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->child), SCALE(elements->keybind.rounding));
            draw->rect(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->stroke), SCALE(elements->keybind.rounding));

            {
                gui->dummy({ gui->content_avail().x, SCALE(elements->keybind.button) });
                rect = { GetItemRectMin(), GetItemRectMax() };
                draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->widget), SCALE(elements->keybind.button_rounding));
                
                draw->text_clipped(window->DrawList, font->get(inter_medium, 13), rect.Min, rect.Max, draw->get_clr(clr->white), state->active ? "..." : get_key_name((ImGuiKey)keybind_data->key), 0, 0, { 0.5, 0.5 });
                
                if (!state->active && gui->is_window_hovered(0) && rect.Contains(gui->mouse_pos()) && gui->mouse_clicked(0))
                {
                    state->active = true;
                    state->timer = GetTime();
                }
                else if (!gui->is_window_hovered(0) && !rect.Contains(gui->mouse_pos()) && gui->mouse_clicked(0))
                {
                    state->active = false;
                }

                if (state->active)
                {
                    if (ImGui::GetTime() - state->timer > 0.01f) {
                        for (int i = 0; i < ImGuiKey_COUNT; ++i) {
                            if (IsKeyPressed((ImGuiKey)i)) {
                                keybind_data->key = i;
                                state->active = false;
                            }
                        }

                        if (IsKeyPressed(ImGuiKey_Escape)) {
                            keybind_data->key = 0;
                            state->active = false;
                        }
                    }
                }
            }

            float buttons_width = (gui->content_avail().x - SCALE(elements->keybind.padding.x)) / 2;

            {
                gui->dummy({ buttons_width, SCALE(elements->keybind.button) });
                rect = { GetItemRectMin(), GetItemRectMax() };
                draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->widget), SCALE(elements->keybind.button_rounding));
                draw->text_clipped(window->DrawList, font->get(inter_medium, 13), rect.Min, rect.Max, draw->get_clr(state->hold), "Hold", 0, 0, { 0.5, 0.5 });
                if (gui->is_window_hovered(0) && rect.Contains(gui->mouse_pos()) && gui->mouse_clicked(0))
                {
                    keybind_data->mode = 0;
                }
            }

            gui->sameline();

            {
                gui->dummy({ buttons_width, SCALE(elements->keybind.button) });
                rect = { GetItemRectMin(), GetItemRectMax() };
                draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->widget), SCALE(elements->keybind.button_rounding));
                draw->text_clipped(window->DrawList, font->get(inter_medium, 13), rect.Min, rect.Max, draw->get_clr(state->toggle), "Toggle", 0, 0, { 0.5, 0.5 });
                if (gui->is_window_hovered(0) && rect.Contains(gui->mouse_pos()) && gui->mouse_clicked(0))
                {
                    keybind_data->mode = 1;
                }
            }

            if (!gui->is_window_hovered(0) && gui->mouse_clicked(0) && state->alpha > 0.5f)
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