#include "../headers/includes.h"

bool c_widgets::child(std::string name)
{
    c_window* window = gui->get_window();
    if (window->SkipItems) 
    {
        return false;
    }

    gui->begin_content(name, { elements->child.width, 0 }, SCALE(elements->child.padding), SCALE(elements->child.padding), window_flags_no_move | window_flags_no_scrollbar | window_flags_no_scroll_with_mouse, child_flags_always_auto_resize | child_flags_auto_resize_y);
    {
        window = gui->get_window();
        c_rect rect = window->Rect();

        draw->rect_filled(window->DrawList, rect.Min, rect.Max, draw->get_clr(clr->child), SCALE(elements->child.rounding));
    }

    return true;
}

void c_widgets::end_child()
{
    gui->end_content();
}