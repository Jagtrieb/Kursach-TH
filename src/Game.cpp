#include "Game.h"
#include "characters/Character.h"
#include "raylib.h"

constexpr float angle_table[3][3]= {
    {135.0f, 90.0f, 45.0f},
    {180.0f, -1.0f, 0.0f},
    {225.0f, 270.0f, 315.0f}
};


void GameTextures::Load(){
    player = LoadTexture("../assets/textures/Placeholder.png");
}

void GameTextures::UnLoad(){
    UnloadTexture(player);
}

//################################ GAME ################################

Game::Game(Rectangle InitBorder, Vector2 InitStartPoint):player(InitStartPoint){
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
    }

    //
    if (IsKeyDown(KEY_Z)){
        //player.shoot.
    }
}

void Game::Update(float dt){
    HandleInput(dt);
}

void Game::Draw(){
    player.Draw();
}