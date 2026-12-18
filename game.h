

#include <SFML/Graphics.hpp>
#include "Menu.hpp"
class Game
{
private:
    sf::RenderWindow window;
    Menu menu;
    bool running;
public:
    Game();

    void run();
    void handleEvents();
    void update();
    void render();
};

#endif
