#pragma once
#include "raylib.h"
#include "characters/Character.h"
// #include "figures/Clock.h"
// #include <vector>

class Projectile{};
class Bonus{};

struct GameTextures{
    Texture2D player;

    void Load();
    void UnLoad();
};

class Game{
    private:
        Rectangle game_border = {0.0f, 0.0f, 800.0f, 600.0f};
        Vector2 start_point = {game_border.x + game_border.width / 2, game_border.height * 0.8f};
        //Clock clock;
        Player player;
        //std::vector<Enemy*> enemies;
        //std::vector<Projectile*> projectiles;
        //std::vector<Bonus> bonuses;
        GameTextures textures;
        int lives = 3;
        float minutes = 0;

        void HandleInput(float dt);
        void ClampPlayerPosition();
    public:
        Game(Rectangle InitBorder, Vector2 InitStartPoint);
        ~Game();
        void Update(float dt);
        void Draw();
};