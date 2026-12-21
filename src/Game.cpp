#include "Game.h"
#include "characters/Character.h"
#include "projectiles/projectile.h"
#include "raylib.h"
#include <algorithm>
#include <memory>

constexpr float angle_table[3][3]= {
    {135.0f, 90.0f, 45.0f},
    {180.0f, -1.0f, 0.0f},
    {225.0f, 270.0f, 315.0f}
};


void GameTextures::Load(){
    player = LoadTexture("../assets/textures/player-72.png");
}

void GameTextures::UnLoad(){
    UnloadTexture(player);
}

//################################ GAME ################################

Game::Game(Rectangle InitBorder, Vector2 InitStartPoint):player(InitStartPoint),
    game_border(InitBorder), start_point(InitStartPoint){
    textures.Load();
    player.SetSprite(textures.player);
}

Game::~Game(){
    textures.UnLoad();
}

void Game::HandleInput(float dt){
    //Focus
    if (IsKeyDown(KEY_X)) player.Focus();
    else player.UnFocus();

    //Движение
    int horizontal_direction = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT) + 1;
    int vertical_direction = IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP) + 1;
    float direction = angle_table[vertical_direction][horizontal_direction];
    if (direction != -1.0f){
        player.Move(direction, dt);
        ClampPlayerPosition();
    }

    //
    if (IsKeyDown(KEY_Z) && player.TryShoot()){
        Vector2 player_pos = player.GetPosition();
        player_projectiles.push_back(std::make_unique<RoundBullet>(player_pos, 90.0f));
    }
}

void Game::ClampPlayerPosition(){
    Vector2 player_pos = player.GetPosition();
    player_pos.x = std::clamp(player_pos.x, game_border.x, game_border.x + game_border.width);
    player_pos.y = std::clamp(player_pos.y, game_border.y, game_border.y + game_border.height);
    player.SetPosition(player_pos);
}



void Game::DeleteOutOfBorderProjectiles(){
    auto delete_if = [this](const std::unique_ptr<Projectile>& proj){
        Vector2 pos = proj->GetPosition();
        if (pos.x < game_border.x - border_gap || pos.x > game_border.x + game_border.width + border_gap 
            || pos.y < game_border.y - border_gap || pos.y > game_border.y + game_border.height + border_gap){
                return true;
            }
        return false;
    };
    std::erase_if(player_projectiles, delete_if);
}

void Game::Update(float dt){
    HandleInput(dt);
    player.Update(dt);
    for (std::unique_ptr<Projectile>& proj : player_projectiles){
        proj->Update(dt);
    }
    DeleteOutOfBorderProjectiles();
}

void Game::Draw(){
    player.Draw();
    for (std::unique_ptr<Projectile>& proj : player_projectiles){
        proj->Draw();
    }
}
