#include "headers/includes.h"

void c_gui::render()
{
	gui->initialize();

	gui->easing(var->gui.tab_alpha, var->gui.tab_current != var->gui.tab_stored ? 0.f : 1.f, 7.f, static_easing);
	if (var->gui.tab_alpha == 0)
		var->gui.tab_current = var->gui.tab_stored;

	gui->set_next_window_size(SCALE(elements->window.size));
	gui->begin(elements->window.name, nullptr, window_flags_no_scrollbar | window_flags_no_scroll_with_mouse | window_flags_no_bring_to_front_on_focus | window_flags_no_focus_on_appearing | window_flags_no_background | window_flags_no_decoration);
	{
		gui->set_style();
		gui->draw_decorations();

		c_draw_list* draw_list = gui->get_window()->DrawList;

		gui->begin_content("Header", SCALE(elements->header.size), SCALE(elements->header.padding), SCALE(elements->header.padding), window_flags_no_scroll_with_mouse | window_flags_no_scrollbar);
		{
			c_window* window = gui->get_window();
			c_rect rect = window->Rect();

			draw->rect_filled(draw_list, rect.Min, rect.Max, draw->get_clr(clr->child), SCALE(elements->window.rounding), draw_flags_round_corners_top);
			draw->line(draw_list, rect.GetBL() - c_vec2{ 0, 1 }, rect.GetBR() - c_vec2{ 0, 1 }, draw->get_clr(clr->stroke));

			draw->text_clipped(draw_list, font->get(icon_font, 16), rect.Min + SCALE(elements->header.padding.x, 0), rect.Max, draw->get_clr(clr->accent), "F", 0, 0, { 0, 0.5 });
			draw->text_clipped(draw_list, font->get(inter_bold, 14), rect.Min + SCALE(elements->header.padding.x * 3.6f, 0), rect.Max, draw->get_clr(clr->white), elements->window.name.data(), 0, 0, { 0, 0.5 });
		
			draw->text_clipped(draw_list, font->get(icon_font, 16), rect.Min, rect.Max - SCALE(elements->header.padding.x, 0), draw->get_clr(clr->text), "D", 0, 0, { 1, 0.5 });					
		}
		gui->end_content();

		gui->begin_content("Tab bar", SCALE(elements->tab_bar.size),  SCALE(elements->tab_bar.padding), SCALE(elements->tab_bar.padding), window_flags_no_scroll_with_mouse | window_flags_no_scrollbar);
		{
			c_window* window = gui->get_window();
			c_rect rect = window->Rect();

			draw->rect_filled(draw_list, rect.Min, rect.Max, draw->get_clr(clr->child));
			draw->line(draw_list, rect.GetBL(), rect.GetBR(), draw->get_clr(clr->stroke));

			std::vector<std::pair<std::string, std::string>> tab_buttons = {
				{ "Basic Settings", "E" },
				{ "Display Settings", "H" },
				{ "Optimization", "F" },
				{ "Users", "I" },
				{ "Configurations", "G" }
			};

			for (int i = 0; i < tab_buttons.size(); ++i) 
			{
				widgets->tab_button(tab_buttons[i].first, tab_buttons[i].second, i);
				if (i + 1 != tab_buttons.size()) 
				{
					gui->sameline();
				}
			}
		}
		gui->end_content();

		gui->dummy({ gui->content_avail().x, 1 });

		gui->push_var(style_var_alpha, var->gui.tab_alpha * var->style.alpha);

		gui->begin_content("Content", gui->content_avail(), SCALE(elements->content.padding), SCALE(elements->content.padding), window_flags_no_move);
		{
			gui->easing(elements->child.width, (gui->content_avail().x - SCALE(elements->content.padding.x)) / 2, 24.f, dynamic_easing);
		
			if (var->gui.tab_current == 4)
			{
				static char buf[64];
				widgets->config_text_field("Config name...", buf, sizeof(buf));
				gui->sameline();
				widgets->create_button("Create");

				static bool config_callback[20];
				for (int i = 1; i < sizeof(config_callback); ++i)
				{
					config_button_t cfg_item = widgets->config_button(i, "New config", "Created by: Local", config_callback[i]);
					if (cfg_item.loaded_pressed)
					{
						config_callback[i] = !config_callback[i];
					}

					if (i % 2 != 0)
					{
						gui->sameline();
					}
				}
			}

			if (var->gui.tab_current == 0)
			{
				gui->begin_group();
				{
					if (widgets->child("-1"))
					{
						widgets->checkbox("Accent color");
						clr->accent.Value = cfg->get<checkbox_t>("Accent color").colorpicker.color;
						
						if (!widgets->slider_int("Menu scale"))
						{
							if (gui->mouse_released(0))
							{
								float current_value = cfg->get<slider_int_t>("Menu scale").callback;
								if (var->gui.stored_dpi != current_value)
								{
									var->gui.stored_dpi = current_value;
									var->gui.dpi_changed = true;
								}
							}
						}

						widgets->end_child();
					}

					if (widgets->child("0")) 
					{

						widgets->checkbox("Enable aimbot 0");
						widgets->checkbox("Automatic wall 0");
						widgets->checkbox("Penetration 0");
						widgets->checkbox("Automatic fire 0");
						widgets->slider_float("Slider float 0");
						widgets->slider_int("Slider int 0");
						widgets->dropdown("Dropdown 0");
						widgets->multi_dropdown("Multi dropdown 0");

						widgets->end_child();
					}

					if (widgets->child("1")) 
					{

						widgets->checkbox("Enable aimbot 1");
						widgets->checkbox("Automatic wall 1");
						widgets->checkbox("Penetration 1");
						widgets->checkbox("Automatic fire 1");
						widgets->slider_float("Slider float 1");
						widgets->slider_int("Slider int 1");
						widgets->dropdown("Dropdown 1");
						widgets->multi_dropdown("Multi dropdown 1");

						widgets->end_child();
					}

					if (widgets->child("2")) 
					{

						widgets->checkbox("Enable aimbot 2");
						widgets->checkbox("Automatic wall 2");
						widgets->checkbox("Penetration 2");
						widgets->checkbox("Automatic fire 2");
						widgets->slider_float("Slider float 2");
						widgets->slider_int("Slider int 2");
						widgets->dropdown("Dropdown 2");
						widgets->multi_dropdown("Multi dropdown 2");

						widgets->end_child();
					}
				}
				gui->end_group();

				gui->sameline();

				gui->begin_group();
				{
					if (widgets->child("3")) 
					{

						widgets->checkbox("Enable aimbot 3");
						widgets->checkbox("Automatic wall 3");
						widgets->checkbox("Penetration 3");
						widgets->checkbox("Automatic fire 3");
						widgets->slider_float("Slider float 3");
						widgets->slider_int("Slider int 3");
						widgets->dropdown("Dropdown 3");
						widgets->multi_dropdown("Multi dropdown 3");

						widgets->end_child();
					}
				
					if (widgets->child("4")) 
					{

						widgets->checkbox("Enable aimbot 4");
						widgets->checkbox("Automatic wall 4");
						widgets->checkbox("Penetration 4");
						widgets->checkbox("Automatic fire 4");
						widgets->slider_float("Slider float 4");
						widgets->slider_int("Slider int 4");
						widgets->dropdown("Dropdown 4");
						widgets->multi_dropdown("Multi dropdown 4");

						widgets->end_child();
					}
				}
				gui->end_group();				
			}
		}
		gui->end_content();

		gui->pop_var();
	}
	gui->end();
}