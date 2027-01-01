
#include "game.h"

RenderWindow window(sf::VideoMode(1215, 710), "Lane Drift", Style::Close | Style::Titlebar);

Sprite road1, road2, Plcar1, Plcar2;
Texture sp1, car1, car2;
int isloaded = 1;
int map_no = 0;
float playerSpeed = 5.f;
float speed = 5.f;
float enemySpeed = 7.f;
int gametype;
float gap = 350.f;
int clockscore;
int score = 0; // once resume is working, call it in this variable and score will be linked
// Colors
Color normal(100, 100, 100);
Color hover(150, 150, 0);
// Resources
Font font;
SoundBuffer buffer, buffer1;
Sound click, crash;
Music bgmusic, bgcar;

void runApp()
{
    intro();
    // The save layout depends on this count. Both game_save and loader expect four enemy
    // coordinate pairs.
    const int ENEMY_COUNT = 4;
    Sprite enemies[ENEMY_COUNT];
    bgmusic.openFromFile("assets/sound/bgmusic.mp3");
    bgmusic.setLoop(true);
    bgmusic.setVolume(50);
    bgmusic.play();
    bgcar.openFromFile("assets/sound/carsound.mp3");
    bgcar.setLoop(true);
    bgcar.setVolume(100);

    // Sounds retain references to their buffers. Load both before the menus that play them.
    buffer.loadFromFile("assets/sound/click.wav");
    click.setBuffer(buffer);
    buffer1.loadFromFile("assets/sound/crash.wav");
    crash.setBuffer(buffer1);

    font.loadFromFile("assets/LEMONMILK.ttf");

    Loading();

    // main game loop
    int x = -1, temp, flag;
    while (x == -1)
    {
        // Returning from scores or settings simply starts another iteration of this menu loop.
        flag = menu();
        if (flag == 0)
        {
            temp = newgame();
            if (temp == 0)
            {
                gametype = 0;
                // Choose the map before entering the replay loop so restarting a race keeps
                // the same road.
                map_no = maps();
                int status;
                do
                {
                    // A result of 1 requests another round in the same mode.
                    status = player1(false, enemies);
                } while (status == 1);
            }
            else if (temp == 1)
            {
                gametype = 1;
                map_no = maps();
                int status;
                do
                {
                    status = player2(false, enemies);
                } while (status == 1);
            }
        }
        else if (flag == 1)
        {
            int opt;
            // The loader reads the saved mode before returning a screen choice. Its return
            // codes start at one, unlike gametype.
            // Read the save outside the replay loop. A restart still works after the loader
            // consumes the file.
            opt = loader(enemies);
            if (opt == 1)
            {
                int status;
                do
                {
                    status = player1(true, enemies);
                } while (status == 1);
            }
            else if (opt == 2)
            {
                int status;
                do
                {
                    status = player2(true, enemies);
                } while (status == 1);
            }
            else
            {
                Clock boxClock;
                float boxDuration = 3;
                sf::RectangleShape box(Vector2f(400, 250));
                box.setFillColor(Color(20, 20, 20, 230));
                box.setOutlineColor(Color::White);
                box.setOutlineThickness(3);
                box.setPosition((window.getSize().x - 400) / 2, (window.getSize().y - 250) / 2);
                Text txt("        oops !! looks like\nthere's nothing to resume", font, 24);
                txt.setPosition(420, 320);
                // Display the notice over the last menu frame before sleeping so the message
                // remains visible during the wait.
                window.draw(box);
                window.draw(txt);
                window.display();
                sleep(seconds(3));
            }
        }
        else if (flag == 2)
            scorewindow();
        else if (flag == 3)
            settings();
        else
            x = 0;
    }
    bgmusic.stop();
    window.clear();
    window.close();
}

int menu()
{
    Texture bgTexture;
    Sprite bgSprite;
    bgTexture.loadFromFile("assets/bg/background.jpg");
    bgSprite.setTexture(bgTexture);
    bgSprite.setOrigin((bgTexture.getSize()).x / 2.0f, (bgTexture.getSize()).y / 2.0f);
    bgSprite.setPosition((window.getSize()).x / 2.0f, (window.getSize()).y / 2.0f);
    resizeBg(bgSprite);

    RectangleShape btnNew(Vector2f(200, 50));
    btnNew.setPosition(510, 250);
    RectangleShape btnResume(Vector2f(200, 50));
    btnResume.setPosition(510, 320);
    RectangleShape btnScores(Vector2f(200, 50));
    btnScores.setPosition(510, 390);
    RectangleShape btnSettings(Vector2f(200, 50));
    btnSettings.setPosition(510, 460);
    RectangleShape btnExit(Vector2f(200, 50));
    btnExit.setPosition(510, 530);

    btnNew.setFillColor(normal);
    btnResume.setFillColor(normal);
    btnScores.setFillColor(normal);
    btnSettings.setFillColor(normal);
    btnExit.setFillColor(normal);

    // Button texts
    Text txtNew("New Game", font, 24);
    txtNew.setPosition(543, 260);
    Text txtResume("Resume", font, 24);
    txtResume.setPosition(560, 330);
    Text txtScores("High Scores", font, 24);
    txtScores.setPosition(526, 400);
    Text txtSettings("Settings", font, 24);
    txtSettings.setPosition(550, 470);
    Text txtExit("Exit", font, 24);
    txtExit.setPosition(585, 540);

    int selected = -1;
    int choice = -1;

    while (choice == -1)
    {
        Event event;
        while (window.pollEvent(event))
        {

            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseMoved)
            {
                // Button bounds are in view coordinates. Convert the mouse pixel before
                // testing it against the sprites.
                Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));

                // A move into the space between buttons must clear the previous highlight even
                // when no test below succeeds.
                selected = -1;
                if (btnNew.getGlobalBounds().contains(mouse))
                    selected = 0;
                else if (btnResume.getGlobalBounds().contains(mouse))
                    selected = 1;
                else if (btnScores.getGlobalBounds().contains(mouse))
                    selected = 2;
                else if (btnSettings.getGlobalBounds().contains(mouse))
                    selected = 3;
                else if (btnExit.getGlobalBounds().contains(mouse))
                    selected = 4;
            }

            // A click uses the last hover selection. It does not repeat the hit test at the
            // press coordinates.
            if (event.type == Event::MouseButtonPressed)
            {
                if (selected == 0)
                {
                    choice = 0;
                    click.play();
                }
                else if (selected == 1)
                {
                    choice = 1;
                    click.play();
                }
                else if (selected == 2)
                {
                    choice = 2;
                    click.play();
                }
                else if (selected == 3)
                {
                    choice = 3;
                    click.play();
                }
                else if (selected == 4)
                {
                    choice = 4;
                    click.play();
                }
            }
        }

        // Derive all colors from one selection so highlighting a new item also clears its
        // predecessor.
        btnNew.setFillColor(selected == 0 ? hover : normal);
        btnResume.setFillColor(selected == 1 ? hover : normal);
        btnScores.setFillColor(selected == 2 ? hover : normal);
        btnSettings.setFillColor(selected == 3 ? hover : normal);
        btnExit.setFillColor(selected == 4 ? hover : normal);

        window.clear();
        window.draw(bgSprite);

        window.draw(btnNew);
        window.draw(btnResume);
        window.draw(btnScores);
        window.draw(btnSettings);
        window.draw(btnExit);

        window.draw(txtNew);
        window.draw(txtResume);
        window.draw(txtScores);
        window.draw(txtSettings);
        window.draw(txtExit);

        window.display();
    }
    return choice;
}

int newgame()
{

    window.clear();

    Texture bgTexture;
    Sprite bgSprite;
    bgTexture.loadFromFile("assets/bg/bgnew.jpg");
    bgSprite.setTexture(bgTexture);
    bgSprite.setOrigin((bgTexture.getSize()).x / 2.0f, (bgTexture.getSize()).y / 2.0f);
    bgSprite.setPosition((window.getSize()).x / 2.0f, (window.getSize()).y / 2.0f);
    resizeBg(bgSprite);

    RectangleShape btnply1(Vector2f(200, 50));
    btnply1.setPosition(510, 300);
    RectangleShape btnply2(Vector2f(200, 50));
    btnply2.setPosition(510, 370);
    RectangleShape btnback(Vector2f(200, 50));
    btnback.setPosition(510, 440);

    btnply1.setFillColor(normal);
    btnply2.setFillColor(normal);
    btnback.setFillColor(normal);

    sf::Text txtply1("1 PLAYER", font, 24);
    txtply1.setPosition(557, 310);
    sf::Text txtply2("2 PLAYERS", font, 24);
    txtply2.setPosition(545, 380);
    sf::Text txtback("BACK", font, 24);
    txtback.setPosition(578, 450);

    int selected = -1;
    int choice = -1;

    while (choice == -1)
    {
        Event event;
        while (window.pollEvent(event))
        {

            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseMoved)
            {
                Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));

                selected = -1;
                if (btnply1.getGlobalBounds().contains(mouse))
                    selected = 0;
                else if (btnply2.getGlobalBounds().contains(mouse))
                    selected = 1;
                else if (btnback.getGlobalBounds().contains(mouse))
                    selected = 2;
            }

            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (selected == 0)
                {
                    choice = 0;
                    click.play();
                }
                else if (selected == 1)
                {
                    choice = 1;
                    click.play();
                }
                else if (selected == 2)
                {
                    choice = 2;
                    click.play();
                }
            }
        }

        btnply1.setFillColor(selected == 0 ? hover : normal);
        btnply2.setFillColor(selected == 1 ? hover : normal);
        btnback.setFillColor(selected == 2 ? hover : normal);

        window.clear();
        window.draw(bgSprite);

        window.draw(btnply1);
        window.draw(btnply2);
        window.draw(btnback);

        window.draw(txtply1);
        window.draw(txtply2);
        window.draw(txtback);

        window.display();
    }
    return choice;
}

int player1(bool flag, Sprite enemies[], const int ENEMY_COUNT)
{
    Loading();
    bgmusic.stop();
    bgcar.play();
    srand(time(0));

    RectangleShape scorebox(Vector2f(190.f, 90.f));
    scorebox.setFillColor(Color(0, 0, 0, 120));
    scorebox.setPosition(135, 80);
    Text boxlabel("Score", font, 24);
    boxlabel.setPosition(190, 80);
    Text numscore;
    numscore.setFont(font);
    float oldspeed = 0;
    float oldenemyspeed = 0;
    int oldgap = 0;

    float y1 = 0, y2 = 0;
    window.clear();

    Texture enemyTextures[4];
    // A fresh run selects its road texture here. A resumed run already
    // loaded the saved map before entering the player loop.
    if (isloaded)
        if (map_no == 1)
            sp1.loadFromFile("assets/bg/Road1.jpg");
        else if (map_no == 2)
            sp1.loadFromFile("assets/bg/Road2.jpg");

    car1.loadFromFile("assets/cars/yellow car.png");

    enemyTextures[0].loadFromFile("assets/cars/enemy1.png");
    enemyTextures[1].loadFromFile("assets/cars/enemy2.png");
    enemyTextures[2].loadFromFile("assets/cars/enemy3.png");
    enemyTextures[3].loadFromFile("assets/cars/enemy4.png");

    Plcar1.setTexture(car1);
    road1.setTexture(sp1);
    road2.setTexture(sp1);
    window.setVerticalSyncEnabled(true);
    // Position the two road copies one screen apart so the upper one scrolls into view.
    road1.setPosition(0, 0);
    road2.setPosition(0, -768);
    if (isloaded)
        Plcar1.setPosition(585, 570);
    Plcar1.setScale(0.20f, 0.20f);

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        // A resumed car can receive a different texture at its saved position. Only
        // coordinates are persisted.
        int type = rand() % 4;
        enemies[i].setTexture(enemyTextures[type]);
        enemies[i].setScale(0.20f, 0.20f);
        FloatRect b = enemies[i].getLocalBounds();
        // The x coordinate marks the center of the lane while y tracks the top edge of the
        // car.
        enemies[i].setOrigin(b.width / 2, 0);
        if (isloaded)
            enemies[i].setPosition(500, -500);
    }
    Clock clscore;
    Clock forspeed;

    startCountdown();
    // Start both clocks at the green light so the countdown contributes neither points nor a
    // difficulty step.
    clscore.restart();
    forspeed.restart();

    while (window.isOpen())
    {
        Time t = clscore.getElapsedTime();
        clockscore = t.asSeconds();
        numscore.setString(to_string(score + clockscore));
        numscore.setPosition(224, 130);
        numscore.setCharacterSize(20);
        speedupdater(forspeed);
        // Snapshot difficulty after the update so changes on this frame survive a pause.
        oldspeed = speed;
        oldenemyspeed = enemySpeed;
        oldgap = gap;

        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed ||
                (event.type == Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
            {
                bgcar.stop();
                int temp;
                temp = t.asSeconds();
                score = score + temp;
                int x = pause(enemies, oldspeed, oldenemyspeed, oldgap, clockscore);
                if (x == 2)
                {
                    game_save(enemies, oldspeed, oldenemyspeed, oldgap, clockscore);
                    // resetting the speeds
                    speed = 5.f;
                    enemySpeed = 7.f;
                    gap = 350.f;
                    bgmusic.play();
                    return 0;
                }
                else
                {
                    bgcar.play();
                    // The elapsed whole seconds were added to score on entry. Restarting
                    // here keeps the time spent in the pause menu out of the next segment.
                    clscore.restart();
                }
            }
        }
        // Independent key checks allow steering and forward movement in the same frame.
        if (Keyboard::isKeyPressed(Keyboard::Left))
            Plcar1.move(-playerSpeed, 0.f);
        if (Keyboard::isKeyPressed(Keyboard::Right))
            Plcar1.move(playerSpeed, 0.f);
        if (Keyboard::isKeyPressed(Keyboard::Up))
            Plcar1.move(0.f, -playerSpeed);
        if (Keyboard::isKeyPressed(Keyboard::Down))
            Plcar1.move(0.f, playerSpeed);

        // Clamp each axis separately so hitting a side wall still permits motion along it.
        if (Plcar1.getPosition().x < 376)
            Plcar1.setPosition(376, Plcar1.getPosition().y);
        if (Plcar1.getPosition().x > 798)
            Plcar1.setPosition(798, Plcar1.getPosition().y);
        if (Plcar1.getPosition().y < 40)
            Plcar1.setPosition(Plcar1.getPosition().x, 40);
        if (Plcar1.getPosition().y > 600)
            Plcar1.setPosition(Plcar1.getPosition().x, 600);

        road1.move(0, speed);
        road2.move(0, speed);

        y1 = road1.getPosition().y;
        y2 = road2.getPosition().y;

        for (int i = 0; i < ENEMY_COUNT; i++)
        {

            if (enemies[i].getPosition().y > window.getSize().y)
            {
                // Five lane centers run from 419.5 through 817.5 in steps of 99.5.
                float randomX = (((rand() % 5) + 1) * 99.5f) + 320;

                float highestY = window.getSize().y;
                for (int j = 0; j < ENEMY_COUNT; j++)
                {
                    // Exclude the recycled car so its off-screen position cannot determine its
                    // next spawn point.
                    if (i != j)
                    {
                        if (enemies[j].getPosition().y < highestY)
                        {
                            highestY = enemies[j].getPosition().y;
                        }
                    }
                }
                // Smaller y values sit farther up the road. The cap keeps a new car
                // above the viewport even when the rest of the traffic is near the bottom.
                float spawnY = highestY - gap;
                if (spawnY > -200.f)
                    spawnY = -200.f;
                enemies[i].setPosition(randomX, spawnY);

                int type = rand() % 4;
                enemies[i].setTexture(enemyTextures[type]);
            }
        }
        for (int i = 0; i < ENEMY_COUNT; i++)
        {
            FloatRect playerBounds = Plcar1.getGlobalBounds();
            // This rectangle captures the car before it moves. The intersection below uses
            // that snapshot for the whole check.
            FloatRect enemyBounds = enemies[i].getGlobalBounds();
            enemies[i].move(0, enemySpeed);
            // Shrink the tested player rectangle so minor visual overlap is tolerated.
            // Reducing only width and height leaves the top-left corner fixed and trims the
            // right and bottom edges.
            playerBounds.width -= 20;
            playerBounds.height -= 20;

            if (playerBounds.intersects(enemyBounds))
            {
                speed = 5.f;
                enemySpeed = 7.f;
                gap = 350.f;
                crash.play();
                bgcar.stop();
                sleep(seconds(1));
                bgmusic.play();
                // Record the completed run before clearing the banked score for another game.
                highscores(clockscore);
                isloaded = 1;
                int choice = drawGameOver(score, clockscore);
                score = 0;
                return choice;
            }
        }

        window.clear();
        if (y1 >= 768)
        {
            road1.setPosition(0, -768);
            road2.setPosition(0, 0);
        }
        if (y2 >= 768)
        {
            road2.setPosition(0, -768);
            road1.setPosition(0, 0);
        }
        window.draw(road1);
        window.draw(road2);
        for (int i = 0; i < ENEMY_COUNT; i++)
            window.draw(enemies[i]);
        window.draw(Plcar1);
        // Draw the score panel last so passing traffic cannot obscure its text.
        window.draw(scorebox);
        window.draw(boxlabel);
        window.draw(numscore);

        window.display();
    }
    bgmusic.play();
    return 0;
}

int player2(bool flag, Sprite enemies[], const int ENEMY_COUNT)
{
    Loading();
    bgmusic.stop();
    bgcar.play();
    srand(time(0));
    float oldspeed = 0;
    float oldenemyspeed = 0;
    int oldgap = 0;
    float y1 = 0, y2 = 0;

    window.clear();

    Texture enemyTextures[4];
    if (isloaded)
        if (map_no == 1)
            sp1.loadFromFile("assets/bg/Road1.jpg");
        else if (map_no == 2)
            sp1.loadFromFile("assets/bg/Road2.jpg");

    car1.loadFromFile("assets/cars/yellow car.png");
    car2.loadFromFile("assets/cars/blue car.png");

    enemyTextures[0].loadFromFile("assets/cars/enemy1.png");
    enemyTextures[1].loadFromFile("assets/cars/enemy2.png");
    enemyTextures[2].loadFromFile("assets/cars/enemy3.png");
    enemyTextures[3].loadFromFile("assets/cars/enemy4.png");

    Plcar1.setTexture(car1);
    Plcar2.setTexture(car2);
    road1.setTexture(sp1);
    road2.setTexture(sp1);
    window.setVerticalSyncEnabled(true);
    road1.setPosition(0, 0);
    road2.setPosition(0, -768);
    // A fresh race starts the drivers side by side. Loading preserves positions but reapplies
    // sprite scales.
    if (isloaded)
        Plcar1.setPosition(490, 570);
    Plcar1.setScale(0.20f, 0.20f);
    if (isloaded)
        Plcar2.setPosition(685, 570);
    Plcar2.setScale(0.20f, 0.20f);

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        int type = rand() % 4;
        enemies[i].setTexture(enemyTextures[type]);
        enemies[i].setScale(0.20f, 0.20f);
        FloatRect b = enemies[i].getLocalBounds();
        enemies[i].setOrigin(b.width / 2, 0);
        if (isloaded)
            enemies[i].setPosition(500, -500);
    }
    // The first two-player difficulty check includes countdown time because this clock starts
    // before GO.
    Clock forspeed;
    startCountdown();
    while (window.isOpen())
    {
        speedupdater(forspeed);
        Event event;

        oldspeed = speed;
        oldenemyspeed = enemySpeed;
        oldgap = gap;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
            {
                bgcar.stop();
                int x = pause(enemies, oldspeed, oldenemyspeed, oldgap);
                if (x == 2)
                {
                    // reseting the speeds
                    speed = 5.f;
                    enemySpeed = 7.f;
                    gap = 350.f;
                    bgmusic.play();
                    return 0;
                }
                else
                    bgcar.play();
            }
        }
        Vector2f oldpos1 = Plcar1.getPosition();
        Vector2f oldpos2 = Plcar2.getPosition();

        // Separate key groups let both drivers steer in one frame before the contact check.
        if (Keyboard::isKeyPressed(Keyboard::A))
            Plcar1.move(-playerSpeed, 0.f);
        if (Keyboard::isKeyPressed(Keyboard::D))
            Plcar1.move(playerSpeed, 0.f);
        if (Keyboard::isKeyPressed(Keyboard::W))
            Plcar1.move(0.f, -playerSpeed);
        if (Keyboard::isKeyPressed(Keyboard::S))
            Plcar1.move(0.f, playerSpeed);

        if (Keyboard::isKeyPressed(Keyboard::Left))
            Plcar2.move(-playerSpeed, 0.f);
        if (Keyboard::isKeyPressed(Keyboard::Right))
            Plcar2.move(playerSpeed, 0.f);
        if (Keyboard::isKeyPressed(Keyboard::Up))
            Plcar2.move(0.f, -playerSpeed);
        if (Keyboard::isKeyPressed(Keyboard::Down))
            Plcar2.move(0.f, playerSpeed);

        // Rewind both cars to their previous positions so input processing order gives neither
        // car priority on contact.
        if (Plcar1.getGlobalBounds().intersects(Plcar2.getGlobalBounds()))
        {
            Plcar1.setPosition(oldpos1);
            Plcar2.setPosition(oldpos2);
        }

        if (Plcar1.getPosition().x < 376)
            Plcar1.setPosition(376, Plcar1.getPosition().y);
        if (Plcar1.getPosition().x > 798)
            Plcar1.setPosition(798, Plcar1.getPosition().y);
        if (Plcar1.getPosition().y < 40)
            Plcar1.setPosition(Plcar1.getPosition().x, 40);
        if (Plcar1.getPosition().y > 600)
            Plcar1.setPosition(Plcar1.getPosition().x, 600);

        if (Plcar2.getPosition().x < 376)
            Plcar2.setPosition(376, Plcar2.getPosition().y);
        if (Plcar2.getPosition().x > 798)
            Plcar2.setPosition(798, Plcar2.getPosition().y);
        if (Plcar2.getPosition().y < 40)
            Plcar2.setPosition(Plcar2.getPosition().x, 40);
        if (Plcar2.getPosition().y > 600)
            Plcar2.setPosition(Plcar2.getPosition().x, 600);

        road1.move(0, speed);
        road2.move(0, speed);

        y1 = road1.getPosition().y;
        y2 = road2.getPosition().y;

        for (int i = 0; i < ENEMY_COUNT; i++)
        {
            enemies[i].move(0, enemySpeed);

            if (enemies[i].getPosition().y > window.getSize().y)
            {
                float randomX = (((rand() % 5) + 1) * 99.5f) + 315;

                float highestY = window.getSize().y;
                for (int j = 0; j < ENEMY_COUNT; j++)
                {
                    if (i != j)
                    {
                        if (enemies[j].getPosition().y < highestY)
                        {
                            highestY = enemies[j].getPosition().y;
                        }
                    }
                }
                float spawnY = highestY - gap;
                if (spawnY > -200.f)
                    spawnY = -200.f;
                enemies[i].setPosition(randomX, spawnY);
                int type = rand() % 4;
                enemies[i].setTexture(enemyTextures[type]);
            }
        }
        for (int i = 0; i < ENEMY_COUNT; i++)
        {
            // Collision
            FloatRect ply1Bounds = Plcar1.getGlobalBounds();
            FloatRect ply2Bounds = Plcar2.getGlobalBounds();
            FloatRect enemyBounds = enemies[i].getGlobalBounds();
            ply1Bounds.width -= 10;
            ply1Bounds.height -= 10;
            ply2Bounds.width -= 10;
            ply2Bounds.height -= 10;

            // The first matching branch returns immediately. If this car hits both players,
            // the player-one check decides the result.
            if (ply1Bounds.intersects(enemyBounds))
            {
                crash.play();
                bgcar.stop();
                sleep(seconds(1));
                // drawWinner expects the survivor's number. A crash by the yellow car awards
                // the race to player two.
                int choice = drawWinner(2);
                // reseting the speeds
                speed = 05.f;
                enemySpeed = 7.f;
                gap = 350.f;
                isloaded = 1;
                bgmusic.play();
                return choice;
            }
            if (ply2Bounds.intersects(enemyBounds))
            {
                crash.play();
                bgcar.stop();
                sleep(seconds(1));
                int choice = drawWinner(1);
                // reseting the speeds
                speed = 05.f;
                enemySpeed = 7.f;
                gap = 350.f;
                isloaded = 1;
                bgmusic.play();
                return choice;
            }
        }

        window.clear();

        if (y1 >= 768)
        {
            road1.setPosition(0, -768);
            road2.setPosition(0, 0);
        }
        if (y2 >= 768)
        {
            road2.setPosition(0, -768);
            road1.setPosition(0, 0);
        }

        window.draw(road1);
        window.draw(road2);

        for (int i = 0; i < ENEMY_COUNT; i++)
            window.draw(enemies[i]);

        window.draw(Plcar1);
        window.draw(Plcar2);
        window.display();
    }
    bgmusic.play();
    return 0;
}

int pause(Sprite enemies[], float oldspeed, float oldenemyspeed, int oldgap, int score)
{
    // The pause menu runs its own event loop. Its return code tells the race whether to
    // continue or leave.
    playerSpeed = 0.f;
    speed = 0.f;
    enemySpeed = 0.f;

    int choice = rand() % 2;
    Texture bgTexture;
    if (choice == 1)
        bgTexture.loadFromFile("assets/bg/bgpause1.jpg");
    else
        bgTexture.loadFromFile("assets/bg/bgpause2.jpg");
    Sprite bgSprite;
    bgSprite.setTexture(bgTexture);

    bgSprite.setOrigin((bgTexture.getSize()).x / 2.0f, (bgTexture.getSize()).y / 2.0f);
    bgSprite.setPosition((window.getSize()).x / 2.0f, (window.getSize()).y / 2.0f);

    resizeBg(bgSprite);

    RectangleShape box(Vector2f(400, 250));
    box.setFillColor(Color(20, 20, 20, 230));
    box.setOutlineColor(Color::White);
    box.setOutlineThickness(3);
    box.setPosition((window.getSize().x - 400) / 2, (window.getSize().y - 250) / 2);

    RectangleShape resumeBtn(sf::Vector2f(300, 60));
    resumeBtn.setPosition(box.getPosition().x + 50, box.getPosition().y + 50);
    RectangleShape backBtn(sf::Vector2f(300, 60));
    backBtn.setPosition(box.getPosition().x + 50, box.getPosition().y + 140);

    resumeBtn.setFillColor(normal);
    backBtn.setFillColor(normal);

    Text resumeTxt("Resume", font, 26);
    resumeTxt.setPosition(resumeBtn.getPosition().x + 101, resumeBtn.getPosition().y + 13);
    Text backTxt("Back to Main Menu", font, 26);
    backTxt.setPosition(backBtn.getPosition().x + 7, backBtn.getPosition().y + 13);

    // --- Pause Loop ---
    while (window.isOpen())
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left)
            {
                Vector2f mouse(Mouse::getPosition(window));
                if (resumeBtn.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    // Steering uses its base speed on resume. The road speed, traffic speed
                    // and spacing come from the paused run.
                    playerSpeed = 5.f;
                    speed = oldspeed;
                    enemySpeed = oldenemyspeed;
                    gap = oldgap;
                    return 1;
                }
                if (backBtn.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    // Save before restoring default speeds. The solo caller also writes a
                    // snapshot on return code 2.
                    game_save(enemies, oldspeed, oldenemyspeed, oldgap);
                    playerSpeed = 5.f;
                    speed = 5.f;
                    enemySpeed = 7.f;
                    ;
                    return 2;
                }
            }
        }

        // Refresh hover every frame, even when no mouse button event arrived.
        Vector2f mouse(Mouse::getPosition(window));
        if (resumeBtn.getGlobalBounds().contains(mouse))
            resumeBtn.setFillColor(hover);
        else
            resumeBtn.setFillColor(normal);

        if (backBtn.getGlobalBounds().contains(mouse))
            backBtn.setFillColor(hover);
        else
            backBtn.setFillColor(normal);

        window.draw(bgSprite);
        window.draw(box);
        window.draw(resumeBtn);
        window.draw(backBtn);
        window.draw(resumeTxt);
        window.draw(backTxt);
        window.display();
    }

    return -1;
}

int maps()
{
    Texture bgTex, btn1Tex, btn2Tex;
    bgTex.loadFromFile("assets/bg/bgmaps.jpg");
    btn1Tex.loadFromFile("assets/bg/Road1.jpg");
    btn2Tex.loadFromFile("assets/bg/Road2.jpg");

    Sprite background(bgTex);
    background.setScale(window.getSize().x / (float)bgTex.getSize().x,
                        window.getSize().y / (float)bgTex.getSize().y);

    RectangleShape btn1(Vector2f(260, 200));
    RectangleShape btn2(Vector2f(260, 200));

    btn1.setTexture(&btn1Tex);
    btn2.setTexture(&btn2Tex);

    btn1.setPosition(335, 310);
    btn2.setPosition(635, 310);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed)
            {
                // These choices are one-based because the saved map field uses 1 and 2 to
                // select the two road textures.
                Vector2i mouse = Mouse::getPosition(window);
                if (btn1.getGlobalBounds().contains(mouse.x, mouse.y))
                {
                    click.play();
                    return 1;
                }
                if (btn2.getGlobalBounds().contains(mouse.x, mouse.y))
                {
                    click.play();
                    return 2;
                }
            }
        }

        Vector2i mouse = Mouse::getPosition(window);
        btn1.setFillColor(btn1.getGlobalBounds().contains(mouse.x, mouse.y)
                              ? Color(180, 180, 180)
                              : Color::White);
        btn2.setFillColor(btn2.getGlobalBounds().contains(mouse.x, mouse.y)
                              ? Color(180, 180, 180)
                              : Color::White);
        // normal and hover colours (global variables) were not looking good here

        window.clear();
        window.draw(background);
        window.draw(btn1);
        window.draw(btn2);
        window.display();
    }

    return 0;
}

void Loading()
{
    int choice = rand() % 2;
    Texture lTexture;
    if (choice == 1)
        lTexture.loadFromFile("assets/bg/loading2.jpg");
    else
        lTexture.loadFromFile("assets/bg/loading1.jpg");

    Sprite lSprite(lTexture);
    float scaleX = (float)window.getSize().x / lTexture.getSize().x;
    float scaleY = (float)window.getSize().y / lTexture.getSize().y;
    lSprite.setScale(scaleX, scaleY);

    Text lText("Loading...", font, 30);
    lText.setFillColor(Color::White);
    lText.setPosition(window.getSize().x / 2.f - lText.getLocalBounds().width / 2.f,
                      window.getSize().y - 90);

    RectangleShape barBg(Vector2f(400.f, 20.f));
    barBg.setFillColor(Color(50, 50, 50, 180));
    barBg.setPosition(window.getSize().x / 2.f - 200.f, window.getSize().y - 50);
    RectangleShape bar(Vector2f(0.f, 20.f));
    bar.setFillColor(Color(0, 180, 0));
    bar.setPosition(window.getSize().x / 2.f - 200.f, window.getSize().y - 50);

    Clock clock;
    float duration = 4; //  7 seconds loading animation

    while (clock.getElapsedTime().asSeconds() < duration)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        // This bar measures elapsed splash time. Asset loading has no effect on the fill
        // fraction.
        float progress = clock.getElapsedTime().asSeconds() / duration;
        if (progress > 1.f)
            progress = 1.f;

        bar.setSize(Vector2f(400.f * progress, 20.f));

        window.clear();
        window.draw(lSprite);
        window.draw(lText);
        window.draw(barBg);
        window.draw(bar);
        window.display();
    }
}

void intro()
{
    SoundBuffer buffer1;
    Sound intro;
    buffer1.loadFromFile("assets/sound/intro.wav");
    intro.setBuffer(buffer1);
    intro.play();

    Texture lTexture;
    lTexture.loadFromFile("assets/bg/bgintro.jpg");

    Sprite lSprite(lTexture);

    // Scale image to window size
    float scaleX = (float)window.getSize().x / lTexture.getSize().x;
    float scaleY = (float)window.getSize().y / lTexture.getSize().y;
    lSprite.setScale(scaleX, scaleY);

    Clock clock;
    float duration = 7; //  7 seconds loading animation

    // LOADING BAR LOOP
    while (clock.getElapsedTime().asSeconds() < duration)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        float progress = clock.getElapsedTime().asSeconds() / duration;
        if (progress > 1.f)
            progress = 1.f;

        window.clear();
        window.draw(lSprite);
        window.display();
    }
}

int scorewindow()
{
    int scores[5];
    Texture bgTexture;
    Sprite bgSprite;
    bgTexture.loadFromFile("assets/bg/bscores.jpg");
    bgSprite.setTexture(bgTexture);
    bgSprite.setOrigin((bgTexture.getSize()).x / 2.0f, (bgTexture.getSize()).y / 2.0f);
    bgSprite.setPosition((window.getSize()).x / 2.0f, (window.getSize()).y / 2.0f);
    resizeBg(bgSprite);

    RectangleShape box(Vector2f(400, 250));
    box.setFillColor(Color(20, 20, 20, 230));
    box.setOutlineColor(Color::White);
    box.setOutlineThickness(3);
    box.setPosition((window.getSize().x - 400) / 2, (window.getSize().y - 250) / 2);

    RectangleShape btnback(sf::Vector2f(200, 50));
    btnback.setPosition(510, 495);
    btnback.setFillColor(normal);
    Text txtback("BACK", font, 24);
    txtback.setPosition(578, 505);

    ifstream fin("highscores.txt");
    // On a first launch there may be no score file. Keep all five display slots defined until
    // a run produces scores.
    if (!fin)
    {
        for (int i = 0; i < 5; i++)
        {
            scores[i] = 0;
        }
    }
    else if (fin)
    {
        int s[5], i = 0;
        // EOF can be detected on a later read. A trailing newline can cause an extra iteration
        // here.
        while (!fin.eof())
        {
            fin >> s[i];
            i++;
        }
        if (i < 4)
            highscores(0);
    }
    fin.close();
    // Reopen from the beginning because the earlier pass may have rewritten the leaderboard.
    ifstream file("highscores.txt");
    for (int i = 0; i < 5; i++)
    {
        file >> scores[i];
    }
    Text text[5];
    Text numbers("1.\n2.\n3.\n4.\n5.", font, 30);
    numbers.setFillColor(Color::White);
    numbers.setPosition((window.getSize().x - 700), (window.getSize().y - 452));
    for (int i = 0; i < 5; i++)
    {
        text[i].setFont(font);
        text[i].setCharacterSize(32);
        text[i].setFillColor(Color::White);
        text[i].setString(to_string(scores[i]));
        text[i].setPosition((window.getSize().x - 160) / 2 + 50,
                            (window.getSize().y - 250) / 2 + 30 + i * 40);
    }
    int selected = -1;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }
        if (event.type == Event::MouseMoved)
        {
            Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));
            selected = -1;
            if (btnback.getGlobalBounds().contains(mouse))
                selected = 1;
        }
        if (event.type == sf::Event::MouseButtonPressed)
        {
            if (selected == 1)
            {
                click.play();
                return 0;
            }
        }
        btnback.setFillColor(selected == 1 ? hover : normal);

        window.clear();
        window.draw(bgSprite);
        window.draw(box);
        for (int i = 0; i < 5; i++)
            window.draw(text[i]);
        window.draw(numbers);
        window.draw(btnback);
        window.draw(txtback);
        window.display();
    }
    return 0;
}

void sorter(int arr[5])
{
    for (int i = 0; i < 5; i++)
    {
        // Each exchange promotes a larger score to i. The rank is settled after the inner loop
        // finishes.
        for (int j = i + 1; j < 5; j++)
        {
            if (arr[i] < arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int highscores(int cscore)
{
    bool changes = 0;
    int Tscore = score + cscore;
    // Start missing ranks at zero so a short file still supplies five sortable values.
    int top5[5] = {0};
    ifstream scoreread;
    scoreread.open("highscores.txt");
    if (!scoreread)
    {
        ofstream scorewrite("highscores.txt");
        scorewrite.close();
        scoreread.open("highscores.txt");
    }
    int load = 0, i = 0;
    while (scoreread >> load && i < 5)
    {
        top5[i] = load;

        i++;
    }
    // Descending order puts the cutoff in slot four. A tie leaves the
    // table intact, while a replacement needs a second sort to find its rank.
    sorter(top5);
    if (Tscore > top5[4])
    {
        changes = 1;
        top5[4] = Tscore;
    }
    sorter(top5);
    scoreread.close();
    ofstream scorewrite;
    // Rewrite all five ranks together. Appending would leave old entries at the front of the
    // next read.
    scorewrite.open("highscores.txt");
    for (int j = 0; j < 5; j++)
    {
        scorewrite << top5[j] << "\n";
    }
    scorewrite.close();
    return changes;
}

void speedupdater(Clock &speedupdater)
{
    int seconds;
    Time T = speedupdater.getElapsedTime();
    seconds = T.asSeconds();
    // A long frame triggers one difficulty step. Restarting the clock
    // discards excess elapsed time instead of applying a burst of increases.
    if (seconds >= 1)
    {
        // The speed checks precede the increments, so the final step can slightly exceed a
        // threshold.
        if (speed <= 12)
            speed += 0.05;
        if (enemySpeed <= 14)
            enemySpeed += 0.07;
        if (gap > 225)
            gap -= 4;
        speedupdater.restart();
    }
}

// The game mode determines which player positions and score fields are written.
void game_save(Sprite enemies[], float oldspeed, float oldenemyspeed, int oldgap, int score)
{
    ofstream gamesave;
    // Opening the output replaces the previous save. Both modes share one resume slot.
    gamesave.open("savedgame.txt");
    gamesave << gametype << "\n";
    gamesave << map_no << "\n";
    gamesave << Plcar1.getPosition().x << " " << Plcar1.getPosition().y << "\n";
    if (gametype)
        gamesave << Plcar2.getPosition().x << " " << Plcar2.getPosition().y << "\n";
    for (int i = 0; i < 4; i++)
    {
        gamesave << enemies[i].getPosition().x << " " << enemies[i].getPosition().y << "\n";
    }
    // The pause screen zeroes the live movement speeds. Save the pre-pause values to resume at
    // the same difficulty.
    gamesave << oldspeed << "\n";
    gamesave << oldenemyspeed << "\n";
    gamesave << oldgap << "\n";
    // Only the solo variant stores a score in the final field.
    if (!gametype)
        gamesave << score;
    gamesave.close();
}

// The loader consumes the saved slot after reading its fields.
int loader(Sprite enemies[])
{
    // Zero keeps the saved positions. Falling back to one lets the race setup initialize fresh
    // positions if opening fails.
    isloaded = 0;
    int loadGametype, loadMap;
    float x, y;
    ifstream save("savedgame.txt");
    if (!save)
    {
        isloaded = 1;
        return 0;
    }
    // Read the mode first so the remaining fields can be consumed in their written order.
    save >> loadGametype >> loadMap;
    if (loadMap == 1)
        sp1.loadFromFile("assets/bg/Road1.jpg");
    else if (loadMap == 2)
        sp1.loadFromFile("assets/bg/Road2.jpg");
    save >> x >> y;
    Plcar1.setPosition(x, y);
    if (loadGametype == 1)
    {
        save >> x >> y;
        Plcar2.setPosition(x, y);
    }
    // Both modes store four coordinate pairs here. Reading a different
    // number would shift the following speed and spacing fields.
    for (int i = 0; i < 4; i++)
    {
        save >> x >> y;
        enemies[i].setPosition(x, y);
    }
    save >> speed;
    save >> enemySpeed;
    save >> gap;
    // Solo saves end with a score after the movement values. A two-player save ends at gap.
    if (loadGametype == 0)
    {
        int savedScore;
        save >> savedScore;
        score = savedScore;
        save.close();
        remove("savedgame.txt");
        return 1;
    }
    save.close();
    remove("savedgame.txt");

    return 2;
}

int drawGameOver(int score, int clockscore)
{
    Text titleText("GAME OVER", font, 70);
    titleText.setFillColor(Color::Red);
    titleText.setOutlineColor(Color::Black);
    titleText.setOutlineThickness(3);
    FloatRect tRect = titleText.getLocalBounds();
    // The glyph bounds can begin away from the text origin. Include those offsets when
    // aligning the visible title.
    titleText.setOrigin(tRect.left + tRect.width / 2.0f, tRect.top + tRect.height / 2.0f);
    titleText.setPosition(window.getSize().x / 2.0f, 200);

    // Combine the points banked before pauses with the current clock segment to match the
    // leaderboard calculation.
    Text scoreText("Final Score: " + to_string(score + clockscore), font, 40);
    scoreText.setFillColor(Color::White);
    scoreText.setOutlineColor(Color::Black);
    scoreText.setOutlineThickness(2);
    FloatRect sRect = scoreText.getLocalBounds();
    scoreText.setOrigin(sRect.left + sRect.width / 2.0f, sRect.top + sRect.height / 2.0f);
    scoreText.setPosition(window.getSize().x / 2.0f, 300);

    Vector2f btnSize(300, 60);

    RectangleShape btnRestart(btnSize);
    btnRestart.setOrigin(btnSize.x / 2, btnSize.y / 2);
    btnRestart.setPosition(window.getSize().x / 2, 450);
    btnRestart.setFillColor(normal);
    Text txtRestart("RESTART", font, 24);
    FloatRect rRect = txtRestart.getLocalBounds();
    txtRestart.setOrigin(rRect.left + rRect.width / 2.0f, rRect.top + rRect.height / 2.0f);
    txtRestart.setPosition(btnRestart.getPosition());

    RectangleShape btnMenu(btnSize);
    btnMenu.setOrigin(btnSize.x / 2, btnSize.y / 2);
    btnMenu.setPosition(window.getSize().x / 2, 530);
    btnMenu.setFillColor(normal);
    Text txtMenu("MAIN MENU", font, 24);
    FloatRect mRect = txtMenu.getLocalBounds();
    txtMenu.setOrigin(mRect.left + mRect.width / 2.0f, mRect.top + mRect.height / 2.0f);
    txtMenu.setPosition(btnMenu.getPosition());

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return 0;
            }

            Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));

            if (btnRestart.getGlobalBounds().contains(mousePos))
                btnRestart.setFillColor(hover);
            else
                btnRestart.setFillColor(normal);

            if (btnMenu.getGlobalBounds().contains(mousePos))
                btnMenu.setFillColor(hover);
            else
                btnMenu.setFillColor(normal);

            if (event.type == Event::MouseButtonPressed &&
                event.mouseButton.button == Mouse::Left)
            {
                if (btnRestart.getGlobalBounds().contains(mousePos))
                {
                    click.play();
                    return 1;
                }
                if (btnMenu.getGlobalBounds().contains(mousePos))
                {
                    click.play();
                    return 0;
                }
            }

            // Keyboard shortcuts return the same codes as the buttons so the caller handles
            // both replay paths.
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::R)
                    return 1;
                if (event.key.code == Keyboard::Escape)
                    return 0;
            }
        }

        window.clear(Color(50, 0, 0)); // Dark Red Background

        window.draw(titleText);
        window.draw(scoreText);

        window.draw(btnRestart);
        window.draw(txtRestart);

        window.draw(btnMenu);
        window.draw(txtMenu);

        window.display();
    }
    return 0;
}

int drawWinner(int playerNum)
{
    // Player numbers start at one and also select the matching yellow or blue car color.
    string winMsg = (playerNum == 1) ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
    Color winColor = (playerNum == 1) ? Color::Yellow : Color::Cyan;

    Text titleText(winMsg, font, 60);
    titleText.setFillColor(winColor);
    titleText.setOutlineColor(Color::Black);
    titleText.setOutlineThickness(3);
    FloatRect tRect = titleText.getLocalBounds();
    titleText.setOrigin(tRect.left + tRect.width / 2.0f, tRect.top + tRect.height / 2.0f);
    titleText.setPosition(window.getSize().x / 2.0f, 200);

    Vector2f btnSize(300, 60);

    RectangleShape btnRematch(btnSize);
    btnRematch.setOrigin(btnSize.x / 2, btnSize.y / 2);
    btnRematch.setPosition(window.getSize().x / 2, 400);
    btnRematch.setFillColor(normal);
    Text txtRematch("REMATCH", font, 24);
    FloatRect rRect = txtRematch.getLocalBounds();
    txtRematch.setOrigin(rRect.left + rRect.width / 2.0f, rRect.top + rRect.height / 2.0f);
    txtRematch.setPosition(btnRematch.getPosition());

    RectangleShape btnMenu(btnSize);
    btnMenu.setOrigin(btnSize.x / 2, btnSize.y / 2);
    btnMenu.setPosition(window.getSize().x / 2, 480);
    btnMenu.setFillColor(normal);
    Text txtMenu("MAIN MENU", font, 24);
    FloatRect mRect = txtMenu.getLocalBounds();
    txtMenu.setOrigin(mRect.left + mRect.width / 2.0f, mRect.top + mRect.height / 2.0f);
    txtMenu.setPosition(btnMenu.getPosition());

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return 0;
            }

            Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));

            if (btnRematch.getGlobalBounds().contains(mousePos))
                btnRematch.setFillColor(hover);
            else
                btnRematch.setFillColor(normal);

            if (btnMenu.getGlobalBounds().contains(mousePos))
                btnMenu.setFillColor(hover);
            else
                btnMenu.setFillColor(normal);

            if (event.type == Event::MouseButtonPressed &&
                event.mouseButton.button == Mouse::Left)
            {
                if (btnRematch.getGlobalBounds().contains(mousePos))
                {
                    click.play();
                    return 1; // Restart
                }
                if (btnMenu.getGlobalBounds().contains(mousePos))
                {
                    click.play();
                    return 0; // Menu
                }
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::R)
                    return 1;
                if (event.key.code == Keyboard::Escape)
                    return 0;
            }
        }

        window.clear(Color(20, 20, 20)); // Dark Grey Background
        window.draw(titleText);

        window.draw(btnRematch);
        window.draw(txtRematch);

        window.draw(btnMenu);
        window.draw(txtMenu);

        window.display();
    }
    return 0;
}

void startCountdown()
{
    Text countText("", font, 150);
    countText.setFillColor(Color::Red);
    countText.setOutlineColor(Color::Black);
    countText.setOutlineThickness(5);
    countText.setPosition(window.getSize().x / 2 - 50, window.getSize().y / 2 - 100);

    Clock clock;
    // Reserve the fourth second for GO after three one-second number displays.
    while (clock.getElapsedTime().asSeconds() < 4.0f)
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        // Select the label from elapsed time on every frame. A slow frame can
        // skip a number without extending that number's display interval.
        float time = clock.getElapsedTime().asSeconds();
        if (time < 1.0f)
        {
            countText.setString("3");
            countText.setFillColor(Color::Red);
        }
        else if (time < 2.0f)
        {
            countText.setString("2");
            countText.setFillColor(Color(255, 165, 0));
        }
        else if (time < 3.0f)
        {
            countText.setString("1");
            countText.setFillColor(Color::Yellow);
        }
        else
        {
            countText.setString("GO!");
            countText.setFillColor(Color::Green);
            countText.setPosition(window.getSize().x / 2 - 120, window.getSize().y / 2 - 100);
        }

        window.clear();
        window.draw(road1);
        window.draw(road2);
        window.draw(Plcar1);
        // Drawing the second driver only in versus mode keeps an old sprite out of a solo
        // countdown.
        if (gametype == 1)
        {
            window.draw(Plcar2);
        }
        window.draw(countText);
        window.display();
    }
}

int settings()
{
    Texture bgTexture;
    if (!bgTexture.loadFromFile("assets/bg/bgsettings.jpg"))
        cout << "Error BG\n";
    Sprite bgSprite;
    bgSprite.setTexture(bgTexture);
    resizeBg(bgSprite);
    bgSprite.setOrigin((bgTexture.getSize()).x / 2.0f, (bgTexture.getSize()).y / 2.0f);
    bgSprite.setPosition((window.getSize()).x / 2.0f, (window.getSize()).y / 2.0f);

    Vector2f btnSize(300, 60);
    RectangleShape btnBack(btnSize);
    btnBack.setPosition(window.getSize().x / 2 - 150, 450);
    btnBack.setFillColor(normal);

    Text txtMusic("Music Volume", font, 30);
    txtMusic.setPosition(window.getSize().x / 2 - 150, 250);

    RectangleShape barMusicBg(Vector2f(300, 20));
    barMusicBg.setPosition(window.getSize().x / 2 - 150, 300);
    barMusicBg.setFillColor(Color(50, 50, 50));

    RectangleShape barMusicFill(Vector2f(0, 20));
    barMusicFill.setPosition(window.getSize().x / 2 - 150, 300);
    barMusicFill.setFillColor(Color::Green);

    RectangleShape btnMusicMinus(Vector2f(40, 40));
    btnMusicMinus.setPosition(window.getSize().x / 2 - 210, 290);
    RectangleShape btnMusicPlus(Vector2f(40, 40));
    btnMusicPlus.setPosition(window.getSize().x / 2 + 170, 290);
    btnMusicMinus.setFillColor(normal);
    btnMusicPlus.setFillColor(normal);

    Text txtMinus1("-", font, 30);
    txtMinus1.setPosition(btnMusicMinus.getPosition().x + 13,
                          btnMusicMinus.getPosition().y - 2);
    Text txtPlus1("+", font, 30);
    txtPlus1.setPosition(btnMusicPlus.getPosition().x + 10, btnMusicPlus.getPosition().y - 2);

    Text txtSound("SFX Volume", font, 30);
    txtSound.setPosition(window.getSize().x / 2 - 150, 350);

    RectangleShape barSoundBg(Vector2f(300, 20));
    barSoundBg.setPosition(window.getSize().x / 2 - 150, 400);
    barSoundBg.setFillColor(Color(50, 50, 50));

    RectangleShape barSoundFill(Vector2f(0, 20));
    barSoundFill.setPosition(window.getSize().x / 2 - 150, 400);
    barSoundFill.setFillColor(Color::Yellow);

    RectangleShape btnSoundMinus(Vector2f(40, 40));
    btnSoundMinus.setPosition(window.getSize().x / 2 - 210, 390);
    RectangleShape btnSoundPlus(Vector2f(40, 40));
    btnSoundPlus.setPosition(window.getSize().x / 2 + 170, 390);
    btnSoundMinus.setFillColor(normal);
    btnSoundPlus.setFillColor(normal);

    Text txtMinus2("-", font, 30);
    txtMinus2.setPosition(btnSoundMinus.getPosition().x + 13,
                          btnSoundMinus.getPosition().y - 2);
    Text txtPlus2("+", font, 30);
    txtPlus2.setPosition(btnSoundPlus.getPosition().x + 10, btnSoundPlus.getPosition().y - 2);
    Text txtBack("BACK", font, 24);
    txtBack.setPosition(btnBack.getPosition().x + 115, btnBack.getPosition().y + 15);

    while (window.isOpen())
    {
        float volMusic = bgmusic.getVolume();
        float volSound = bgcar.getVolume();

        // Each volume point corresponds to three pixels on the 300-pixel track.
        barMusicFill.setSize(Vector2f(300 * (volMusic / 100.f), 20));
        barSoundFill.setSize(Vector2f(300 * (volSound / 100.f), 20));

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return 0;
            }
            Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));
            if (btnBack.getGlobalBounds().contains(mouse))
                btnBack.setFillColor(hover);
            else
                btnBack.setFillColor(normal);
            if (btnMusicMinus.getGlobalBounds().contains(mouse))
                btnMusicMinus.setFillColor(hover);
            else
                btnMusicMinus.setFillColor(normal);
            if (btnMusicPlus.getGlobalBounds().contains(mouse))
                btnMusicPlus.setFillColor(hover);
            else
                btnMusicPlus.setFillColor(normal);
            if (btnSoundMinus.getGlobalBounds().contains(mouse))
                btnSoundMinus.setFillColor(hover);
            else
                btnSoundMinus.setFillColor(normal);
            if (btnSoundPlus.getGlobalBounds().contains(mouse))
                btnSoundPlus.setFillColor(hover);
            else
                btnSoundPlus.setFillColor(normal);

            if (event.type == Event::MouseButtonPressed &&
                event.mouseButton.button == Mouse::Left)
            {
                if (btnBack.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    return 0;
                }
                if (btnMusicMinus.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    // A ten-point step can cross the lower bound for a non-multiple of ten.
                    // Clamp before passing the value to SFML.
                    float newVol = bgmusic.getVolume() - 10;
                    if (newVol < 0)
                        newVol = 0;
                    bgmusic.setVolume(newVol);
                }
                if (btnMusicPlus.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    float newVol = bgmusic.getVolume() + 10;
                    if (newVol > 100)
                        newVol = 100;
                    bgmusic.setVolume(newVol);
                }
                if (btnSoundMinus.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    // The engine volume supplies the starting value for all three effects.
                    // Music has its own independent controls.
                    float newVol = bgcar.getVolume() - 10;
                    if (newVol < 0)
                        newVol = 0;
                    bgcar.setVolume(newVol);
                    click.setVolume(newVol);
                    crash.setVolume(newVol);
                }
                if (btnSoundPlus.getGlobalBounds().contains(mouse))
                {
                    click.play();
                    float newVol = bgcar.getVolume() + 10;
                    if (newVol > 100)
                        newVol = 100;
                    bgcar.setVolume(newVol);
                    click.setVolume(newVol);
                    crash.setVolume(newVol);
                }
            }
        }
        window.clear();
        window.draw(bgSprite);
        window.draw(txtMusic);
        window.draw(barMusicBg);
        window.draw(barMusicFill);
        window.draw(btnMusicMinus);
        window.draw(txtMinus1);
        window.draw(btnMusicPlus);
        window.draw(txtPlus1);
        window.draw(txtSound);
        window.draw(barSoundBg);
        window.draw(barSoundFill);
        window.draw(btnSoundMinus);
        window.draw(txtMinus2);
        window.draw(btnSoundPlus);
        window.draw(txtPlus2);
        window.draw(btnBack);
        window.draw(txtBack);
        window.display();
    }
    return 0;
}

void resizeBg(Sprite &sprite)
{
    // The caller must attach a texture with nonzero dimensions before computing either scale
    // factor.
    Vector2u texSize = sprite.getTexture()->getSize();
    Vector2u winSize = window.getSize();

    // Separate axis ratios fill the entire window. A window with a
    // different aspect ratio stretches the artwork to match.
    float scaleX = float(winSize.x) / texSize.x;
    float scaleY = float(winSize.y) / texSize.y;

    sprite.setScale(scaleX, scaleY);
}