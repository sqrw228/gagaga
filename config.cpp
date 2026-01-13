#include "../headers/config.h"

void c_config::init_config()
{
    static bool init = false;

    if (!init)
    {
        add_option<slider_int_t>("Menu scale", 100, 50, 200, "%d");
        add_option<checkbox_t>("Accent color", false, false, keybind_t{ false }, colorpicker_t{ true });

        for (int i = 0; i < 5; ++i) 
        {
            add_option<checkbox_t>("Enable aimbot " + std::to_string(i), false, true, keybind_t{ true }, colorpicker_t{ true });
            add_option<checkbox_t>("Automatic wall " + std::to_string(i), false, true, keybind_t{ true }, colorpicker_t{ false });
            add_option<checkbox_t>("Penetration " + std::to_string(i), false, true, keybind_t{ false }, colorpicker_t{ false });
            add_option<checkbox_t>("Automatic fire " + std::to_string(i), false);

            add_option<slider_float_t>("Slider float " + std::to_string(i), 50.f, 0.f, 100.f, "%.1f");
            add_option<slider_int_t>("Slider int " + std::to_string(i), 50, 0, 100, "%d");

            add_option<dropdown_t>("Dropdown " + std::to_string(i), 0, std::vector<std::string>{ "Head", "Chest", "Body", "Arms", "Legs" });
            add_option<multi_dropdown_t>("Multi dropdown " + std::to_string(i), std::vector<bool>{ false, false, false, false, false }, std::vector<std::string>{ "Head", "Chest", "Body", "Arms", "Legs" });
        }

        init = true;
    }
}
