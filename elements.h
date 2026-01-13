#pragma once
#include <string>
#include "imgui.h"

class c_elements
{
public:

    struct 
    {
        std::string name{ "RUBICON INTERFACE" };
        c_vec2 size = { 600, 630 };
        c_vec2 padding = { 0, 0 };
        float rounding = 5;
    } window;

    struct 
    {
        c_vec2 size = { 600, 42 };
        c_vec2 padding = { 10, 10 };
    } header;

    struct 
    {
        c_vec2 size = { 600, 62 };
        c_vec2 padding = { 10, 10 };
    } tab_bar;

    struct
    {
        c_vec2 size = { 42, 42 };
        c_vec2 spacing = { 13, 0 };
        float rounding = 6;
    } tab_button;

    struct 
    {
        c_vec2 padding = { 10, 10 };
    } content;

    struct 
    {
        float width;
        c_vec2 padding = { 0, 0 };
        float rounding = 6;
    } child;
    
    struct 
    {
        float height = 42;
        c_vec2 padding = { 10, 0 };
        c_vec2 button = { 16, 16 };
        float button_rouding = 3;
        float circle = 3;
        float color = 6;
    } checkbox;

    struct 
    {
        float height = 53;
        float button = 12;
        float rounding = 3;
        float circle = 3;
        float spacing = 3;
        c_vec2 padding = { 10, 10 };
    } slider;

    struct 
    {
        float height = 73;
        float button = 32;
        float rounding = 3;
        c_vec2 padding = { 10, 10 };
        c_vec2 spacing = { 10, 0 };
    } dropdown;

    struct
    {
        float height = 32;
        c_vec2 padding = { 10, 0 };
    } selectable;

    struct 
    {
        float rounding = 5;
        c_vec2 padding = { 10, 10 };
        c_vec2 size = { 150, 94 };
        float button = 32;
        float button_rounding = 3;
    } keybind;

    struct 
    {
        c_vec2 size = { 212, 186 };
        c_vec2 padding = { 10, 10 };
        float rounding = 5;
    } colorpicker;

    struct 
    {
        c_vec2 size = { 170, 125 };
        float circle = 5;
        float rounding = 3;
    } sv_editor;

    struct 
    {
        c_vec2 size = { 12, 166 };
        float circle = 5;
        float rounding = 3;
    } hue_editor;

    struct 
    {
        c_vec2 size = { 170, 31 };
        float rounding = 3;
    } hex_editor;

    struct 
    {
        c_vec2 size = { 467, 42 };
        float rounding = 6;
        c_vec2 padding = { 10, 10 };
    } config_text_field;

    struct 
    {
        float height = 56;
        float rounding = 6;
        float button_rounding = 3;
        c_vec2 padding = { 10, 14 };
    } config_button;

};

inline std::unique_ptr<c_elements> elements = std::make_unique<c_elements>();
