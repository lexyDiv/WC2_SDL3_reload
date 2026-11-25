// https://github.com/lexyDiv/WC2_SDL3_reload.git

// gdb ./prog core
// export DEBUGINFOD_URLS="https://debuginfod.archlinux.org"
// g++ -g -O0 main.cpp -I./include -fmax-include-depth=5000 -o prog -L./sdl3-sample/build -lSDL3 -lSDL3_image
// g++ -g main.cpp -I./include -fmax-include-depth=5000 -o prog -L./sdl3-sample/build -lSDL3 -lSDL3_image
// g++ main.cpp -I./include -fmax-include-depth=5000 -o prog -L./sdl3-sample/build -lSDL3 -lSDL3_image

#include "body/out.h"

void bdofn()
{
    game->process();
};

void bdrfn()
{
    game->draw();
};

void loadDrawFn()
{
    ctx.FillRect(0, 0, 1000, 1000, "white");
    ctx.DrawText(30, 30, 50, "loading");
}

int main()
{

    Array<int> deltas;

    for (int i = 0; i //< 1;
                    < th_count;
         i++)
    {
        ThData *td = new ThData(i);
        td->thds = &thDatas;
        thDatas.push(td);
    }


       // int hz = intRand(0, 10);
        // std::random_device rd;
        // std::mt19937 gen(rd());
       // std::uniform_int_distribution<> distrib(0, 10);
        int random_number = intRand(0, 10);

            console.log(random_number);

    while (!quit)
    {

        if (!game->isGFComplite || th_create_game)
        {
            if (!th_create_game)
            {
                th_create_game = new thread(th_create);
            }

            loadingDraw();

            if (game->isGFComplite)
            {
                th_create_game->join();
                delete th_create_game;
                th_create_game = nullptr;

            }



            //     console.log("trees = ", game->allTreesPtr.length);
            //     console.log("shahts = ", game->allShahtsPtr.length);
            //     console.log("mounts = ", game->allMountsPtr.length);
            //    console.log("all = ", game->allLifeUnitsPtr.length);
        }
        else // if (!th_create_game)
        {

            // console.log("all = ", game->AllUnitsPtr.length);

            game->startTick = SDL_GetTicks();

            if (!globalPause)
            {
                basicDo();
            }

            basicDraw();

            // if (!globalPause)
            // {
            for (auto &t : threads)
            {
                t.join();
            }
            //  }

            game->unitsOnWay.clear();

            game->finishTick = SDL_GetTicks();

            int deltaTime = int(game->finishTick) - int(game->startTick);
            if (deltaTime < game->optimalDeltaTime)
            {
                //  console.log("delay : " + to_string(game->optimalDeltaTime - deltaTime));

                SDL_Delay(game->optimalDeltaTime - deltaTime);
            }
            else
            {

                // console.log("hold = " + to_string(deltaTime - game->optimalDeltaTime));
            }

            deltas.push(deltaTime);
            if (deltas.length == 10000)
            {
                int acc = 0;
                deltas.forEach([&acc](int d)
                               { acc += d; });
                int res = acc / 10000;
                console.log("mid = " + to_string(res));
                deltas.clear();
            }

            threads.clear();
        }
    }
    game->quit = quit;
    ctx.Close();

    thDatas.forEach([](ThData *td)
                    { delete td; });


}