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
    sfui::SimpleWindow window;
    window.Create(sf::VideoMode(400, 500), "Test Window");

    sfui::Text& text = window.GetPanel().PushElement<sfui::Text>();
    text.SetString("Hello World");
    text.SetStyle(sf::Text::Bold);

    sfui::Checkbox& check = window.GetPanel().PushElement<sfui::Checkbox>();
    check.SetCallback(CheckboxTest);
    check.SetLabel("This is a checkbox");
    check.SetValue(true);

    window.GetPanel().PushElement<sfui::SameLine>();

    sfui::Button& button = window.GetPanel().PushElement<sfui::Button>();
    button.SetString("Test Me by pressing");
    button.SetCallback(TestMe);

    sfui::Image& img = window.GetPanel().PushElement<sfui::Image>();
    sf::Texture texture;
    texture.loadFromFile("img.jpg");
    img.SetTexture(texture);
    img.SetScale(0.1f);

    sfui::TextField& field = window.GetPanel().PushElement<sfui::TextField>();


    while (window.IsOpen())
    {
        window.Update();
        window.Draw();
    }

    return 0;
}