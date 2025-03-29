#include <time.h>

#include <SFML/Graphics.hpp>
#include <iostream>

using namespace sf;

int wscr = 1176;
int hscr = 588;
Font font;
Text text;

void anim() {
    int wscr = 1200;  // ширина окна
    int hscr = 600;   // высота окна

    int w = 1620;  // ширина текстуры
    int h = 256;   // высота текстуры

    RenderWindow window_anim(VideoMode(wscr, hscr), "Animations");

    font.loadFromFile("font/CastoroTitling-Regular.ttf");

    Texture herotexture, background;

    herotexture.loadFromFile("images/Animation/BB8.png");
    background.loadFromFile("images/Animation/background.jpg");

    Sprite bckgrnd(background);

    Sprite herosprite;
    herosprite.setTexture(herotexture);
    herosprite.setTextureRect(IntRect(0, 0, w / 9, h));

    herosprite.setPosition(w / 9 - 10, hscr - h);

    float CurrentFrame = 0;  // хранит текущий кадр

    Clock clock;

    float dx = 0.1;

    while (window_anim.isOpen()) {
        float time =
            clock.getElapsedTime()
                .asMicroseconds();  // время с прошлого кадра в микросекундах

        clock.restart();    // сбрасывает часы
        time = time / 700;  // множитель задаёт скорость движения персонажа

        Event event_anim;

        while (window_anim.pollEvent(event_anim)) {
            if (event_anim.type == Event::Closed)
                window_anim.close();
            if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                window_anim.close();
            }

            if (Keyboard::isKeyPressed(Keyboard::Right)) {
                dx = 0.1;
            }
            if (Keyboard::isKeyPressed(Keyboard::Left)) {
                dx = -0.1;
            }
        }

        CurrentFrame += 0.005 * time;
        if (CurrentFrame > 9)
            CurrentFrame -= 9;

        herosprite.setTextureRect(
            IntRect(w / 9 * int(CurrentFrame), 0, w / 10, h));

        if (herosprite.getPosition().x > wscr - w / 9)  // вправо
        {
            dx = -1 * dx;
        } else if (herosprite.getPosition().x < w / 9 - 40) {  // влево
            dx = -1 * dx;
            ;
        }

        herosprite.setScale(dx * 10 * 0.85, 0.85);

        herosprite.move(dx * time, 0);

        std::string str =
            "Coord: " + std::to_string(herosprite.getPosition().x);
        text.setFont(font);
        text.setPosition(wscr - 250, 20);
        text.setString(str);
        text.setCharacterSize(24);
        text.setFillColor(Color::White);
        text.setStyle(Text::Bold);
        window_anim.draw(bckgrnd);

        text.setString(str);
        window_anim.draw(text);

        str = "Movement change: <- ->";
        text.setPosition(10, 20);
        text.setString(str);

        window_anim.draw(text);
        window_anim.draw(herosprite);
        window_anim.display();
    }
    window_anim.close();
}

const int M = 20;
const int N = 10;

int field[M][N] = {0};

struct Point {
    int x, y;
} a[4], b[4];

int figures[7][4] = {
    1, 3, 5, 7,  // I
    2, 4, 5, 7,  // Z
    3, 5, 4, 6,  // S
    3, 5, 4, 7,  // T
    2, 3, 5, 7,  // L
    3, 5, 7, 6,  // J
    2, 3, 4, 5,  // O
};

bool check() {
    for (int i = 0; i < 4; i++)
        if (a[i].x < 0 || a[i].x >= N || a[i].y >= M)
            return 0;
        else if (field[a[i].y][a[i].x])
            return 0;

    return 1;
};

void tetris() {
    srand(time(0));

    RenderWindow window_tetris(VideoMode(320, 480), "Tetris");

    Texture t1, t2, t3;

    t1.loadFromFile("images/Tetris/tiles.png");
    t2.loadFromFile("images/Tetris/background3.png");
    t3.loadFromFile("images/Tetris/frame3.png");
    font.loadFromFile("font/CastoroTitling-Regular.ttf");

    Sprite s(t1), background(t2), frame(t3);

    int dx = 0;
    bool rotate = 0;
    int colorNum = 1;
    float timer = 0, delay = 0.3;
    bool newgame = true;
    bool endGame = false;
    int delline = 0;
    Clock clock;

    while (window_tetris.isOpen()) {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;

        Event e;
        while (window_tetris.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window_tetris.close();
            }

            if (e.type == Event::KeyPressed)
                if (e.key.code == Keyboard::Up)
                    rotate = true;
                else if (e.key.code == Keyboard::Left)
                    dx = -1;
                else if (e.key.code == Keyboard::Right)
                    dx = 1;
            if (e.key.code == Keyboard::Escape) {
                window_tetris.close();
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Down))
            delay = 0.05;

        // Движение по горизонтали
        for (int i = 0; i < 4; i++) {
            b[i] = a[i];
            a[i].x += dx;
        }
        if (!check())
            for (int i = 0; i < 4; i++) a[i] = b[i];

        // Поворот
        if (rotate) {
            Point p = a[1];  // центр вращения
            for (int i = 0; i < 4; i++) {
                int x = a[i].y - p.y;
                int y = a[i].x - p.x;
                a[i].x = p.x - x;
                a[i].y = p.y + y;
            }
            if (!check())
                for (int i = 0; i < 4; i++) a[i] = b[i];
        }

        // Шаг вниз
        if (timer > delay) {
            for (int i = 0; i < 4; i++) {
                b[i] = a[i];
                a[i].y += 1;
            }

            if (!check()) {
                for (int i = 0; i < 4; i++) field[b[i].y][b[i].x] = colorNum;
                colorNum = 1 + rand() % 7;
                int n = rand() % 7;
                for (int i = 0; i < 4; i++) {
                    a[i].x = figures[n][i] % 2;
                    a[i].y = figures[n][i] / 2;
                }
            }
            timer = 0;
        }

        if (newgame) {
            int n = rand() % 7;
            for (int i = 0; i < 4; i++) {
                a[i].x = figures[n][i] % 2;
                a[i].y = figures[n][i] / 2;
            }
            newgame = false;
        }

        // Проверка заполненных линий
        int k = M - 1;
        for (int i = M - 1; i > 0; i--) {
            int count = 0;
            for (int j = 0; j < N; j++) {
                if (field[i][j])
                    count++;
                field[k][j] = field[i][j];
            }
            if (count < N)
                k--;
            else
                delline++;
        }

        dx = 0;
        rotate = 0;
        delay = 0.3;

        window_tetris.draw(background);

        if (!endGame)
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++) {
                    if (field[i][j] == 0)
                        continue;
                    if (field[0][i])
                        endGame = true;
                    s.setTextureRect(IntRect(field[i][j] * 18, 0, 18, 18));
                    s.setPosition(j * 18, i * 18);
                    s.move(28, 31);
                    window_tetris.draw(s);
                }

        if (!endGame)
            for (int i = 0; i < 4; i++) {
                s.setTextureRect(IntRect(colorNum * 18, 0, 18, 18));
                s.setPosition(a[i].x * 18, a[i].y * 18);
                s.move(28, 31);
                window_tetris.draw(s);
            }

        if (endGame) {
            std::string str = "Game over";
            text.setFont(font);
            text.setPosition(35, 200);
            text.setString(str);
            text.setCharacterSize(24);
            text.setFillColor(Color::Red);
            text.setStyle(Text::Bold);
            window_tetris.draw(text);

            str = "Your score is: " + std::to_string(delline);
            text.setString(str);
            text.setFillColor(Color::Blue);
            ;
            text.setPosition(60, 400);
            window_tetris.draw(text);
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++) field[i][j] = 0;
        } else {
            std::string str = "Score: " + std::to_string(delline);
            text.setFont(font);
            text.setPosition(60, 400);
            text.setString(str);
            text.setCharacterSize(24);
            text.setFillColor(Color::Red);
            text.setStyle(Text::Bold | Text::Underlined);
            window_tetris.draw(text);
        }

        window_tetris.display();
    }

    window_tetris.close();
}

void grz() {
    std::string folder_path = "images/SplashScreen/Earth";

    // Загрузка кадров из папки
    std::vector<sf::Texture> frames;
    for (int i = 0; i < 300; i++) {
        std::string file_path = folder_path + "/" + std::to_string(i) + ".gif";
        sf::Texture frame;
        if (!frame.loadFromFile(file_path)) {
            std::cerr << "Error loading frame " << i << std::endl;
            break;
        }
        frames.push_back(frame);
    }

    RenderWindow window_grz(
        VideoMode(frames[0].getSize().x, frames[0].getSize().y), "Animation");
    window_grz.setFramerateLimit(60);

    // Воспроизведение анимации
    int current_frame = 0;
    Sprite sprite;
    sprite.setTexture(frames[current_frame]);
    while (window_grz.isOpen()) {
        Event event_grz;
        while (window_grz.pollEvent(event_grz)) {
            if (event_grz.type == Event::Closed) {
                window_grz.close();
            }
            if (event_grz.key.code == Keyboard::Escape)
                window_grz.close();
        }

        // Обновление спрайта
        sprite.setTexture(frames[current_frame]);

        // Отрисовка спрайта
        window_grz.clear();
        window_grz.draw(sprite);
        window_grz.display();

        // Переход к следующему кадру
        current_frame = (current_frame + 1) % frames.size();
    }

    window_grz.close();
}

void AboutAutor() {
    int wscr = 960;  // ширина окна
    int hscr = 540;  // высота окна

    RenderWindow window_about(VideoMode(wscr, hscr), "About autor");

    Texture about;
    Clock clock;

    about.loadFromFile("images/About/AboutAutor.png");
    Sprite sAbout;
    sAbout.setTexture(about);
    sAbout.setPosition(0, 0);

    while (window_about.isOpen()) {
        Event event_about;

        while (window_about.pollEvent(event_about)) {
            if (event_about.type == Event::Closed)
                window_about.close();
            if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                window_about.close();
            }
        }

        window_about.draw(sAbout);
        window_about.display();
    }
}

int main() {
    Font font;
    Text text;
    font.loadFromFile("CyrilicOld.ttf");
    RenderWindow window(VideoMode(wscr, hscr), "Menu");

    Texture menuTexture1, menuTexture2, menuTexture3, menuTexture4,
        menuTexture5, aboutTexture, menuBackground;
    menuTexture1.loadFromFile("images/Menu/Анимация.png");
    menuTexture2.loadFromFile("images/Menu/Тетрис.png");
    menuTexture3.loadFromFile("images/Menu/Графическая заставка.png");
    menuTexture4.loadFromFile("images/Menu/Об авторе.png");
    menuTexture5.loadFromFile("images/Menu/Выход.png");

    menuBackground.loadFromFile("images/Menu/background.png");
    Sprite menu1(menuTexture1), menu2(menuTexture2), menu3(menuTexture3),
        menu4(menuTexture4), menu5(menuTexture5), menuBg(menuBackground);
    bool isMenu = 1;
    int menuNum = 0;
    menu1.setPosition(100, 30);
    menu2.setPosition(100, 90);
    menu3.setPosition(100, 150);
    menu4.setPosition(100, 210);
    menu5.setPosition(100, 270);
    menuBg.setPosition(345, 0);

    while (isMenu) {
        menu1.setColor(Color::White);
        menu2.setColor(Color::White);
        menu3.setColor(Color::White);
        menu4.setColor(Color::White);
        menu5.setColor(Color::White);
        menuNum = 0;
        window.clear(Color(129, 181, 221));

        if (IntRect(100, 30, 105, 30).contains(Mouse::getPosition(window))) {
            menu1.setColor(Color::Blue);
            menuNum = 1;
        }
        if (IntRect(100, 90, 70, 30).contains(Mouse::getPosition(window))) {
            menu2.setColor(Color::Blue);
            menuNum = 2;
        }
        if (IntRect(100, 150, 220, 30).contains(Mouse::getPosition(window))) {
            menu3.setColor(Color::Blue);
            menuNum = 3;
        }
        if (IntRect(100, 210, 103, 30).contains(Mouse::getPosition(window))) {
            menu4.setColor(Color::Blue);
            menuNum = 4;
        }
        if (IntRect(100, 270, 67, 30).contains(Mouse::getPosition(window))) {
            menu5.setColor(Color::Blue);
            menuNum = 5;
        }

        Event event_menu;
        while (window.pollEvent(event_menu)) {
            if (event_menu.type == Event::Closed) {
                window.close();
                return 0;
            }

            if (event_menu.type == Event::KeyPressed)
                if (event_menu.key.code == Keyboard::Escape) {
                    window.close();
                    return 0;
                }
        }

        if (Mouse::isButtonPressed(Mouse::Left)) {
            if (menuNum == 1) {
                window.setActive(false);
                window.setVisible(false);
                anim();
                window.setActive(true);
                window.setVisible(true);
            }
            if (menuNum == 2) {
                window.setActive(false);
                window.setVisible(false);
                tetris();
                window.setActive(true);
                window.setVisible(true);
            }
            if (menuNum == 3) {
                window.setActive(false);
                window.setVisible(false);
                grz();
                window.setActive(true);
                window.setVisible(true);
            }
            if (menuNum == 4) {
                window.setActive(false);
                window.setVisible(false);
                AboutAutor();
                window.setActive(true);
                window.setVisible(true);
            }
            if (menuNum == 5) {
                window.close();
                return 0;
            }
        }

        window.draw(menuBg);
        window.draw(menu1);
        window.draw(menu2);
        window.draw(menu3);
        window.draw(menu4);
        window.draw(menu5);

        window.display();
    }

    return 0;
}