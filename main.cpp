#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cstdlib>
#include <ctime>
#include <string>

int main()
{
    // Start SDL2's video subsystem
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << SDL_GetError() << std::endl;
        return 1;
    }
    else
    {
        std::cout << "Program Started Successfully" << std::endl;
    }

    // Creates the game window
    SDL_Window* window = SDL_CreateWindow(
        "Find the Nordic Gnome | Found: 0",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1000,
        700,
        0
    );

    // Checks if the window failed to open
    if (window == nullptr)
    {
        std::cerr << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // Creates the renderer to draw graphics
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    // Checks if the renderer failed to start
    if (renderer == nullptr)
    {
        std::cerr << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Loads the background image
    SDL_Texture* backdrop = IMG_LoadTexture(
        renderer,
        "images/backdrop1.png"
    );

    // Loads the gnome
    SDL_Texture* gnome = IMG_LoadTexture(
        renderer,
        "images/gnome.png"
    );

    // Checks if either image failed to load
    if (backdrop == nullptr || gnome == nullptr)
    {
        std::cerr << IMG_GetError() << std::endl;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Possible hiding spots for the gnome
    // Each rectangle contains x, y, width and height
    SDL_Rect hidingSpots[] = {
        {185, 337, 14, 32}, {265, 348, 14, 32},
        {345, 353, 14, 32}, {390, 385, 14, 32},
        {520, 315, 14, 32}, {680, 350, 14, 32},
        {790, 288, 14, 32}, {910, 330, 14, 32},
        {55, 460, 14, 32},  {170, 545, 14, 32},
        {310, 490, 14, 32}, {380, 625, 14, 32},
        {15, 350, 14, 32},  {95, 375, 14, 32},
        {140, 360, 14, 32}, {195, 390, 14, 32},
        {240, 375, 14, 32}, {295, 340, 14, 32},
        {325, 390, 14, 32}, {375, 310, 14, 32},
        {410, 285, 14, 32}, {455, 315, 14, 32},
        {490, 290, 14, 32}, {565, 345, 14, 32},
        {600, 290, 14, 32}, {650, 310, 14, 32},
        {720, 340, 14, 32}, {770, 360, 14, 32},
        {820, 315, 14, 32}, {860, 355, 14, 32},
        {940, 385, 14, 32}, {970, 420, 14, 32},
        {15, 500, 14, 32},  {85, 530, 14, 32},
        {135, 480, 14, 32}, {215, 475, 14, 32},
        {255, 510, 14, 32}, {365, 470, 14, 32},
        {430, 485, 14, 32}, {460, 570, 14, 32},
        {20, 625, 14, 32},  {85, 650, 14, 32},
        {125, 590, 14, 32}, {190, 630, 14, 32},
        {245, 590, 14, 32}, {295, 650, 14, 32},
        {410, 660, 14, 32}, {450, 610, 14, 32}
    };

    // Makes the random numbers different each launch
    srand(time(nullptr));

    // Keeps track of previously used hiding spots
    const int spotCount = 48;
    bool usedSpots[spotCount] = {};

    // Randomly chooses the first hiding spot
    int currentSpot = rand() % spotCount;
    SDL_Rect gnomeRect = hidingSpots[currentSpot];
    usedSpots[currentSpot] = true;

    // Keeps track of how many times the gnome was found
    int score = 0;

    // Keeps track of whether the game is running
    bool running = true;

    // Stores events
    SDL_Event event;

    // Game loop
    while (running)
    {
        // Checks for new events
        while (SDL_PollEvent(&event))
        {
            // Checks if the player pressed the close button
            if (event.type == SDL_QUIT)
            {
                running = false;
            }

            // Checks if the player clicked the left mouse button
            if (event.type == SDL_MOUSEBUTTONDOWN &&
                event.button.button == SDL_BUTTON_LEFT)
            {
                // Gets the position of the mouse click
                SDL_Point mouse = {event.button.x, event.button.y};

                // Checks if the player clicked the gnome
                if (SDL_PointInRect(&mouse, &gnomeRect))
                {
                    // Increases the score
                    score++;

                    // Resets the hiding spots after all have been used
                    if (score % spotCount == 0)
                    {
                        for (int i = 0; i < spotCount; i++)
                        {
                            usedSpots[i] = false;
                        }
                    }

                    // Chooses a hiding spot that has not been used
                    int newSpot = rand() % spotCount;

                    while (usedSpots[newSpot] ||
                           newSpot == currentSpot)
                    {
                        newSpot = rand() % spotCount;
                    }

                    // Marks the hiding spot as used
                    usedSpots[newSpot] = true;

                    // Updates the score in the window title
                    std::string title = "Find the Nordic Gnome | Found: "
                                        + std::to_string(score);

                    SDL_SetWindowTitle(window, title.c_str());

                    // Prints the score in the terminal
                    std::cout << "Gnome found! Score: "
                              << score << std::endl;

                    // Allows transparent colours
                    SDL_SetRenderDrawBlendMode(
                        renderer, SDL_BLENDMODE_BLEND
                    );

                    // Fades the village out and back in
                    for (int i = 0; i <= 40; i++)
                    {
                        int opacity;

                        // Increases opacity during the first half
                        if (i <= 20)
                        {
                            opacity = i * 255 / 20;
                        }
                        // Decreases opacity during the second half
                        else
                        {
                            opacity = (40 - i) * 255 / 20;
                        }

                        // Moves the gnome while the screen is covered
                        if (i == 20)
                        {
                            currentSpot = newSpot;
                            gnomeRect = hidingSpots[currentSpot];
                        }

                        // Draws the village and the gnome
                        SDL_RenderCopy(
                            renderer, backdrop, nullptr, nullptr
                        );

                        SDL_RenderCopy(
                            renderer, gnome, nullptr, &gnomeRect
                        );

                        // Draws a dark blue transparent layer
                        SDL_SetRenderDrawColor(
                            renderer, 25, 40, 50, opacity
                        );

                        SDL_RenderFillRect(renderer, nullptr);

                        // Displays the transition frame
                        SDL_RenderPresent(renderer);
                        SDL_Delay(20);

                        // Briefly pauses while the village is hidden
                        if (i == 20)
                        {
                            SDL_Delay(300);
                        }
                    }

                    // Resets transparency after the transition
                    SDL_SetRenderDrawBlendMode(
                        renderer, SDL_BLENDMODE_NONE
                    );
                }
            }

            // Closes the game when ESC is pressed
            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE)
            {
                running = false;
            }
        }

        // Clears the previous frame
        SDL_RenderClear(renderer);

        // Draws the background image
        SDL_RenderCopy(renderer, backdrop, nullptr, nullptr);

        // Draws the gnome on top of the background
        SDL_RenderCopy(renderer, gnome, nullptr, &gnomeRect);

        // Displays the frame
        SDL_RenderPresent(renderer);

        // Pauses briefly between frames
        SDL_Delay(16);
    }

    // Removes the textures
    SDL_DestroyTexture(backdrop);
    SDL_DestroyTexture(gnome);

    // Releases the renderer
    SDL_DestroyRenderer(renderer);

    // Closes the window
    SDL_DestroyWindow(window);

    // Shuts down SDL2
    SDL_Quit();

    // Exits the program successfully
    return 0;
}