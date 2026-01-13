#pragma once
#include "includes.h"
#include "../headers/config.h"

#define IMGUI_DEFINE_MATH_OPERATORS

struct config_button_t
{
    bool loaded_pressed;
    bool import_pressed;
    bool delete_pressed;
};

class c_widgets
{
public:
    bool tab_button(std::string name, std::string icon, int tab);
    bool child(std::string name);
    void end_child();
    bool checkbox(std::string name);
    bool slider_float(std::string name);
    bool slider_int(std::string name);
    bool dropdown(std::string name);
    bool multi_dropdown(std::string name);
    bool keybind(std::string name, keybind_t* keybind_data, bool pressed, c_vec2 pos);
    bool colorpicker(std::string name, colorpicker_t* colorpicker_data, bool pressed, c_vec2 pos);
    bool hex_editor(std::string name, char* buf, size_t buf_size);
    bool config_text_field(std::string name, char* buf, size_t buf_size);
    bool create_button(std::string name);
    config_button_t config_button(int idx, std::string name, std::string created, bool loaded);
};

inline std::unique_ptr<c_widgets> widgets = std::make_unique<c_widgets>();

enum notify_type
{
    success = 0,
    warning = 1,
    error = 2
};

struct notify_state
{
    int notify_id;
    std::string_view text;
    notify_type type{ success };

    ImVec2 window_size{ 0, 0 };
    float notify_alpha{ 0 };
    bool active_notify{ true };
    float notify_timer{ 0 };
    float notify_pos{ 0 };
};

class c_notify
{
public:
    void setup_notify();

    void add_notify(std::string_view text, notify_type type);

private:
    ImVec2 render_notify(int cur_notify_value, float notify_alpha, float notify_percentage, float notify_pos, std::string_view text, notify_type type);

    float notify_time{ 15 };
    int notify_count{ 0 };

    float notify_spacing{ 20 };
    ImVec2 notify_padding{ 20, 20 };

    std::vector<notify_state> notifications;

};

inline std::unique_ptr<c_notify> notify = std::make_unique<c_notify>();
