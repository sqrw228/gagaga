#pragma once
#include "../headers/includes.h"
#include "../headers/flags.h"
#include <memory>

class c_colors
{
public:
    c_col layout = { 15, 15, 18 };
    c_col child = { 17, 17, 21 };
    c_col stroke = { 20, 20, 27 };
    c_col widget = { 22, 22, 28 };
    c_col accent = { 188, 187, 226 };
    c_col black = { 0, 0, 0 };
    c_col white = { 255, 255, 255 };
    c_col text = { 73, 74, 95 };
};

inline std::unique_ptr<c_colors> clr = std::make_unique<c_colors>();
