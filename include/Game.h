#ifndef GAME_H
#define GAME_H

#include <memory>
#include <stack>
#include <string>

#include "SDL_include.h"

class State;

class Game {
public:
    static Game& GetInstance(const std::string& title = "IDJ - Nome e Matricula",
                             int width = 1200, int height = 900);
    ~Game();

    SDL_Renderer* GetRenderer() const;
    State& GetCurrentState() const;
    void Push(State* state);
    float GetDeltaTime() const;
    void Run();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

private:
    Game(const std::string& title, int width, int height);
    void CalculateDeltaTime();

    static Game* instance;
    SDL_Window* window;
    SDL_Renderer* renderer;
    State* storedState;
    std::stack<std::unique_ptr<State>> stateStack;
    int frameStart;
    float dt;
};

#endif
