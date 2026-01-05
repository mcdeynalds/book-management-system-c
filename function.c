#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define handle GetStdHandle(STD_OUTPUT_HANDLE)
#define SILVER = 3
#define MAX_BUFFER 256

void tamp_awal();
void pilih();
void admin();
void about();
void berandadmin();
void peminjaman();
void pinbook();
void daftar_pin();
void pengembalian();
void daftar_anggota();
void persediaan();
void tambah_buku();
void hapus_buku();
void tambah_stok();
void hapus();
void loading();
void back();
int cek_terdaftar(const char *nama);

char filename[100];
char bul[][10] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni", "Juli", "Agustus", "September", "Oktober", "November", "Desember"};
char nama[100];
char usia[100];
char nomor[100];
char email[100];
char id_buku[MAX_BUFFER];
char judul[MAX_BUFFER];
char penulis[MAX_BUFFER];
char stok_str[MAX_BUFFER];
char baris[MAX_BUFFER];
char press;
int stok;
int text, background;
int waktu;
int pilihan;
int ditemukan = 0;
int id;

void txcolor(int new_color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), new_color + text * 16);
    text = new_color;
}

void hapus()
{
    system("cls");
    bingkai(0, 0, 161, 41, 14, 9);
}

void back()
{
    gotoxy(64, 39);
    char esc[50] = "PRESS ESC TO CONTINUE";
    for (int e = 0; e < esc[e] != 0; e++)
    {
        printf("%c", esc[e]);
        Sleep(20);
    }
}

void tampilkan_buku()
{
    FILE *ftampil = fopen("daftar_buku.txt", "r");
    char buffer[MAX_BUFFER];
    int y = 12;

    if (ftampil == NULL)
    {
        gotoxy(60, 28);
        printf("Gagal membuka file.\n");
        return;
    }

    while (fgets(buffer, MAX_BUFFER, ftampil) != NULL)
    {
        char id[MAX_BUFFER], judul[MAX_BUFFER], penulis[MAX_BUFFER];
        int stok;

        sscanf(buffer, "%s\t%[^\t]\t%[^\t]\t%d", id, judul, penulis, &stok);

        gotoxy(40, y);
        printf("%s", id);
        gotoxy(48, y);
        printf("%s", judul);
        gotoxy(115, y);
        printf("%s", penulis);
        gotoxy(146, y);
        printf("%d", stok);

        y++;
    }

    fclose(ftampil);
}

void persediaan()
{
    char pilih;
    int p = 0;

    bingkaibebas(161, 42, 0, 0);
    bingkaibebas(161, 37, 0, 5);
    bingkaibebas(30, 37, 0, 5);
    bingkaibebas(21, 6, 4, 7);
    bingkaibebas(21, 6, 4, 14);
    bingkaibebas(21, 6, 4, 21);
    bingkaibebas(21, 6, 4, 28);
    bingkaibebas(21, 5, 4, 35);
    bingkaibebas(10, 33, 35, 7);
    bingkaibebas(30, 33, 110, 7);
    bingkaibebas(120, 29, 35, 11);
    bingkaibebas(120, 33, 35, 7);

    gotoxy(65, 2);
    printf(" P E R S E D I A A N   B U K U ");
    gotoxy(65, 3);
    printf("       B O O K T O P I A       ");

    gotoxy(39, 9);
    printf("I D");
    gotoxy(68, 9);
    printf("J U D U L   B U K U");
    gotoxy(119, 9);
    printf("P E N U L I S");
    gotoxy(144, 9);
    printf("S T O K");

    tampilkan_buku();

    gotoxy(8, 9);
    printf("1.T A M B A H ");
    gotoxy(8, 10);
    printf("   B U K U    ");
    gotoxy(8, 16);
    printf(" 2.H A P U S ");
    gotoxy(8, 17);
    printf("   B U K U ");
    gotoxy(8, 23);
    printf("3.T A M B A H ");
    gotoxy(8, 24);
    printf("    S T O K   ");
    gotoxy(8, 30);
    printf("4.K E L U A R ");
    gotoxy(8, 31);
    printf("     >> << ");

    gotoxy(8, 37);
    printf(" P I L I H : ");

    while (1)
    {

        gotoxy(20, 37);
        pilih = getch();

        if (pilih == '1')
        {
            p = 1;
            break;
        }
        else if (pilih == '2')
        {
            p = 2;
            break;
        }
        else if (pilih == '3')
        {
            p = 3;
            break;
        }
        else if (pilih == '4')
        {
            p = 4;
            break;
        }
        else
        {
            gotoxy(8, 38);
            printf(" INVALID !! ");
            Sleep(800);
            gotoxy(8, 37);
            printf("    ");
            gotoxy(8, 36);
            printf("            ");
        }
    }
    if (p == 1)
    {
        hapus();
        tambah_buku();
    }
    else if (p == 2)
    {
        hapus();
        hapus_buku();
    }
    else if (p == 3)
    {
        hapus();
        tambah_stok();
    }
    else if (p == 4)
    {
        hapus();
        berandadmin();
    }
}

void tambah_stok()
{
    char buffer[MAX_BUFFER];
    char temp_id[MAX_BUFFER];
    int stok_tambah;
    int found = 0;

    booktopia();
    bingkaibebas(70, 12, 43, 21);

    gotoxy(47, 22);
    printf("                        T A M B A H   S T O K                    ");
    gotoxy(46, 23);
    printf("_________________________________________________________________");
    gotoxy(47, 24);
    printf("  ID buku          : ");
    gotoxy(46, 25);
    printf("_________________________________________________________________");

    press = getch();
    if (press == 27)
    {
        hapus();
        persediaan();
    }

    gotoxy(68, 24);
    val_idbuku(id_buku);

    FILE *file = fopen("daftar_buku.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        gotoxy(60, 28);
        printf("Gagal membuka file.\n");
        return;
    }

    while (fgets(buffer, MAX_BUFFER, file) != NULL)
    {
        sscanf(buffer, "%s", temp_id);
        if (strcmp(temp_id, id_buku) == 0)
        {
            found = 1;
            char judul[MAX_BUFFER], penulis[MAX_BUFFER];
            int stok;
            sscanf(buffer, "%s\t%[^\t]\t%[^\t]\t%d", temp_id, judul, penulis, &stok);

            gotoxy(47, 26);
            printf("  Jumlah Stok Tambahan : ");
            gotoxy(46, 27);
            printf("_________________________________________________________________");
            gotoxy(73, 26);
            scanf("%d", &stok_tambah);

            stok += stok_tambah;
            fprintf(temp, "%-4s\t%-20s\t%-20s\t%-4d\n", temp_id, judul, penulis, stok);
        }
        else
        {
            fputs(buffer, temp);
        }
    }

    fclose(file);
    fclose(temp);

    if (found)
    {
        file = fopen("daftar_buku.txt", "w");
        temp = fopen("temp.txt", "r");

        while (fgets(buffer, MAX_BUFFER, temp) != NULL)
        {
            fputs(buffer, file);
        }

        fclose(file);
        fclose(temp);
        gotoxy(55, 30);
        printf("Stok buku dengan ID %s berhasil ditambahkan.\n", id_buku);
    }
    else
    {
        gotoxy(55, 30);
        printf("Data buku dengan ID %s tidak ditemukan.\n", id_buku);
    }

    temp = fopen("temp.txt", "w");
    fclose(temp);
    remove("temp.txt");

    hapus();
    persediaan();
}

void hapus_buku()
{
    char id_buku[MAX_BUFFER];
    char buffer[MAX_BUFFER];
    char *token;
    int found = 0;

    booktopia();
    bingkaibebas(70, 10, 43, 21);

    gotoxy(47, 22);
    printf("                        H A P U S   B U K U                   ");
    gotoxy(46, 23);
    printf("_________________________________________________________________");
    gotoxy(47, 24);
    printf("  ID buku          : ");
    gotoxy(46, 25);
    printf("_________________________________________________________________");

    press = getch();
    if (press == 27)
    {
        hapus();
        persediaan();
    }

    gotoxy(68, 24);
    val_idbuku(id_buku);

    FILE *fdelete = fopen("daftar_buku.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fdelete == NULL || temp == NULL)
    {
        gotoxy(60, 28);
        printf("Gagal membuka file.\n");
        return;
    }

    while (fgets(buffer, MAX_BUFFER, fdelete) != NULL)
    {
        char temp_id[MAX_BUFFER];
        sscanf(buffer, "%s", temp_id);
        if (strcmp(temp_id, id_buku) != 0)
        {
            fputs(buffer, temp);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fdelete);
    fclose(temp);

    if (found)
    {
        fdelete = fopen("daftar_buku.txt", "w");
        temp = fopen("temp.txt", "r");

        while (fgets(buffer, MAX_BUFFER, temp) != NULL)
        {
            fputs(buffer, fdelete);
        }

        fclose(fdelete);
        fclose(temp);
        gotoxy(60, 28);
        printf("Data buku dengan ID %s berhasil dihapus.\n", id_buku);
        getch();
        hapus();
        persediaan();
    }
    else
    {
        gotoxy(60, 28);
        printf("Data buku dengan ID %s tidak ditemukan.\n", id_buku);
        getch();
        hapus();
        hapus_buku();
    }

    temp = fopen("temp.txt", "w");
    fclose(temp);
    remove("temp.txt");

    hapus();
    persediaan();
}

void tambah_buku()
{
    char tanya;
    FILE *faddbuku = fopen("daftar_buku.txt", "a");

    booktopia();
    bingkaibebas(70, 15, 43, 21);

    gotoxy(47, 22);
    printf("                        T A M B A H   B U K U                   ");
    gotoxy(46, 23);
    printf("_________________________________________________________________");
    gotoxy(47, 24);
    printf("  ID buku          : ");
    gotoxy(46, 25);
    printf("_________________________________________________________________");
    gotoxy(47, 26);
    printf("  Judul buku       : ");
    gotoxy(46, 27);
    printf("_________________________________________________________________");
    gotoxy(47, 28);
    printf("  Penulis          : ");
    gotoxy(46, 29);
    printf("_________________________________________________________________");
    gotoxy(47, 30);
    printf("  Jumlah Stok     : ");
    gotoxy(46, 31);
    printf("_________________________________________________________________");

    press = getch();
    if (press == 27)
    {
        hapus();
        persediaan();
    }

    gotoxy(68, 24);
    val_idbuku(id_buku);
    gotoxy(68, 26);
    val_judul(judul);
    gotoxy(68, 28);
    val_penulis(penulis);
    gotoxy(68, 30);
    val_stok(stok_str);

    fprintf(faddbuku, "%-4s\t%-20s\t%-20s\t%-4s\n", id_buku, judul, penulis, stok_str);
    fclose(faddbuku);

    gotoxy(63, 33);
    printf("Ingin menambah buku lagi? (Y/T): ");

    while (1)
    {
        tanya = getch();
        if (tanya == 'Y' || tanya == 'y')
        {
            hapus();
            tambah_buku();
            break;
        }
        else if (tanya == 'T' || tanya == 't')
        {
            hapus();
            persediaan();
            break;
        }
        else
        {
            gotoxy(60, 33);
            printf("Input tidak valid! Masukkan Y atau T: ");
        }
    }
}

int cek_terdaftar(const char *nama)
{
    FILE *file = fopen("data_anggota.txt", "r");
    char baris[MAX_BUFFER];
    char cari_str[MAX_BUFFER];

    if (file == NULL)
    {
        return 0;
    }

    snprintf(cari_str, sizeof(cari_str), "Nama Lengkap : %s", nama);

    while (fgets(baris, sizeof(baris), file))
    {
        if (strstr(baris, cari_str) != NULL)
        {
            ditemukan = 1;
            break;
        }
    }

    fclose(file);
    return ditemukan;
}

void pinbook()
{
    booktopia();
    bingkaibebas(70, 14, 43, 23);
    time_t sekarang = time(NULL);
    struct tm waktu = *localtime(&sekarang);
    char temp_id[MAX_BUFFER];

    FILE *fpinjam;
    FILE *fbuku;
    FILE *temp;

    char baris[MAX_BUFFER];
    char buffer[MAX_BUFFER * 100];
    int ditemukan = 0;
    int stok;
    buffer[0] = '\0';

    gotoxy(47, 24);
    printf("                           ISI DATA                             ");
    gotoxy(46, 25);
    printf("_________________________________________________________________");
    gotoxy(47, 26);
    printf("  Nama Lengkap    : ");
    gotoxy(46, 27);
    printf("_________________________________________________________________");
    gotoxy(47, 28);
    printf("  ID Buku         : ");
    gotoxy(46, 29);
    printf("_________________________________________________________________");

    back();
    press = getch();
    if (press == 27)
    {
        hapus();
        berandadmin();
    }

    gotoxy(67, 26);
    val_nama(nama);

    ditemukan = cek_terdaftar(nama);
    if (ditemukan == 0)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 26);
        printf("     ANDA BELUM TERDAFTAR!   ");
        gotoxy(62, 27);
        printf("SILAHKAN DAFTAR TERLEBIH DAHULU!");
        Sleep(3000);
        hapus();
        daftar_anggota();
    }

    gotoxy(67, 28);
    val_idpinbuku(id_buku);

    fbuku = fopen("daftar_buku.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fbuku == NULL || temp == NULL)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 27);
        printf("Tidak dapat membuka file daftar_buku.txt");
        hapus();
        pinbook();
        return;
    }

    while (fgets(baris, sizeof(baris), fbuku))
    {
        sscanf(baris, "%s", temp_id);
        if (strcmp(temp_id, id_buku) == 0)
        {
            ditemukan = 1;
            char judul[MAX_BUFFER], penulis[MAX_BUFFER];
            sscanf(baris, "%s\t%[^\t]\t%[^\t]\t%d", temp_id, judul, penulis, &stok);

            if (stok > 0)
            {
                stok--;
                fprintf(temp, "%-4s\t%-20s\t%-20s\t%-4d\n", temp_id, judul, penulis, stok);
            }
            else
            {
                clear_bingkai(45, 24, 66, 10);
                gotoxy(62, 26);
                printf("     STOK BUKU HABIS!   ");
                Sleep(3000);
                fclose(fbuku);
                fclose(temp);
                remove("temp.txt");
                hapus();
                pinbook();
                return;
            }
        }
        else
        {
            fputs(baris, temp);
        }
    }

    fclose(fbuku);
    fclose(temp);

    if (!ditemukan)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 26);
        printf("     ID BUKU TIDAK TERSEDIA!   ");
        Sleep(3000);
        remove("temp.txt");
        hapus();
        pinbook();
        return;
    }

    remove("daftar_buku.txt");
    rename("temp.txt", "daftar_buku.txt");

    gotoxy(47, 30);
    printf("  Tanggal Pinjam  : %d / %s / %d\n", waktu.tm_mday, bul[waktu.tm_mon], 1900 + waktu.tm_year);
    gotoxy(46, 31);
    printf("_________________________________________________________________");
    gotoxy(47, 32);
    printf("  Tenggat Waktu   : %d / %s / %d\n", 7 + waktu.tm_mday, bul[waktu.tm_mon], 1900 + waktu.tm_year);

    fpinjam = fopen("data_peminjaman.txt", "a");
    if (fpinjam != NULL)
    {
        fprintf(fpinjam, "Nama : %s  || ID Buku : %s  || Tenggat Waktu : %d / %d / %d  ||\n", nama, id_buku, 7 + waktu.tm_mday, waktu.tm_mon + 1, 1900 + waktu.tm_year);
        fprintf(fpinjam, "---------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        fclose(fpinjam);
    }

    gotoxy(62, 34);
    printf("     PEMINJAMAN BERHASIL!   ");

    Sleep(3000);

    hapus();
    berandadmin();
}

void daftar_pin()
{
    FILE *fpinjam = fopen("data_peminjaman.txt", "r");
    char baris[MAX_BUFFER];
    int current_y = 1;

    if (fpinjam == NULL)
    {
        printf("Tidak dapat membuka file data_peminjaman.txt\n");
        hapus();
        peminjaman();
    }

    gotoxy(2, current_y);
    while (fgets(baris, sizeof(baris), fpinjam))
    {
        gotoxy(2, current_y);
        printf("%s", baris);
        current_y++;
    }

    fclose(fpinjam);

    press = getch();
    back();
    if (press == 27)
    {
        hapus();
        berandadmin();
    }
    else
    {
        daftar_pin();
    }
}

void peminjaman()
{
    booktopia();
    char pinjam[2][100] = {"PEMINJAMAN BUKU", "DAFTAR PINJAM"};
    int tamp, pilih = 0;

    bingkaibebas(25, 5, 50, 28);
    gotoxy(55, 30);
    printf("%s", pinjam[0]);
    bingkaibebas(25, 5, 90, 28);
    gotoxy(96, 30);
    printf("%s", pinjam[1]);
    while (1)
    {
        if (pilih == 0)
        {
            txcolor(3);
            bingkaibebas(25, 5, 50, 28);
            gotoxy(55, 30);
            txcolor(14);
            printf("%s", pinjam[0]);
        }
        else if (pilih == 1)
        {
            txcolor(3);
            bingkaibebas(25, 5, 90, 28);
            gotoxy(96, 30);
            txcolor(14);
            printf("%s", pinjam[1]);
        }

        tamp = getch();
        if (tamp == 0 || tamp == 224)
        {
            tamp = getch();
            if (tamp == 77)
            {
                pilih++;
                if (pilih > 1)
                {
                    pilih = 1;
                }
            }
            else if (tamp == 75)
            {
                pilih--;
                if (pilih < 0)
                {
                    pilih = 0;
                }
            }
        }
        else if (tamp == 13)
        {
            if (pilih == 0)
            {
                hapus();
                pinbook();
                break;
            }
            else if (pilih == 1)
            {
                hapus();
                daftar_pin();
                break;
            }
            getchar();
        }

        bingkaibebas(25, 5, 50, 28);
        bingkaibebas(25, 5, 90, 28);

        txcolor(9);
        gotoxy(55, 30);
        txcolor(14);
        printf("%s", pinjam[0]);
        txcolor(9);
        gotoxy(96, 30);
        txcolor(14);
        printf("%s", pinjam[1]);
    }
}

void pengembalian()
{
    booktopia();
    bingkaibebas(70, 12, 43, 23);

    FILE *fpinjam;
    FILE *fbuku;
    FILE *temp;
    FILE *ftemp_peminjaman;

    char baris[MAX_BUFFER];
    char temp_id[MAX_BUFFER];
    int ditemukan = 0;
    int stok;

    gotoxy(47, 24);
    printf("                           ISI DATA                             ");
    gotoxy(46, 25);
    printf("_________________________________________________________________");
    gotoxy(47, 26);
    printf("  Nama Lengkap    : ");
    gotoxy(46, 27);
    printf("_________________________________________________________________");
    gotoxy(47, 28);
    printf("  ID Buku         : ");
    gotoxy(46, 29);
    printf("_________________________________________________________________");

    back();
    press = getch();
    if (press == 27)
    {
        hapus();
        berandadmin();
    }

    gotoxy(67, 26);
    val_nama(nama);

    ditemukan = cek_terdaftar(nama);
    if (ditemukan == 0)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 26);
        printf("     ANDA BELUM TERDAFTAR!   ");
        gotoxy(62, 27);
        printf("TIDAK DAPAT MENGEMBALIKAN BUKU");
        Sleep(3000);
        hapus();
        berandadmin();
        return;
    }

    gotoxy(67, 28);
    val_idpinbuku(id_buku);

    fbuku = fopen("daftar_buku.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fbuku == NULL || temp == NULL)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 27);
        printf("Tidak dapat membuka file daftar_buku.txt");
        hapus();
        pengembalian();
        return;
    }

    while (fgets(baris, sizeof(baris), fbuku))
    {
        sscanf(baris, "%s", temp_id);
        if (strcmp(temp_id, id_buku) == 0)
        {
            ditemukan = 1;
            char judul[MAX_BUFFER], penulis[MAX_BUFFER];
            sscanf(baris, "%s\t%[^\t]\t%[^\t]\t%d", temp_id, judul, penulis, &stok);

            stok++;
            fprintf(temp, "%-4s\t%-20s\t%-20s\t%-4d\n", temp_id, judul, penulis, stok);
        }
        else
        {
            fputs(baris, temp);
        }
    }

    fclose(fbuku);
    fclose(temp);

    if (!ditemukan)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 26);
        printf("     ID BUKU TIDAK TERSEDIA!   ");
        Sleep(3000);
        remove("temp.txt");
        hapus();
        pengembalian();
        return;
    }

    remove("daftar_buku.txt");
    rename("temp.txt", "daftar_buku.txt");

    fpinjam = fopen("data_peminjaman.txt", "r");
    ftemp_peminjaman = fopen("temp_peminjaman.txt", "w");
    if (fpinjam == NULL || ftemp_peminjaman == NULL)
    {
        clear_bingkai(45, 24, 66, 10);
        gotoxy(62, 27);
        printf("Tidak dapat membuka file data_peminjaman.txt");
        hapus();
        pengembalian();
        return;
    }

    while (fgets(baris, sizeof(baris), fpinjam))
    {
        if (strstr(baris, nama) == NULL || strstr(baris, id_buku) == NULL)
        {
            fputs(baris, ftemp_peminjaman);
        }
        else
        {
            fgets(baris, sizeof(baris), fpinjam);
        }
    }

    fclose(fpinjam);
    fclose(ftemp_peminjaman);

    remove("data_peminjaman.txt");
    rename("temp_peminjaman.txt", "data_peminjaman.txt");

    gotoxy(62, 34);
    printf("     PENGEMBALIAN BERHASIL!   ");

    hapus();
    berandadmin();
}

void daftar_anggota()
{

    booktopia();
    tamp_daftar();
    bingkaibebas(70, 15, 43, 21);

    int find;

    FILE *fanggota;

    gotoxy(47, 22);
    printf("                            ISI DATA                             ");
    gotoxy(46, 23);
    printf("_________________________________________________________________");
    gotoxy(47, 24);
    printf("  Nama Lengkap    : ");
    gotoxy(46, 25);
    printf("_________________________________________________________________");
    gotoxy(47, 26);
    printf("  Usia            : ");
    gotoxy(46, 27);
    printf("_________________________________________________________________");
    gotoxy(47, 28);
    printf("  No Ponsel       : ");
    gotoxy(46, 29);
    printf("_________________________________________________________________");
    gotoxy(47, 30);
    printf("  Email Anda      : ");
    gotoxy(46, 31);
    printf("_________________________________________________________________");

    back();
    press = getch();
    if (press == 27)
    {
        hapus();
        berandadmin();
    }

    gotoxy(67, 24);
    val_nama(nama);

    ditemukan = cek_terdaftar(nama);
    if (ditemukan == 1)
    {
        clear_bingkai(45, 22, 66, 13);
        gotoxy(64, 26);
        printf("   NAMA SUDAH TERDAFTAR    ");
        gotoxy(64, 27);
        printf("TIDAK DAPAT MENDAFTAR LAGI!");
        Sleep(4000);
        hapus();
        berandadmin();
    }

    gotoxy(67, 26);
    val_usia(usia);
    gotoxy(67, 28);
    val_nomor(nomor);
    gotoxy(67, 30);
    val_email(email);

    gotoxy(65, 33);
    printf("<< PENDAFTARAN BERHASIL >>");
    Sleep(500);
    gotoxy(65, 33);
    printf("                          ");
    Sleep(500);
    gotoxy(65, 33);
    printf("<< PENDAFTARAN BERHASIL >>");
    Sleep(500);
    gotoxy(65, 33);
    printf("                          ");

    fanggota = fopen("data_anggota.txt", "a");
    if (fanggota != NULL)
    {
        fprintf(fanggota, "Nama Lengkap : %s\n", nama);
        fprintf(fanggota, "Usia         : %s\n", usia);
        fprintf(fanggota, "No Ponsel    : %s\n", nomor);
        fprintf(fanggota, "Email Anda   : %s\n", email);
        fprintf(fanggota, "----------------------------------------\n");
        fclose(fanggota);
    }

    hapus();
    berandadmin();
}

void berandadmin()
{
    booktopia();
    tamp_berandamin();

    bingkaibebas(24, 5, 18, 24);
    gotoxy(22, 26);
    printf("  1.PEMINJAMAN");

    bingkaibebas(24, 5, 68, 24);
    gotoxy(72, 26);
    printf("  2.PENGEMBALIAN");

    bingkaibebas(24, 5, 116, 24);
    gotoxy(122, 26);
    printf(" 3.PERSEDIAAN");

    bingkaibebas(24, 5, 18, 32);
    gotoxy(22, 34);
    printf(" 4.DAFTAR ANGGOTA");

    bingkaibebas(24, 5, 116, 32);
    gotoxy(122, 34);
    printf("    5.EXIT");

    bingkaibebas(24, 5, 68, 32);
    gotoxy(72, 34);
    printf("    PILIH : ");

    char tekan;
    int p = 0;
    while (1)
    {
        gotoxy(72, 34);
        printf("    PILIH : ");
        back();

        tekan = getch();
        if (tekan == 27)
        {
            hapus();
            pilih();
        }

        if (tekan == '1')
        {
            p = 1;
            break;
        }
        else if (tekan == '2')
        {
            p = 2;
            break;
        }
        else if (tekan == '3')
        {
            p = 3;
            break;
        }
        else if (tekan == '4')
        {
            p = 4;
            break;
        }
        else if (tekan == '5')
        {
            p = 5;
            break;
        }
        else
        {
            gotoxy(72, 34);
            printf("            ");
            gotoxy(72, 34);
            printf("    INVALID ");
            Sleep(700);
            gotoxy(72, 34);
            printf("            ");
        }
    }
    if (p == 1)
    {
        hapus();
        peminjaman();
    }
    else if (p == 2)
    {
        hapus();
        pengembalian();
    }
    else if (p == 3)
    {
        hapus();
        persediaan();
    }
    else if (p == 4)
    {
        hapus();
        daftar_anggota();
    }
    else if (p == 5)
    {
        hapus();
        pilih();
    }
}

void admin()
{
    char passmin[20];
    int limit = 0;

    booktopia();
    tamp_admin1();
    harry();
    bingkaibebas(35, 5, 60, 24);

    gotoxy(63, 26);
    printf("KODE ADMIN : ");

    back();
    press = getch();
    if (press == 27)
    {
        hapus();
        pilih();
    }

    do
    {

        int x = 0;

        gotoxy(76, 26);
        passmin[x] = getch();

        while (passmin[x] != 13)
        {
            if (passmin[x] == 8)
            {
                x--;
                if (x < 0)
                {
                    x = 0;
                }
                gotoxy(76 + x, 26);
                printf(" ");
            }
            else if (isdigit(passmin[x]))
            {
                printf("*");
                x++;
            }
            if (x > 8)
            {
                x = 8;
                gotoxy(84, 26);
                printf(" ");
            }
            gotoxy(76 + x, 26);
            passmin[x] = getch();
        }
        passmin[x] = '\0';

        if (strlen(passmin) <= 8 && strcmp(passmin, "24042006") == 0)
        {
            gotoxy(68, 34);
            printf("<< LOGIN BERHASIL >>");
            Sleep(500);
            gotoxy(68, 34);
            printf("                    ");
            Sleep(500);
            gotoxy(68, 34);
            printf("<< LOGIN BERHASIL >>");
            Sleep(500);
            gotoxy(68, 34);
            printf("                    ");
            loading();
            hapus();
            berandadmin();
        }
        else
        {
            gotoxy(65, 31);
            printf("Kode yang dimasukan salah !!");
            Sleep(400);
            gotoxy(65, 31);
            printf("                            ");
            Sleep(350);
            gotoxy(65, 31);
            printf("Kode yang dimasukan salah !!");
            Sleep(600);
            gotoxy(65, 31);
            printf("                            ");
            Sleep(300);
            limit++;
            gotoxy(76, 26);
            printf("         ");
        }
    } while (limit < 3);

    gotoxy(68, 34);
    printf("Kesempatan habis!");
    Sleep(500);
    gotoxy(68, 34);
    printf("                 ");
    Sleep(350);
    gotoxy(68, 34);
    printf("Kesempatan habis!");
    Sleep(700);
    gotoxy(68, 34);
    printf("                 ");
    Sleep(350);

    for (int a = 0; a <= 10; a++)
    {
        gotoxy(58, 36);
        printf("Tunggu dalam %d untuk kembali mengakses", a);
        Sleep(500);
    }
    hapus();
    admin();
}

void about()
{
    booktopia();
    tamp_about();

    bingkaibebas(120, 15, 19, 23);
    gotoxy(65, 25);
    Sleep(50);
    printf(" A B O U T O P I A ");
    gotoxy(27, 28);
    Sleep(70);
    printf("                             Halo! Selamat datang di Booktopia!!");
    gotoxy(27, 29);
    Sleep(90);
    printf("Booktopia merupakan program yang di buat dari tanggal 31 Desember 2024, dan di dirancang khusus untuk admin");
    gotoxy(27, 30);
    Sleep(110);
    printf("                      Yang dimana mempermudah admin mengelola data peminjam");
    gotoxy(27, 31);
    Sleep(130);
    printf("                          dan admin dapat melihat riwayat peminjaman");
    gotoxy(27, 32);
    Sleep(140);
    printf("               Selain itu di Booktopia ini, admin juga dapat menambahkan data buku");
    gotoxy(27, 33);
    Sleep(160);
    printf("                          menambahkan stok buku, dan menghapus buku");
    gotoxy(27, 34);
    Sleep(180);
    printf("                     Program ini diharapkan dapat mempermudah penggunanya");
    gotoxy(27, 35);
    Sleep(200);
    printf("                                dengan fitur-fitur yang tersedia");

    back();
    do
    {
        press = getch();
        if (press == 27)
        {
            hapus();
            pilih();
        }
    } while (press != 27);
}

void pilih()
{
    int tekan = 1;

    booktopia();
    tamp_menu();

    setcolor(1, 3);
    kotak(10, 28, 25, 5);
    gotoxy(16, 30);
    printf("1. A D M I N");

    setcolor(14, 3);
    kotak(67, 28, 25, 5);
    gotoxy(73, 30);
    printf("2.  A B O U T");

    setcolor(14, 3);
    kotak(125, 28, 25, 5);
    gotoxy(131, 30);
    printf("0.  E X I T");

    while ((pilihan = getch()) != 13)
    {
        if (pilihan == 77)
        {
            if (tekan == 1)
            {
                tekan = 2;
                setcolor(14, 3);
                kotak(10, 28, 25, 5);
                gotoxy(16, 30);
                printf("1. A D M I N");

                setcolor(1, 3);
                kotak(67, 28, 25, 5);
                gotoxy(73, 30);
                printf("2.  A B O U T");

                setcolor(14, 3);
                kotak(125, 28, 25, 5);
                gotoxy(131, 30);
                printf("0.  E X I T");
            }
            else if (tekan == 2)
            {
                tekan = 3;
                setcolor(14, 3);
                kotak(10, 28, 25, 5);
                gotoxy(16, 30);
                printf("1. A D M I N");

                setcolor(14, 3);
                kotak(67, 28, 25, 5);
                gotoxy(73, 30);
                printf("2.  A B O U T");

                setcolor(1, 3);
                kotak(125, 28, 25, 5);
                gotoxy(131, 30);
                printf("0.  E X I T");
            }
            else if (tekan == 3)
            {
                tekan = 1;
                setcolor(1, 3);
                kotak(10, 28, 25, 5);
                gotoxy(16, 30);
                printf("1. A D M I N");

                setcolor(14, 3);
                kotak(67, 28, 25, 5);
                gotoxy(73, 30);
                printf("2.  A B O U T");

                setcolor(14, 3);
                kotak(125, 28, 25, 5);
                gotoxy(131, 30);
                printf("0.  E X I T");
            }
        }
        else if (pilihan == 75)
        {
            if (tekan == 3)
            {
                tekan = 2;
                setcolor(14, 3);
                kotak(10, 28, 25, 5);
                gotoxy(16, 30);
                printf("1. A D M I N");

                setcolor(1, 3);
                kotak(67, 28, 25, 5);
                gotoxy(73, 30);
                printf("2.  A B O U T");

                setcolor(14, 3);
                kotak(125, 28, 25, 5);
                gotoxy(131, 30);
                printf("0.  E X I T");
            }
            else if (tekan == 2)
            {
                tekan = 1;
                setcolor(1, 3);
                kotak(10, 28, 25, 5);
                gotoxy(16, 30);
                printf("1. A D M I N");

                setcolor(14, 3);
                kotak(67, 28, 25, 5);
                gotoxy(73, 30);
                printf("2.  A B O U T");

                setcolor(14, 3);
                kotak(125, 28, 25, 5);
                gotoxy(131, 30);
                printf("0.  E X I T");
            }
            else if (tekan == 1)
            {
                tekan = 3;

                setcolor(14, 3);
                kotak(10, 28, 25, 5);
                gotoxy(16, 30);
                printf("1. A D M I N");

                setcolor(14, 3);
                kotak(67, 28, 25, 5);
                gotoxy(73, 30);
                printf("2.  A B O U T");

                setcolor(1, 3);
                kotak(125, 28, 25, 5);
                gotoxy(131, 30);
                printf("0.  E X I T");
            }
        }
    }
    if (tekan == 1)
    {
        hapus();
        admin();
    }
    else if (tekan == 2)
    {
        hapus();
        about();
    }
    else if (tekan == 3)
    {
        exit(0);
    }
}

void tamp_awal()
{
    char press[50] = "PRESS ANYKEY TO CONTINUE!";

    bingkai(0, 0, 161, 41, 14, 9);
    booktopia();
    buku_samping();
    tamp_welcome();
    loading();

    gotoxy(64, 39);
    for (int p = 0; p < press[p] != 0; p++)
    {
        printf("%c", press[p]);
        Sleep(50);
    }

    getch();
    hapus();
    pilih();
}