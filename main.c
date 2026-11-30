#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#define WIDTH 105
#define HEIGHT 52

#define PINK 213
#define BRIGHT 205
#define DARK 201
#define GREEN 114
#define WHITE 15
#define GRAY 250

char canvas[HEIGHT][WIDTH];
int colors[HEIGHT][WIDTH];

// Размещение символа
void put(int x, int y, char symbol, int c)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        canvas[y][x] = symbol;
        colors[y][x] = c;
    }
}

// Проверка эллипса
int ellipse(double x, double y,
            double cx, double cy,
            double rx, double ry)
{
    double dx = (x - cx) / rx;
    double dy = (y - cy) / ry;

    return dx * dx + dy * dy <= 1.0;
}

// Проверка треугольника
int triangle(double x, double y,
             double x1, double y1,
             double x2, double y2,
             double x3, double y3)
{
    double a = (x1-x)*(y2-y)-(x2-x)*(y1-y);
    double b = (x2-x)*(y3-y)-(x3-x)*(y2-y);
    double c = (x3-x)*(y1-y)-(x1-x)*(y3-y);

    return (a >= 0 && b >= 0 && c >= 0) ||
           (a <= 0 && b <= 0 && c <= 0);
}

// Цветок из цифр
void draw_flower(void)
{
    const char digits[] = "0123456789";

    int cx = 23;
    int cy = 13;

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            double dx = (x - cx) / 16.0;
            double dy = (y - cy) / 9.0;

            double angle = atan2(dy, dx);
            double r = sqrt(dx*dx + dy*dy);

            double edge = 0.72 + 0.22*cos(7*angle)
                                + 0.04*cos(14*angle);

            if (r <= edge)
            {
                int n = abs(x*7 + y*13 + x*y) % 10;

                int shade = PINK;

                if (r < 0.3)
                    shade = DARK;
                else if (n % 3 == 0)
                    shade = BRIGHT;

                put(x, y, digits[n], shade);
            }
        }
    }

    // Стебель
    for (int y = 22; y < 43; y++)
    {
        int x = cx + (int)(sin(y*0.15)*2);

        put(x, y, '1', GREEN);
        put(x+1, y, '0', GREEN);
    }

    // Листья
    for (int i = 0; i < 9; i++)
    {
        put(cx-i-2, 31-i/2, '0', GREEN);
        put(cx-i-3, 30-i/2, '1', GREEN);

        put(cx+i+3, 36-i/2, '0', GREEN);
        put(cx+i+4, 35-i/2, '1', GREEN);
    }
}

// Сердечки
void draw_hearts(void)
{
    put(5, 8, '<', BRIGHT);
    put(6, 8, '3', BRIGHT);

    put(43, 7, '<', PINK);
    put(44, 7, '3', PINK);

    put(8, 28, '<', DARK);
    put(9, 28, '3', DARK);

    put(48, 31, '<', BRIGHT);
    put(49, 31, '3', BRIGHT);

    put(38, 4, '*', PINK);
    put(13, 40, '*', BRIGHT);
    put(51, 18, '*', DARK);

    put(56, 10, '<', PINK);
    put(57, 10, '3', PINK);
}

// Силуэт белой кошки
int is_cat(int x, int y)
{
    int head = ellipse(x, y, 78, 13, 9, 8);

    int ear1 = triangle(x, y,
                       70, 11, 70, 3, 76, 8);

    int ear2 = triangle(x, y,
                       80, 8, 87, 3, 87, 12);

    int body = ellipse(x, y, 77, 31, 11, 13);

    int neck = ellipse(x, y, 80, 23, 7, 9);

    // Передние лапы
    int legs = (x >= 78 && x <= 85 &&
                y >= 35 && y <= 45);

    // Задние лапы
    int backLeg = ellipse(x, y, 70, 41, 8, 4);

    // Загнутый хвост
    int tail =
        ellipse(x, y, 61, 41, 9, 3) ||
        ellipse(x, y, 55, 37, 4, 6) ||
        ellipse(x, y, 57, 44, 6, 2);

    return head || ear1 || ear2 ||
           body || neck || legs ||
           backLeg || tail;
}

// Рисование кошки
void draw_cat(void)
{
    const char digits[] = "0123456789";

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            if (is_cat(x, y))
            {
                int n = abs(x*7 + y*13 + x*y) % 10;

                int shade = WHITE;

                if (n % 4 == 0)
                    shade = GRAY;

                put(x, y, digits[n], shade);
            }
        }
    }

    // Глаз
    put(83, 12, '@', DARK);

    // Носик
    put(87, 15, '*', PINK);

    // Усы
    put(88, 14, '-', DARK);
    put(89, 13, '-', DARK);
    put(88, 16, '-', DARK);
}

// Послание
void draw_message(void)
{
    const char *message = "FOR THE BEST MOM <3";

    int x = 43;
    int y = 49;

    for (int i = 0; message[i] != '\0'; i++)
        put(x+i, y, message[i], DARK);
}

// Выбор цвета
void set_color(int c)
{
    switch (c)
    {
        case PINK:
            printf("\033[38;5;213m");
            break;

        case BRIGHT:
            printf("\033[38;5;205m");
            break;

        case DARK:
            printf("\033[38;5;201m");
            break;

        case GREEN:
            printf("\033[38;5;114m");
            break;

        case WHITE:
            printf("\033[97m");
            break;

        case GRAY:
            printf("\033[37m");
            break;

        default:
            printf("\033[0m");
    }
}

// Вывод строки
void print_row(int y)
{
    int last = -1;

    for (int x = 0; x < WIDTH; x++)
    {
        if (colors[y][x] != last)
        {
            set_color(colors[y][x]);
            last = colors[y][x];
        }

        putchar(canvas[y][x]);
    }

    printf("\033[0m\n");
}

int main(void)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    GetConsoleMode(console, &mode);

    SetConsoleMode(
        console,
        mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
    );

    // Очистка холста
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            canvas[y][x] = ' ';
            colors[y][x] = 0;
        }
    }

    // Создание композиции
    draw_flower();
    draw_cat();
    draw_hearts();
    draw_message();

    // Анимация
    printf("\033[2J");
    printf("\033[H");
    printf("\033[?25l");

    for (int y = 0; y < HEIGHT; y++)
    {
        print_row(y);
        Sleep(45);
    }

    printf("\033[0m");
    printf("\033[?25h");

    printf("\nPress ENTER to exit...");

    getchar();

    return 0;
}
