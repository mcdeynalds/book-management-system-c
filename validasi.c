//-------------------------------------------------------------------------------------------------------------------------------------------------
//////////////////////////////////////////////////////////PROTOTYPE//////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------------------------------------------------------
#include <windows.h>

char *val_nama(char *nama);
char *val_usia(char *usia);
char *val_nomor(char *nomor);
char *val_email(char *email);
char *val_judul(char *judul);
char *val_idbuku(char *id_buku);
char *val_penulis(char *penulis);
char *val_stok(char *stok_str);

#define handle GetStdHandle(STD_OUTPUT_HANDLE)
void gotoxy(int x, int y)
{
    COORD koordinat;
    koordinat.X = x;
    koordinat.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), koordinat);
}
//-------------------------------------------------------------------------------------------------------------------------------------------------
//////////////////////////////////////////////////////////VALIDASI//////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------------------------------------------------------
char *val_nama(char *nama)
{
    char input_nama;
    int index = 0;

    while (1)
    {
        input_nama = getch();

        if (input_nama == 13 && index >= 3)
        {
            break;
        }

        if (islower(input_nama))
        {
            if (index > 0 && nama[index - 1] != ' ' && (input_nama != nama[index - 1] || input_nama != nama[index - 2]))
            {
                printf("%c", input_nama);
                nama[index++] = input_nama;
            }
        }
        else if (isupper(input_nama))
        {
            if (index == 0 || nama[index - 1] == ' ')
            {
                printf("%c", input_nama);
                nama[index++] = input_nama;
            }
        }
        else if (input_nama == ' ')
        {
            if (index > 0 && index < 25 && nama[index - 1] != ' ')
            {
                printf("%c", input_nama);
                nama[index++] = input_nama;
            }
        }
        else if (input_nama == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
    }

    nama[index] = '\0';
    return nama;
}

char *val_usia(char *usia)
{
    char inp_usia;
    int index = 0;
    int age;

    while (1)
    {
        gotoxy(67 + index, 26);
        inp_usia = getch();

        if (inp_usia == 13 && index == 2)
        {
            usia[index] = '\0';
            age = atoi(usia);
            if (age >= 17 && age <= 70)
            {
                gotoxy(67, 26);
                printf("%d Tahun", age);
                break;
            }
            else
            {
                index = 0;
                gotoxy(67, 26);
                printf("  ");
            }
        }
        else if (inp_usia == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
        else if (index < 2 && inp_usia >= '0' && inp_usia <= '9')
        {
            usia[index] = inp_usia;
            printf("%c", usia[index]);
            index++;
        }
    }
    return usia;
}

char *val_nomor(char *nomor)
{
    int idx = 0, s = 0, i = 0, selectal = 0, s_in = 0;
    char tam[100] = {};
    char tamp[100] = {};
    char inp;

    while (selectal == 0)
    {
        while (((inp = getch()) != 13 || (tam[0] == '+' && idx < 13) || idx < 11) && (selectal == 0))
        {

            if ((idx >= 3 && ((tam[0] == '+' && ((tam[idx - 1] == tam[idx - 2]) && (tam[idx - 2] == tam[idx - 3]))) ||
                              (tam[0] == '0' && ((tam[idx - 1] == tam[idx - 2]) && (tam[idx - 2] == tam[idx - 3]))))))
            {
                s = 1;
            }

            if (((idx == 0 && (inp == '+' || inp == '0')) ||
                 (idx == 1 && tam[idx - 1] == '0' && inp == '8')) &&
                s == 0)
            {
                printf("%c", inp);
                tam[idx] = inp;
                idx++;
            }

            else if (((idx == 2 && tam[0] == '0' && (inp == '1' || inp == '2' || inp == '3' || inp == '5' || inp == '7' || inp == '8' || inp == '9') ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '2' && (inp == '1' || inp == '2' || inp == '3')) ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '5' && (inp == '1' || inp == '2' || inp == '3' || inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '8' && (inp == '1' || inp == '2' || inp == '3' || inp == '4' || inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '9' && (inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '1' && (inp == '1' || inp == '2' || inp == '3' || inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '7' && (inp == '7' || inp == '8')) ||
                       (idx == 3 && tam[0] == '0' && tam[idx - 1] == '3' && (inp == '1' || inp == '8')) ||
                       (idx >= 4 && (inp >= '0' && inp <= '9'))) &&
                      idx < 13))
            {
                if (s == 0)
                {
                    printf("%c", inp);
                    tam[idx] = inp;
                    idx++;
                }
                else if (s == 1 && (inp != tam[idx - 1]))
                {
                    s = 0;
                    printf("%c", inp);
                    tam[idx] = inp;
                    idx++;
                }
            }

            else if ((((idx == 1 && tam[idx - 1] == '+' && (inp == '6')) || (idx == 2 && tam[0] == '+' && inp == '2') || (idx == 3 && tam[0] == '+' && inp == '8') || (idx == 4 && tam[0] == '+' && (inp == '1' || inp == '2' || inp == '3' || inp == '5' || inp == '8' || inp == '9') || (idx == 5 && tam[0] == '+' && tam[idx - 1] == '2' && (inp == '1' || inp == '2' || inp == '3') || (idx == 5 && tam[0] == '+' && tam[idx - 1] == '5' && (inp == '1' || inp == '2' || inp == '3' || inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) || (idx == 5 && tam[0] == '+' && tam[idx - 1] == '8' && (inp == '1' || inp == '2' || inp == '3' || inp == '4' || inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) || (idx == 5 && tam[0] == '+' && tam[idx - 1] == '9' && (inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) || (idx == 5 && tam[0] == '+' && tam[idx - 1] == '1' && (inp == '0' || inp == '1' || inp == '2' || inp == '3' || inp == '4' || inp == '5' || inp == '6' || inp == '7' || inp == '8' || inp == '9')) || (idx == 5 && tam[0] == '+' && tam[idx - 1] == '3' && (inp == '1' || inp == '8')) || (idx >= 6 && tam[0] == '+' && (inp >= '0' && inp <= '9'))))) && idx < 15))
            {
                if (s == 0)
                {
                    printf("%c", inp);
                    tam[idx] = inp;
                    idx++;
                }
                else if (s == 1 && (inp != tam[idx - 1]))
                {
                    s = 0;
                    printf("%c", inp);
                    tam[idx] = inp;
                    idx++;
                }
            }
            else if ((inp == 8 && idx > 0) && s == 0)
            {
                printf("\b \b");
                tam[idx] = 0;
                idx--;
            }
            else if ((inp == 8 && idx > 0) && s == 1)
            {
                s = 0;
                printf("\b \b");
                tam[idx] = 0;
                idx--;
            }
            else if (inp == 27 && s_in == 0)
            {
                selectal = 1;
                break;
            }
        }
        for (int i = 0; i < idx; i++)
        {
            tamp[i] = tam[i];
        }
        return strcpy(nomor, tamp);
    }
}

char *val_email(char *email)
{
    char inp;
    int idx = 0;

    while (1)
    {
        inp = getch();
        int kecil = islower(inp);
        int besar = isupper(inp);
        int angka = isdigit(inp);

        if (idx < 40 && (email[idx - 10] != '@') && (kecil || besar || angka || inp == '@') || (email[idx - 6] == '@' && inp == '.'))
        {
            printf("%c", inp);
            email[idx++] = inp;
        }
        else if (inp == 8 && idx > 0)
        {
            printf("\b \b");
            email[--idx] = '\0';
        }
        else if (inp == 13 && strstr(email, "@gmail.com") != 0)
        {
            email[idx] = '\0';
            idx = 0;
            break;
        }
        else
        {
            printf("\a");
        }
    }
    return email;
}

char *val_judul(char *judul)
{
    char input_judul;
    int index = 0;

    while (1)
    {
        input_judul = getch();

        if (input_judul == 13 && index >= 4)
        {
            break;
        }

        if (islower(input_judul))
        {
            if (index > 0 && judul[index - 1] != ' ' && (input_judul != judul[index - 1] || input_judul != judul[index - 2]))
            {
                printf("%c", input_judul);
                judul[index++] = input_judul;
            }
        }
        else if (isupper(input_judul))
        {
            if (index == 0 || judul[index - 1] == ' ')
            {
                printf("%c", input_judul);
                judul[index++] = input_judul;
            }
        }
        else if (input_judul == ' ')
        {
            if (index > 0 && index < 25 && judul[index - 1] != ' ')
            {
                printf("%c", input_judul);
                judul[index++] = input_judul;
            }
        }
        else if (input_judul == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
    }

    judul[index] = '\0';
    return judul;
}

char *val_idbuku(char *id_buku)
{
    char inp_id;
    int index = 0;
    int id;

    while (1)
    {
        gotoxy(68 + index, 24);
        inp_id = getch();

        if (inp_id == 13 && index < 3)
        {
            id_buku[index] = '\0';
            id = atoi(id_buku);
            if (id <= 99)
            {
                gotoxy(68, 24);
                printf("%d", id);
                break;
            }
            else
            {
                index = 0;
                gotoxy(68, 24);
                printf("  ");
            }
        }
        else if (inp_id == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
        else if (index < 2 && inp_id >= '0' && inp_id <= '9')
        {
            id_buku[index] = inp_id;
            printf("%c", id_buku[index]);
            index++;
        }
    }
    return id_buku;
}

char *val_idpinbuku(char *id_buku)
{
    char inp_id;
    int index = 0;
    int id;

    while (1)
    {
        gotoxy(67 + index, 28);
        inp_id = getch();

        if (inp_id == 13 && index < 3)
        {
            id_buku[index] = '\0';
            id = atoi(id_buku);
            if (id <= 99)
            {
                gotoxy(67, 28);
                printf("%d", id);
                break;
            }
            else
            {
                index = 0;
                gotoxy(67, 28);
                printf("  ");
            }
        }
        else if (inp_id == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
        else if (index < 2 && inp_id >= '0' && inp_id <= '9')
        {
            id_buku[index] = inp_id;
            printf("%c", id_buku[index]);
            index++;
        }
    }
    return id_buku;
}

char *val_penulis(char *penulis)
{
    char input_penulis;
    int index = 0;

    while (1)
    {
        input_penulis = getch();

        if (input_penulis == 13 && index >= 3)
        {
            break;
        }

        if (islower(input_penulis))
        {
            if (index > 0 && penulis[index - 1] != ' ' && (input_penulis != penulis[index - 1] || input_penulis != penulis[index - 2]))
            {
                printf("%c", input_penulis);
                penulis[index++] = input_penulis;
            }
        }
        else if (isupper(input_penulis))
        {
            if (index == 0 || penulis[index - 1] == ' ')
            {
                printf("%c", input_penulis);
                penulis[index++] = input_penulis;
            }
        }
        else if (input_penulis == ' ')
        {
            if (index > 0 && index < 25 && penulis[index - 1] != ' ')
            {
                printf("%c", input_penulis);
                penulis[index++] = input_penulis;
            }
        }
        else if (input_penulis == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
    }

    penulis[index] = '\0';
    return penulis;
}

char *val_stok(char *stok_str)
{
    char inp_stok;
    int index = 0;
    int stok;

    while (1)
    {
        gotoxy(68 + index, 30);
        inp_stok = getch();

        if (inp_stok == 13 && index > 0)
        {
            stok_str[index] = '\0';
            stok = atoi(stok_str);
            if (stok < 30)
            {
                gotoxy(68, 30);
                printf("%d", stok);
                break;
            }
            else
            {
                index = 0;
                gotoxy(68, 30);
                printf("   ");
            }
        }
        else if (inp_stok == 8 && index > 0)
        {
            printf("\b \b");
            index--;
        }
        else if (index < 2 && inp_stok >= '0' && inp_stok <= '9')
        {
            stok_str[index] = inp_stok;
            printf("%c", stok_str[index]);
            index++;
        }
    }
    return stok_str;
}
//-------------------------------------------------------------------------------------------------------------------------------------------------
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------------------------------------------------------
