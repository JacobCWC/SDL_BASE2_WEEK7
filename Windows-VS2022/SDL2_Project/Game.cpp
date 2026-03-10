#include "Game.hpp"
#include "SDL2_Common.h"

#include "Window.hpp"
#include "Renderer.hpp"

#include "Timer.hpp"
#include "InputManager.hpp"

#include "RenderEngine.hpp"

#include "Sprite.hpp"
#include "Transform.hpp"
#include "Texture.hpp"
#include "Vector3f.hpp"

#include "GameObject.hpp"
#include "Background.hpp"

#include <iostream>

Game::Game()
{
    window = nullptr;
    renderer = nullptr;
}

Game::~Game()
{
    window.reset();
    window = nullptr;

    renderer.reset();
    renderer = nullptr;

    background.reset();
    background = nullptr;

    //Shutdown SDL - clear up resources etc. 
    SDL_Quit();
}

void Game::init()
{
    // SDL allows us to choose which SDL components are  
    // going to be initialised. 
    // Lets go for everything for now!
    SDL_Init(SDL_INIT_EVERYTHING);

    window = std::shared_ptr<Window>(new Window());
    window->init();

    renderer = std::shared_ptr<Renderer>(new Renderer());
    renderer->init(window->getWindow());

    renderEngine = std::shared_ptr<RenderEngine>(new RenderEngine());
    renderEngine->init(MAX_GAME_OBJECTS, renderer);

    timer = Timer::instance();
    inputManager = InputManager::instance();

    background = std::shared_ptr<Background>(new Background());

    // Sprite
    std::shared_ptr<Sprite> backgroundSprite = std::shared_ptr<Sprite>(new Sprite());
    backgroundSprite->setGameObject(background);

    // Texture
    std::shared_ptr<Texture> backgroundTexture = std::shared_ptr<Texture>(new Texture());
    
    // This mess loads a texture .. make this better. 
    SDL_Surface* temp = IMG_Load("assets/images/background.png");

    backgroundTexture->setTexture(SDL_CreateTextureFromSurface(renderer->getRenderer(), temp));

    SDL_FreeSurface(temp);
    temp = nullptr;

    SDL_Rect source;
    source.x = 0;
    source.y = 0;
    
    SDL_QueryTexture(backgroundTexture->getTexture(), NULL, NULL, &source.w, &source.h);
    backgroundTexture->setSourceRectangle(source);

    backgroundSprite->setTexture(backgroundTexture);

    renderEngine->addSprite(backgroundSprite);

    // Transform
    std::shared_ptr<Transform> backgroundTransform = std::shared_ptr<Transform>(new Transform());
    backgroundTransform->setAngle(0.0f);
    backgroundTransform->setPosition(std::shared_ptr<Vector3f>(new Vector3f(0.0f,0.0f,0.0f)));  
    
    float bgScaleX = Window::WINDOW_WIDTH/(float)source.w;
    float bgScaleY = Window::WINDOW_HEIGHT/(float)source.h;

    backgroundTransform->setScale(std::shared_ptr<Vector3f>(new Vector3f(bgScaleX,bgScaleY,0.0f))); 

    background->setTransform(backgroundTransform);

}

void Game::setupGameState()
{

}

void Game::runGameLoop()
{
    // for last_time. 
    timer->update();
    inputManager->update();

    // Game loop
    while(!quit) // while quit is not true
    { 
        // update systems
        timer->update();

       
        runGameLoopOnce();
    }
}

void Game::runGameLoopOnce()
{
    float deltaTime = timer->getDeltaTime();

    // process inputs
    inputManager->update();
    quit = inputManager->isWindowClosedEvent();

    // update game state
    update(deltaTime);

    // draw
    draw();

}

void Game::draw()
{
    // Draw ...

    // 1. Clear the screen
    renderer->clear();

    // 2. Draw the scene
    renderEngine->render();

    // 3. Present the current frame to the screen
    renderer->present();
}

void Game::update(float deltaTime)
{
    std::cout << "Timer says:" << deltaTime << std::endl;
}
