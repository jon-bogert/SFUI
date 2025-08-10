# SFUI - Readme

## Description
SFUI is a simple UI Toolkit for C++ and the [SFML](https://www.sfml-dev.org/) library. The framework is inspired by [ImGui](https://github.com/ocornut/imgui), however taking more of an Object-Oriented approach to it's workflow.

## Dependancies

- [SFML](https://www.sfml-dev.org/) is required. MSVC static libraries included in this repository.

## Elements
Currently available elements:

### Text
Simply display text.

### Button
Text button with a callback when pressed.

### Checkbox
Checkbox with a text label and callback when value is changed.

### Image
Display a SFML sf::Texture. Must provide the element with the texture.

### TextField
Textbox for editing text. Callback when finished typing.

## Example
```cpp
#include <SFUI.h>
#include <iostream>

void TestMe()
{
    std::cout << "You pressed 'Test Me'!" << std::endl;
}

void CheckboxTest(bool val)
{
    std::cout << "Checkbox is " << ((val) ? "true" : "false") << std::endl;
}

int main()
{
    // sfui::SimpleWindow is the easiest way to get started. You may also manually handle the sfui::Panel if you wish.
    sfui::SimpleWindow window;
    window.Create(sf::VideoMode(300, 500), "Test Window");

    // Add new element
    // It is recommended to store refernces resulting from sfui::Panel::PushElement for setup.
    sfui::Text& text = window.GetPanel().PushElement<sfui::Text>();
    // Setup Element
    text.SetString("Hello World");
    text.SetStyle(sf::Text::Bold);

    sfui::Checkbox& check = window.GetPanel().PushElement<sfui::Checkbox>();
    // Callbacks for when value changes. Use lambdas or std::bind for object meathods.
    check.SetCallback(CheckboxTest);
    check.SetLabel("This is a checkbox");
    check.SetValue(true);

    // Formatting element with no content
    window.GetPanel().PushElement<sfui::SameLine>();

    sfui::Button& button = window.GetPanel().PushElement<sfui::Button>();
    button.SetString("Test Me by pressing");
    button.SetCallback(TestMe);

    sfui::Image& img = window.GetPanel().PushElement<sfui::Image>();
    // Manage and provide SFML Textures for images
    sf::Texture texture;
    texture.loadFromFile("img.jpg");
    img.SetTexture(texture);
    img.SetScale(0.1f);

    sfui::TextField& field = window.GetPanel().PushElement<sfui::TextField>();

    // Application Loop
    while (window.IsOpen())
    {
        window.Update();
        window.Draw();
    }

    return 0;
}
```
![Example Window](readme-assets/example-window.png)

## Repository
This repository uses the [premake5](https://premake.github.io/) build system. Run `generate-vs2022.bat` to generate a Visual Studio 2022 solution.