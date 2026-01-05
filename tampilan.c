#include <windows.h>

#define handle GetStdHandle(STD_OUTPUT_HANDLE)

#define BLACK = 0
#define DARKBLUE = 1
#define DARKGREEN = 2
#define SILVER = 3
#define RED = 4
#define COKLAT = 5
#define GREY = 6
#define WHITE = 7
#define DARKGREY = 8
#define BLUE = 9
#define LIGHTGREEN = 10
#define CYAN = 11
#define LIGHTRED = 12
#define LIGHTMAGENTA = 13
#define LIGHTCYAN = 14
#define LIGHTWHITE = 15

char q = 222, // blok setengah ▐ q
    r = 223,  // kotak atas   ▀ r
    s = 219,  // blok          █ s
    t = 187,  // kanan atas    ╗ t
    u = 188,  // kanan bawah   ╝ u
    v = 186,  // lurus atas    ║ v
    x = 205,  // lurus garis   ═ x
    w = 201,  // kiri atas     ╔ w
    y = 200,  // kiri bawah    ╚ y
    z = 220;  // kotak bawah   ▄ z

int text, background;

void setcolor(int text, int background)
{
    SetConsoleTextAttribute(handle, background * 16 + text);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------
/////////////////////////////////////////////////////TAMPILAN//////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------------------------------------------------------
void bingkai(int x, int y, int panjang, int lebar, int text, int background)
{
    for (int i = 0; i <= panjang; i++)
    {
        for (int j = 0; j <= lebar; j++)
        {
            if (i == 0 || i == panjang || j == 0 || j == lebar)
            {
                gotoxy(x + i, y + j);
                setcolor(text, background);
                printf("%c", 219);
            }
            else
            {
                gotoxy(x + i, y + j);
                setcolor(background, background);
                printf(" ");
            }
        }
    }
}

void loading()
{
    for (int a = 0; a <= 50; a++)
    {
        gotoxy(71, 35);
        printf("loading %d %%", a * 2);
        Sleep(10); 
        gotoxy(53 + a, 37);
        printf("%c", 219);
        Sleep(10);
    }
}

void booktopia()
{
    gotoxy(22, 6);
    Sleep(1);
    printf(" _____                                                                                                      _____");
    gotoxy(22, 7);
    Sleep(1);
    printf("( ___ )                                                                                                    ( ___ )");
    gotoxy(22, 8);
    Sleep(1);
    printf(" |   |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|   |");
    gotoxy(22, 9);
    Sleep(1);
    printf(" |   | %c%c%c%c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c%c     %c%c   %c%c%c     %c%c%c      %c%c%c%c%c%c%c%c     %c%c%c%c%c%c%c%c%c  %c%c     %c%c%c%c%c%c%c%c%c |   |", r, s, s, s, s, s, s, s, s, s, z, z, s, s, s, s, s, s, z, z, s, s, s, s, s, s, z, z, s, z, s, z, s, s, s, z, s, s, s, s, s, s, z, z, s, s, s, s, s, s, s, z, z, s, z, s, s, s, s, s, s, s, s);
    gotoxy(22, 10);
    Sleep(1);
    printf(" |   |   %c%c%c    %c%c%c %c%c%c    %c%c%c %c%c%c    %c%c%c   %c%c%c %c%c%c%c%c %c%c%c%c%c%c%c%c%c%c%c %c%c%c    %c%c%c   %c%c%c    %c%c%c %c%c%c    %c%c%c    %c%c%c |   |", s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, z, s, s, s, r, r, s, s, s, s, s, s, s, s, s, z, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s);
    gotoxy(22, 11);
    Sleep(1);
    printf(" |   |   %c%c%c    %c%c%c %c%c%c    %c%c%c %c%c%c    %c%c%c   %c%c%c%c%c%c%c      %c%c%c%c%c%c%c%c %c%c%c    %c%c%c   %c%c%c    %c%c%c %c%c%c%c   %c%c%c    %c%c%c |   |", s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, q, s, s, r, r, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s);
    gotoxy(22, 12);
    Sleep(1);
    printf(" |   |  %c%c%c%c%c%c%c%c%c%c  %c%c%c    %c%c%c %c%c%c    %c%c%c  %c%c%c%c%c%c%c        %c%c%c   %c %c%c%c    %c%c%c   %c%c%c    %c%c%c %c%c%c%c   %c%c%c    %c%c%c |   |", z, s, s, s, z, z, z, s, s, r, s, s, s, s, s, s, s, s, s, s, s, s, z, s, s, s, s, s, r, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s);
    gotoxy(22, 13);
    Sleep(1);
    printf(" |   | %c%c%c%c%c%c%c%c%c%c%c  %c%c%c    %c%c%c %c%c%c    %c%c%c %c%c%c%c%c%c%c%c        %c%c%c     %c%c%c    %c%c%c %c%c%c%c%c%c%c%c%c%c%c  %c%c%c  %c%c%c%c%c%c%c%c%c%c%c%c |   |", r, r, s, s, s, r, r, r, s, s, z, s, s, s, s, s, s, s, s, s, s, s, s, r, r, s, s, s, s, s, z, s, s, s, s, s, s, s, s, s, r, s, s, s, s, s, s, s, s, s, r, s, s, s, q, r, s, s, s, s, s, s, s, s, s, s, s);
    gotoxy(22, 14);
    Sleep(1);
    printf(" |   |   %c%c%c    %c%c%c %c%c%c    %c%c%c %c%c%c    %c%c%c   %c%c%c%c%c%c%c       %c%c%c     %c%c%c    %c%c%c   %c%c%c        %c%c%c    %c%c%c    %c%c%c |   |", s, s, s, s, s, z, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, q, s, s, z, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s);
    gotoxy(22, 15);
    Sleep(1);
    printf(" |   |   %c%c%c    %c%c%c %c%c%c    %c%c%c %c%c%c    %c%c%c   %c%c%c %c%c%c%c%c     %c%c%c     %c%c%c    %c%c%c   %c%c%c        %c%c%c    %c%c%c    %c%c%c |   |", s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, r, s, s, s, z, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s, s);
    gotoxy(22, 16);
    Sleep(1);
    printf(" |   | %c%c%c%c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c%c    %c%c%c   %c%c%c    %c%c%c%c%c%c    %c%c%c%c%c%c%c%c   %c%c%c%c%c%c      %c%c     %c%c%c    %c%c  |   |", z, s, s, s, s, s, s, s, s, s, r, r, s, s, s, s, s, s, r, r, s, s, s, s, s, s, r, s, s, s, r, s, r, z, s, s, s, s, r, r, s, s, s, s, s, s, r, z, s, s, s, s, r, s, r, s, s, s, s, r);
    gotoxy(22, 17);
    Sleep(1);
    printf(" |   |                                      %c                                                               |   |", r);
    gotoxy(22, 18);
    Sleep(1);
    printf(" |___|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|___|");
    gotoxy(22, 19);
    Sleep(1);
    printf("(_____)                                                                                                    (_____)");
}

void tamp_welcome()
{
    gotoxy(30, 2);
    Sleep(1);
    printf("                    _                                               _  ");
    gotoxy(30, 3);
    Sleep(1);
    printf(" __ __ __  ___     | |     __      ___    _ __     ___      o O O  | |_     ___ ");
    gotoxy(30, 4);
    Sleep(1);
    printf(" \\ V  V / / -_)    | |    / _|    / _ \\  | '  \\   / -_)    o       |  _|   / _ \\");
    gotoxy(30, 5);
    Sleep(1);
    printf("  \\_/\\_/  \\___|   _|_|_   \\__|_   \\___/  |_|_|_|  \\___|   TS__[O]  _\\__|   \\___/  ");
    gotoxy(30, 6);
    Sleep(1);
    printf("_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|_|'''''| {======|_|'''''|_|'''''| ");
    gotoxy(30, 7);
    Sleep(1);
    printf("'`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-'./o--000''`-0-0-''`-0-0-' ");
}

void tamp_admin1()
{
    gotoxy(30, 2);
    printf("  _  __    ___     ___     ___              ___     ___   __  __    ___    _  _");
    gotoxy(30, 3);
    printf(" | |/ /   / _ \\   |   \\   | __|     o O O  /   \\   |   \\ |  \\/  |  |_ _|  | \\| |");
    gotoxy(30, 4);
    printf(" | ' <   | (_) |  | |) |  | _|     o       | - |   | |) || |\\/| |   | |   | .` |");
    gotoxy(30, 5);
    printf(" |_|\\_\\   \\___/   |___/   |___|   TS__[O]  |_|_|   |___/ |_|__|_|  |___|  |_|\\_|");
    gotoxy(30, 6);
    printf("_|'''''|_|'''''|_|'''''|_|'''''| {======|_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|");
    gotoxy(30, 7);
    printf("'`-0-0-''`-0-0-''`-0-0-''`-0-0-'./o--000''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-'");
}

void buku_samping()
{
    gotoxy(2, 31);
    Sleep(1);
    printf("       .--.                   .---.");
    gotoxy(2, 32);
    Sleep(1);
    printf("   .---|__|           .-.     |~~~|");
    gotoxy(2, 33);
    Sleep(1);
    printf(".--|===|--|_          |_|     |~~~|--.");
    gotoxy(2, 34);
    Sleep(1);
    printf("|  |===|  |'\\     .---!~|  .--|   |--|");
    gotoxy(2, 35);
    Sleep(1);
    printf("|24|   |  |.'\\    |===| |--|06|   |  |");
    gotoxy(2, 36);
    Sleep(1);
    printf("|04|   |  |\\.'\\   |   | |__|  |   |  |");
    gotoxy(2, 37);
    Sleep(1);
    printf("|  |   |  | \\  \\  |===| |==|  |   |  |");
    gotoxy(2, 38);
    Sleep(1);
    printf("|  |   |__|  \\.'\\ |   |_|__|  |~~~|__|");
    gotoxy(2, 39);
    Sleep(1);
    printf("|  |===|--|   \\.'\\|===|~|--|22|~~~|--|");
    gotoxy(2, 40);
    Sleep(1);
    printf("^--^---'--^    `-'`---^-^--^--^---'--' ");

    gotoxy(122, 31);
    Sleep(1);
    printf("       .--.                   .---.");
    gotoxy(122, 32);
    Sleep(1);
    printf("   .---|__|           .-.     |~~~|");
    gotoxy(122, 33);
    Sleep(1);
    printf(".--|===|--|_          |_|     |~~~|--.");
    gotoxy(122, 34);
    Sleep(1);
    printf("|  |===|  |'\\     .---!~|  .--|   |--|");
    gotoxy(122, 35);
    Sleep(1);
    printf("|24|   |  |.'\\    |===| |--|06|   |  |");
    gotoxy(122, 36);
    Sleep(1);
    printf("|04|   |  |\\.'\\   |   | |__|  |   |  |");
    gotoxy(122, 37);
    Sleep(1);
    printf("|  |   |  | \\  \\  |===| |==|  |   |  |");
    gotoxy(122, 38);
    Sleep(1);
    printf("|  |   |__|  \\.'\\ |   |_|__|  |~~~|__|");
    gotoxy(122, 39);
    Sleep(1);
    printf("|  |===|--|   \\.'\\|===|~|--|22|~~~|--|");
    gotoxy(122, 40);
    Sleep(1);
    printf("^--^---'--^    `-'`---^-^--^--^---'--' ");
}

void harry()
{
    gotoxy(2, 27);
    Sleep(1);
    printf("      /b_,dM\\__,_");
    gotoxy(2, 28);
    Sleep(1);
    printf("    _/MMMMMMMMMMMm,");
    gotoxy(2, 29);
    Sleep(1);
    printf("   _YMMMMMMMMMMMM(");
    gotoxy(2, 30);
    Sleep(1);
    printf("  `MMMMMM/   /   \\ ");
    gotoxy(2, 31);
    Sleep(1);
    printf("   MMM|  __  / __/ ");
    gotoxy(2, 32);
    Sleep(1);
    printf("   YMM/_/# \\__/# \\ ");
    gotoxy(2, 33);
    Sleep(1);
    printf("   (.   \\__/  \\__/ ");
    gotoxy(2, 34);
    Sleep(1);
    printf("     )       _,  | ");
    gotoxy(2, 35);
    Sleep(1);
    printf("_____/\\     _   / ");
    gotoxy(2, 36);
    Sleep(1);
    printf("    \\  `._____,'");
    gotoxy(2, 37);
    Sleep(1);
    printf("     `..___(__");
    gotoxy(2, 38);
    Sleep(1);
    printf("              ``-.");
    gotoxy(2, 39);
    Sleep(1);
    printf("                  \\");
    gotoxy(2, 40);
    Sleep(1);
    printf("                   )");
}

void tamp_menu()
{
    gotoxy(30, 2);
    printf(" __  __    ___    _  _    _   _");
    gotoxy(30, 3);
    printf("|  \\/  |  | __|  | \\| |  | | | |");
    gotoxy(30, 4);
    printf("| |\\/| |  | _|   | .` |  | |_| |");
    gotoxy(30, 5);
    printf("|_|__|_|  |___|  |_|\\_|   \\___/");
    gotoxy(30, 6);
    printf("_|'''''|_|'''''|_|'''''|_|'''''|");
    gotoxy(30, 7);
    printf("'`-0-0-''`-0-0-''`-0-0-''`-0-0-'");
}

void tamp_berandamin()
{
    gotoxy(30, 2);
    printf("   ___     ___     ___     ___    _  _     ___     ___           __  __    ___    _  _");
    gotoxy(30, 3);
    printf("  | _ )   | __|   | _ \\   /   \\  | \\| |   |   \\   /   \\    ___  |  \\/  |  |_ _|  | \\| |");
    gotoxy(30, 4);
    printf("  | _ \\   | _|    |   /   | - |  | .` |   | |) |  | - |   |___| | |\\/| |   | |   | .` |");
    gotoxy(30, 5);
    printf("  |___/   |___|   |_|_\\   |_|_|  |_|\\_|   |___/   |_|_|   _____ |_|__|_|  |___|  |_|\\_|");
    gotoxy(30, 6);
    printf("_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|_|     |_|'''''|_|'''''|_|'''''|");
    gotoxy(30, 7);
    printf("`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-'");
}

void tamp_about()
{
    gotoxy(30, 2);
    printf("   ___     ___     ___    _   _   _____");
    gotoxy(30, 3);
    printf("  /   \\   | _ )   / _ \\  | | | | |_   _|");
    gotoxy(30, 4);
    printf("  | - |   | _ \\  | (_) | | |_| |   | |");
    gotoxy(30, 5);
    printf("  |_|_|   |___/   \\___/   \\___/   _|_|_");
    gotoxy(30, 6);
    printf("_|'''''|_|'''''|_|'''''|_|'''''|_|'''''|");
    gotoxy(30, 7);
    printf("'`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-'");
}

void tamp_daftar()
{
    gotoxy(30, 2);
    printf("   ___     ___      ___   _____    ___     ___");
    gotoxy(30, 3);
    printf("  |   \\   /   \\    | __| |_   _|  /   \\   | _ \\ ");
    gotoxy(30, 4);
    printf("  | |) |  | - |    | _|    | |    | - |   |   /");
    gotoxy(30, 5);
    printf("  |___/   |_|_|   _|_|_   _|_|_   |_|_|   |_|_\\ ");
    gotoxy(30, 6);
    printf("_|'''''|_|'''''|_| ''' |_|'''''|_|'''''|_|'''''|");
    gotoxy(30, 7);
    printf("'`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-''`-0-0-'");
}

void kotak(int x, int y, int width, int height)
{
    for (int i = 0; i < height; i++)
    {
        gotoxy(x, y + i);
        for (int j = 0; j < width; j++)
        {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1)
            {
                printf("%c", 219);
            }
            else
            {
                printf(" ");
            }
        }
    }
}

void clear_bingkai(int x, int y, int lebar, int tinggi)
{
    for (int i = 0; i < tinggi; i++)
    {
        gotoxy(x, y + i);
        for (int j = 0; j < lebar; j++)
        {
            printf(" ");
        }
    }
}

void bingkaibebas(int p, int l, int width, int height) // int c
{
    p -= 1;
    l -= 1;

    for (int a = 0; a <= p; a++)
    {
        gotoxy(width + a, height);
        printf("%c", 219);
        gotoxy(width + a, height + l);
        printf("%c", 219);
    }
    
    for (int b = 0; b <= l; b++)
    {
        gotoxy(width, height + b);
        printf("%c%c", 219, 219);
        gotoxy(width + p, height + b);
        printf("%c%c", 219, 219);
    }
}
//-------------------------------------------------------------------------------------------------------------------------------------------------
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------------------------------------------------------
