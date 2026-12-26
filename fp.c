#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <string.h>

//saya akan menggunakan komentar di program ini supaay gampang ngenalin perintahnya

//variabel global saya simpan disini
int pickkategori = 0;
int pickpilihan = 0;
int mainflag = 0;
int flagadd = 0;
int flagedit = 0;
//vg area

// FUNCTION PROTOTYPES ---------

void mainmenu(void);
void optmenu(int pick);

int inputBarisEsc(const char *prompt, char *buffer, size_t ukuran);
int inputHargaEsc(long long *harga);

void tambah(void);
void tambah1(void);
void tambah2(void);
void tambah3(void);
void tambah4(void);

void showtime(void);
void showtimewonder(void);
void showsmall(int index);
void showshowshow(int index);

void timpa();
void otwtimpa(int index);
void otwtimpa1(int index);
void otwtimpa2(int index);
void otwtimpa3(int index);
void otwtimpa4(int index);

void altdel();
void dihapus(int index);
void gone(int index);

void load(void);
int save(void);

//-------------------------------


//global structt
//daftar item, info apapun itu
struct Item {
    int type;
    char name[100];
    char desc[250];
    long long prc;
};

//ini buat ngelist item, sm flag buat nunjuk indexnya
struct Item katalog[125];
struct Item sementara[1];
int isiitem = 0;

//gs area



//fungsi fungsi
void pengalihan(){
    return;
}
//gaguna sebenernya, biar loadingnya kyk ngarah ke sesuatu aja

void loadingpalsu(const char *teks, int titik, int delayMs, int kemana){
    printf("\n\n");
    printf("%s", teks);
    
    for (int i = 0; i < titik; i++) {
        fflush(stdout); 
        Sleep(delayMs);  
        printf(".");
    }
    printf("\n\n");

    if (kemana == 0){
        mainmenu();
    }
    else if (kemana == 1){
        pengalihan();
        return;
    }
    else if (kemana == 2){
        tambah();
        return;
    }
    else if (kemana == 3){
        timpa();
        return;
    }
    else if (kemana == 4){}
    else if (kemana == 5){
        showtime();
        return;
    }
    else if (kemana == 6){
        showtimewonder();
        return;
    }
    else if (kemana == 7){
        altdel();
        return;
    }
}

void load() {

    FILE *fp = fopen("inventory.txt", "r");

    if (fp == NULL) {
        printf("File belum tersedia. Buat data baru.\n");
        return;
    }

    isiitem = 0;

    while (isiitem < 125 && fscanf(fp, "%d|%99[^|]|%249[^|]|%lld",
        &katalog[isiitem].type,
        katalog[isiitem].name,
        katalog[isiitem].desc,
        &katalog[isiitem].prc) == 4){

            isiitem++;
        }

    fclose(fp);

}

int save(void){

    FILE *fp = fopen("inventory.txt", "w");

    if (fp == NULL){
        printf("Gagal membuka file untuk menyimpan!\n");
        return 0;
    }

    for (int i = 0; i < isiitem; i++){

        fprintf(fp, "%d|%s|%s|%lld\n",
            katalog[i].type,
            katalog[i].name,
            katalog[i].desc,
            katalog[i].prc);
    }

    int berhasil = (ferror(fp) == 0);

    if (fclose(fp) != 0){
        berhasil = 0;
    }

    return berhasil;
}

int inputBarisEsc(const char *prompt, char *buffer, size_t ukuran){
    
    size_t posisi = 0;
    if (ukuran < 2){
        return -1;
    }

    printf("%s", prompt);

    while (1){

        int ch = _getch();

        // ESC 
        if (ch == 27){
            printf("\n");
            return 0;
        }

        // Abaikan panah
        if (ch == 0 || ch == 224){
            _getch();
            continue;
        }

        // Enter 
        if (ch == 13){

            buffer[posisi] = '\0';
            printf("\n");

            if (posisi == 0){
                return -1;
            }

            return 1;
        }

        // Backspace
        if (ch == 8){

            if (posisi > 0){
                posisi--;
                printf("\b \b");
            }

            continue;
        }

        // Tolak |
        if (!isprint((unsigned char)ch) || ch == '|'){
            putchar('\a');
            continue;
        }

        // Masukkan karakter ke buffer
        if (posisi < ukuran - 1){

            buffer[posisi++] = (char)ch;
            putchar(ch);

        }
        else{
            putchar('\a');
        }
    }
}

int inputHargaEsc(long long *harga){

    char buffer[64];

    while (1){

        int status = inputBarisEsc(
            "Harga Produk (ESC untuk kembali): ",
            buffer,
            sizeof(buffer)
        );

        if (status == 0){
            return 0;
        }

        if (status == -1){
            printf("Harga tidak boleh kosong!\n");
            Sleep(700);
            continue;
        }

        // periksa panjang input, pake 18 digit soalnya tdi pake long long
        if (strlen(buffer) > 18){
            printf("Harga terlalu besar!\n");
            Sleep(700);
            continue;
        }

        // cek klo isinya cuma angka
        int valid = 1;
        for (int i = 0; buffer[i] != '\0'; i++){

            if (!isdigit((unsigned char)buffer[i])){
                valid = 0;
                break;
            }
        }

        if (!valid){
            printf("Harga harus berupa angka!\n");
            Sleep(700);
            continue;
        }

        // ubah string menjadi long long
        long long nilai = atoll(buffer);

        if (nilai <= 0){
            printf("Harga harus lebih dari 0!\n");
            Sleep(700);
            continue;
        }

        *harga = nilai;

        return 1;
    }
}

void tambah(){
    if(isiitem >= 125){
        loadingpalsu("Inventory penuh, Gagal menambah, Kembali ke opsi", 5, 400, 1);
        return;
    }

    flagadd = 0;
    tambah1();
    return;
}

void tambah1(){

    const char *tadipilih[] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    char namap[100];
    katalog[isiitem].type = pickkategori;

    while (1){

        system("cls");

        printf("==============================================\n");
        printf("          Tambah Data : %s\n", tadipilih[pickkategori]);
        printf("          Tekan ESC untuk Kembali\n");
        printf("==============================================\n\n");

        int status = inputBarisEsc("Nama Produk: ", namap, sizeof(namap));
        if (status == 0){
            return;
        }
        if (status == -1){
            printf("Nama tidak boleh kosong!\n");
            Sleep(700);
            continue;
        }
        break;
    }

    strcpy(katalog[isiitem].name, namap);
    tambah2();
    if (flagadd == 0){
        tambah1();
    }
}
void tambah2(){

    const char *tadipilih[] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    char descp[250];

    while (1){

        system("cls");
        printf("==============================================\n");
        printf("          Tambah Data : %s\n", tadipilih[pickkategori]);
        printf("          Tekan ESC untuk Kembali\n");
        printf("==============================================\n\n");

        int status = inputBarisEsc("Deskripsi Produk: ", descp, sizeof(descp));
        if (status == 0){
            return;
        }
        if (status == -1){
            printf("Deskripsi tidak boleh kosong!\n");
            Sleep(700);
            continue;
        }
        break;
    }

    strcpy(katalog[isiitem].desc, descp);
    tambah3();
    if (flagadd == 0){
        tambah2();
    }
}
void tambah3(){

    const char *tadipilih[] = {"Semen", "Cat", "Keramik","Sanitasi", "Elektronik"};
    long long pricep = 0;

    system("cls");
    printf("==============================================\n");
    printf("          Tambah Data : %s\n", tadipilih[pickkategori]);
    printf("          Tekan ESC untuk Kembali\n");
    printf("==============================================\n\n");

    if (!inputHargaEsc(&pricep)){
        return;
    }

    katalog[isiitem].prc = pricep;
    tambah4();
    if (flagadd == 0){
        tambah3();
    }
}
void tambah4(){

    const char *tadipilih[] = {"Semen", "Cat", "Keramik","Sanitasi", "Elektronik"};
    const char *ooo[] = {"Ya", "Tidak"};
    int aaa = 2;
    int bbb = 0;

    while (1){

        system("cls");
        printf("==============================================\n");
        printf("       Konfirmasi Tambah Data : %s\n", tadipilih[pickkategori]);
        printf("          Tekan ESC untuk Kembali\n");
        printf("==============================================\n\n");

        printf("   Nama Produk      : %s\n", katalog[isiitem].name);
        printf("   Deskripsi Produk : %s\n", katalog[isiitem].desc);
        printf("   Harga Produk     : %lld\n\n", katalog[isiitem].prc);

        printf("==============================================\n");

        for (int i = 0; i < aaa; i++){
            if (i == bbb){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", ooo[i]);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", ooo[i]);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n==============================================\n");

        int ch = _getch();
        if (ch == 0 || ch == 224){
            int key = _getch();
            if (key == 72){
                bbb = (bbb - 1 + aaa) % aaa;
            }
            else if (key == 80){
                bbb = (bbb + 1) % aaa;
            }
        }
        else if (ch == 13){
            break;
        }
        else if (ch == 27){
            return;
        }
    }

    // konfirm Ya
    if (bbb == 0){
        isiitem++;
        if (save()){
            flagadd = 1;
            loadingpalsu("Berhasil menyimpan data! Kembali ke menu opsi", 5, 400, 1);
            return;
        }

        // batal klo gagal
        isiitem--;

        printf("\nGagal menyimpan data!");
        Sleep(1000);
        return;
    }
    // misal Tidak
    else if (bbb == 1){
        return;
    }
}
//fungsi tambah akhirnya beres, pls jgn disentuh kodenya, udh bener gausah disentuh lagi pls


void showtime(){

    const char *tadipilih[] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};

    int indeksBarang[125];
    int jumlah = 0;
    int pilihan = 0;

    for(int i = 0; i < isiitem; i++){

        if(katalog[i].type == pickkategori){
            indeksBarang[jumlah] = i;
            jumlah++;
        }
    }

    if(jumlah == 0){

        system("cls");

        printf("==============================================\n");
        printf("       Belum ada barang kategori %s\n", tadipilih[pickkategori]);
        printf("==============================================\n");
        printf("       Tekan tombol apa saja untuk kembali\n");

        _getch();
        return;
    }

    while(1){

        system("cls");

        printf("==============================================\n");
        printf("        Menampilkan semua %s\n", tadipilih[pickkategori]);
        printf("==============================================\n\n");

        for(int i = 0; i < jumlah; i++){

            if(i == pilihan){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", katalog[indeksBarang[i]].name);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", katalog[indeksBarang[i]].name);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n");
        printf("==============================================\n");
        printf("Tekan A untuk tampilkan semua data di inventaris\n");
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n");

        int ch = _getch();
        if(ch == 0 || ch == 224){

            int key = _getch();
            if(key == 72){
                pilihan = (pilihan - 1 + jumlah) % jumlah;
            }
            else if(key == 80){
                pilihan = (pilihan + 1) % jumlah;
            }
        }
        else if(ch == 27){
            return;
        }
        else if(ch == 13){
            showsmall(indeksBarang[pilihan]);
        }
        else if(toupper((unsigned char)ch) == 'A'){
            loadingpalsu("Bersiap menampilkan semua data", 10, 200, 6);
        }
    }
}
void showsmall(int index){

    if(index < 0 || index >= isiitem){
        return;
    }

    while(1){
        system("cls");

        printf("==============================================\n");
        printf("       Menampilkan data : %s\n", katalog[index].name);
        printf("==============================================\n\n");

        printf("Nama item : %s\n", katalog[index].name);
        printf("Deskripsi : %s\n", katalog[index].desc);
        printf("Harga     : %lld\n", katalog[index].prc);

        printf("\n");
        printf("==============================================\n");
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n");

        int ch = _getch();
        if(ch == 27){
            return;
        }
    }
}
void showtimewonder(){

    int pilihan = 0;
    if(isiitem == 0){

        system("cls");
        printf("==============================================\n");
        printf("         Inventaris masih kosong!\n");
        printf("==============================================\n");
        printf("       Tekan tombol apa saja untuk kembali\n");

        _getch();
        return;
    }

    while(1){

        system("cls");
        printf("==============================================\n");
        printf("            Menampilkan semua data\n");
        printf("==============================================\n\n");

        for(int i = 0; i < isiitem; i++){
            if(i == pilihan){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", katalog[i].name);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", katalog[i].name);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n");
        printf("==============================================\n");
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n");

        int ch = _getch();
        if(ch == 0 || ch == 224){
            int key = _getch();
            if(key == 72){
                pilihan = (pilihan - 1 + isiitem) % isiitem;
            }
            else if(key == 80){
                pilihan = (pilihan + 1) % isiitem;
            }
        }
        else if(ch == 27){
            return;
        }
        else if(ch == 13){
            showshowshow(pilihan);
        }
    }
}
void showshowshow(int index){

    if(index < 0 || index >= isiitem){
        return;
    }

    while(1){

        system("cls");
        printf("==============================================\n");
        printf("       Menampilkan data : %s\n", katalog[index].name);
        printf("==============================================\n\n");

        printf("Nama item : %s\n", katalog[index].name);
        printf("Deskripsi : %s\n", katalog[index].desc);
        printf("Harga     : %lld\n", katalog[index].prc);

        printf("\n");
        printf("==============================================\n");
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n");

        int ch = _getch();

        if(ch == 27){
            return;
        }
    }
}
//yay


void timpa(){

    const char *tadipilih[] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    int indeksBarang[125];
    int jumlah = 0;
    int pilihan = 0;

    for(int i = 0; i < isiitem; i++){

        if(katalog[i].type == pickkategori){
            indeksBarang[jumlah] = i;
            jumlah++;
        }
    }

    if(jumlah == 0){

        system("cls");

        printf("==============================================\n");
        printf("       Belum ada barang kategori %s\n", tadipilih[pickkategori]);
        printf("==============================================\n");
        printf("       Tekan tombol apa saja untuk kembali\n");

        _getch();
        return;
    }

    while(1){

        system("cls");

        printf("==============================================\n");
        printf("         Pilih data %s untuk diubah\n", tadipilih[pickkategori]);
        printf("==============================================\n\n");

        for(int i = 0; i < jumlah; i++){

            if(i == pilihan){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", katalog[indeksBarang[i]].name);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", katalog[indeksBarang[i]].name);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n");
        printf("==============================================\n");
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n");

        int ch = _getch();
        if(ch == 0 || ch == 224){

            int key = _getch();
            if(key == 72){
                pilihan = (pilihan - 1 + jumlah) % jumlah;
            }
            else if(key == 80){
                pilihan = (pilihan + 1) % jumlah;
            }
        }
        else if(ch == 27){
            return;
        }
        else if(ch == 13){
            otwtimpa(indeksBarang[pilihan]);
        }
    }
}
void otwtimpa(int index){
    const char *hi[] = {"Ya", "Tidak"};
    int aaa = 2;
    int bbb = 0;
    if(index < 0 || index >= isiitem){
        return;
    }

    while(1){
        system("cls");
        printf("==============================================\n");
        printf("    Konfirmasi perubahan data : %s\n", katalog[index].name);
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n\n");

        printf("Nama item : %s\n", katalog[index].name);
        printf("Deskripsi : %s\n", katalog[index].desc);
        printf("Harga     : %lld\n", katalog[index].prc);

        printf("\n");
        printf("==============================================\n");
        
        for (int i = 0; i < aaa; i++){

            if (i == bbb){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", hi[i]);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", hi[i]);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("==============================================\n");

        int ch = _getch();
        if (ch == 0 || ch == 224){
            int key = _getch();
            if (key == 72){
                bbb = (bbb - 1 + aaa) % aaa;
            }
            else if (key == 80){
                bbb = (bbb + 1) % aaa;
            }
        }
        else if(ch == 27){
            return;
        }
        else if(ch == 13){
            break;
        }
    }

    if(bbb == 0){
        flagedit = 0;
        otwtimpa1(index);
        return;
    }
    else {
        return;
    }
}
void otwtimpa1(int index){
    char namap[100];
    sementara[0].type = pickkategori;

    while (1){

        system("cls");

        printf("==============================================\n");
        printf("           Ubah Data : %s\n", katalog[index].name);
        printf("          Tekan ESC untuk Kembali\n");
        printf("==============================================\n\n");

        int status = inputBarisEsc("Nama Produk Baru: ", namap, sizeof(namap));
        if (status == 0){
            return;
        }
        if (status == -1){
            printf("Nama tidak boleh kosong!\n");
            Sleep(700);
            continue;
        }
        break;
    }

    strcpy(sementara[0].name, namap);
    otwtimpa2(index);
    if (flagedit == 0){
        otwtimpa1(index);
    }

}
void otwtimpa2(int index){
    char descp[250];

    while (1){

        system("cls");
        printf("==============================================\n");
        printf("          Ubah Data : %s\n", katalog[index].name);
        printf("          Tekan ESC untuk Kembali\n");
        printf("==============================================\n\n");

        int status = inputBarisEsc("Deskripsi Baru: ", descp, sizeof(descp));
        if (status == 0){
            return;
        }
        if (status == -1){
            printf("Deskripsi tidak boleh kosong!\n");
            Sleep(700);
            continue;
        }
        break;
    }

    strcpy(sementara[0].desc, descp);
    otwtimpa3(index);
    if (flagedit == 0){
        otwtimpa2(index);
    }

}
void otwtimpa3(int index){
    long long pricep = 0;

    system("cls");
    printf("==============================================\n");
    printf("          Ubah Data : %s\n", katalog[index].name);
    printf("          Tekan ESC untuk Kembali\n");
    printf("==============================================\n\n");

    if (!inputHargaEsc(&pricep)){
        return;
    }

    sementara[0].prc = pricep;
    otwtimpa4(index);
    if (flagedit == 0){
        otwtimpa3(index);
    }
}
void otwtimpa4(int index){
    const char *ooo[] = {"Ya", "Tidak"};
    int aaa = 2;
    int bbb = 0;

    while (1){

        system("cls");
        printf("==============================================\n");
        printf("       Konfirmasi Ubah Data : %s\n", katalog[index].name);
        printf("          Tekan ESC untuk Kembali\n");
        printf("==============================================\n\n");

        printf("   Nama Baru      : %s\n", sementara[0].name);
        printf("   Deskripsi Baru : %s\n", sementara[0].desc);
        printf("   Harga Baru     : %lld\n\n", sementara[0].prc);

        printf("==============================================\n");

        for (int i = 0; i < aaa; i++){
            if (i == bbb){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", ooo[i]);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", ooo[i]);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n==============================================\n");

        int ch = _getch();
        if (ch == 0 || ch == 224){
            int key = _getch();
            if (key == 72){
                bbb = (bbb - 1 + aaa) % aaa;
            }
            else if (key == 80){
                bbb = (bbb + 1) % aaa;
            }
        }
        else if (ch == 13){
            break;
        }
        else if (ch == 27){
            return;
        }
    }

    if(bbb == 0){
        struct Item simpenan = katalog[index];
        katalog[index] = sementara[0];

        if (save()){
            flagedit = 1;
            loadingpalsu("Berhasil menyimpan data! Kembali ke menu pengubahan data", 5, 400, 1);
            return;
        }
        else {
        printf("\nGagal menyimpan data!");
        katalog[index] = simpenan;
        Sleep(1000);
        return;
        }
    }
    else if (bbb == 1){
        return;
    }

}
//damn that was quick


void altdel(){
    const char *tadipilih[] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
    int indeksBarang[125];
    int jumlah = 0;
    int pilihan = 0;

    for(int i = 0; i < isiitem; i++){

        if(katalog[i].type == pickkategori){
            indeksBarang[jumlah] = i;
            jumlah++;
        }
    }

    if(jumlah == 0){

        system("cls");

        printf("==============================================\n");
        printf("       Belum ada barang kategori %s\n", tadipilih[pickkategori]);
        printf("==============================================\n");
        printf("       Tekan tombol apa saja untuk kembali\n");

        _getch();
        return;
    }

    while(1){

        system("cls");

        printf("==============================================\n");
        printf("         Pilih data %s untuk dihapus\n", tadipilih[pickkategori]);
        printf("==============================================\n\n");

        for(int i = 0; i < jumlah; i++){

            if(i == pilihan){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", katalog[indeksBarang[i]].name);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", katalog[indeksBarang[i]].name);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n");
        printf("==============================================\n");
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n");

        int ch = _getch();
        if(ch == 0 || ch == 224){

            int key = _getch();
            if(key == 72){
                pilihan = (pilihan - 1 + jumlah) % jumlah;
            }
            else if(key == 80){
                pilihan = (pilihan + 1) % jumlah;
            }
        }
        else if(ch == 27){
            return;
        }
        else if(ch == 13){
            dihapus(indeksBarang[pilihan]);
            return;
        }
    }
}
void dihapus(int index){
    const char *hi[] = {"Ya", "Tidak"};
    int aaa = 2;
    int bbb = 0;
    if(index < 0 || index >= isiitem){
        return;
    }

    while(1){
        system("cls");
        printf("==============================================\n");
        printf("     Konfirmasi hapus data : %s\n", katalog[index].name);
        printf("          Tekan ESC untuk kembali\n");
        printf("==============================================\n\n");

        printf("Nama item : %s\n", katalog[index].name);
        printf("Deskripsi : %s\n", katalog[index].desc);
        printf("Harga     : %lld\n", katalog[index].prc);

        printf("\n");
        printf("==============================================\n");
        
        for (int i = 0; i < aaa; i++){

            if (i == bbb){
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", hi[i]);
            }
            else{
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", hi[i]);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("==============================================\n");

        int ch = _getch();
        if (ch == 0 || ch == 224){
            int key = _getch();
            if (key == 72){
                bbb = (bbb - 1 + aaa) % aaa;
            }
            else if (key == 80){
                bbb = (bbb + 1) % aaa;
            }
        }
        else if(ch == 27){
            return;
        }
        else if(ch == 13){
            break;
        }
    }

    if(bbb == 0){
        struct Item backup = katalog[index];
        gone(index);
        
        
        if (save()){
            loadingpalsu("Berhasil menghapus data! Kembali ke menu", 10, 200, 1);
            return;
        }
        else {
        for (int i = isiitem; i > index; i--){
        katalog[i] = katalog[i - 1];
        }

        katalog[index] = backup;
        isiitem++;
        printf("\nGagal menyimpan data!");
        Sleep(1000);
        return;
        }
        return;
    }
    else {
        return;
    }
}
void gone(int index){
    for (int i = index; i < isiitem - 1; i++){
    katalog[i] = katalog[i + 1];
    }

    isiitem--;
}

//pretty self explanatory

void optmenu(int pick){

    const char *menu[] = {"Tambah Data","Ubah Data","Hapus Data","Tampilkan Data","Keluar"};
    const char *tadipilih[] = {"Semen", "Cat", "Keramik","Sanitasi","Elektronik"};
    int pil1 = 5;
    int panah = 0;

    while(1) {
        system("cls");
        printf("==============================================\n");
        printf("        Kategori dipilih : %s\n", tadipilih[pick]);
        printf("          Mau apa dengan %s ?\n", tadipilih[pick]);
        printf("==============================================\n\n");

        for (int i = 0; i < pil1; i++) {
            if (i == panah) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", menu[i]);
            } 
            else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", menu[i]);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n");
        printf("==============================================\n");
        printf("      Kamu juga bisa tekan (T), (U), (H),\n");
        printf("         (l), (K) sebagai Shortcut\n");
        printf("==============================================\n");

        int ch = _getch();
        if (ch == 0 || ch == 224){
            int key = _getch();

            if (key == 72){
                panah = (panah - 1 + pil1) % pil1;
            }
            else if (key == 80){
                panah = (panah + 1) % pil1;
            }
        }
        else if (ch == 27){
            return;
        }
        else if (ch == 13){
            if (panah == 0){
                loadingpalsu("Bersiap menambah data", 3, 200, 2);
                continue;
            }
            else if (panah == 1){
                loadingpalsu("Bersiap mengubah data", 10, 100, 3);
            }
            else if (panah == 2){
                loadingpalsu("Menampilkan data yang bisa dihapus", 10, 100, 7);
                continue;
            }
            else if (panah == 3){
                loadingpalsu("Bersiap menampilkan data", 10, 100, 5);
                continue;
            }
            else if (panah == 4){
                loadingpalsu("Kembali ke main menu", 3, 100, 1);
                return;
            }

        }
        else if (toupper((unsigned char)ch) == 'T'){
            loadingpalsu("Bersiap menambah data", 3, 200, 2);
            continue;
        }
        else if (toupper((unsigned char)ch) == 'L'){
            loadingpalsu("Bersiap menampilkan data", 10, 100, 5);
            continue;
        }
        else if (toupper((unsigned char)ch) == 'U'){
            loadingpalsu("Bersiap mengubah data", 10, 100, 3);
            continue;
        }
        else if (toupper((unsigned char)ch) == 'H'){
            loadingpalsu("Menampilkan data yang bisa dihapus", 10, 100, 7);
            continue;
        }
        else if (toupper((unsigned char)ch) == 'K'){
            loadingpalsu("Kembali ke main menu", 3, 100, 1);
            return;
        }

    }

}

//wip

void mainmenu(){
    const char *ctg[] = {"Semen", "Cat", "Keramik","Sanitasi","Elektronik"};
    int count = 5;
    int selected = 0;

    while (1) {
        system("cls");
        printf("==============================================\n");
        printf("               Selamat Datang!\n");
        printf("      Silahkan Pilih Kategori Produk\n");
        printf("==============================================\n\n");

        for (int i = 0; i < count; i++) {
            if (i == selected) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x1F);
                printf(" > %s\n", ctg[i]);
            } else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);
                printf("   %s\n", ctg[i]);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x07);

        printf("\n");
        printf("==============================================\n");
        printf("     Untuk mengakhiri program, tekan Q\n");
        printf("==============================================\n");


        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int key = _getch();
            if (key == 72) {        // atas
                selected = (selected - 1 + count) % count;
            } else if (key == 80) { // geser bwh
                selected = (selected + 1) % count;
            }
        } else if (ch == 13) {      
            break;
        }
        else if (ch == 113 || ch == 81){
            save();
            printf("Program berhasil dihentikan!\n");
            mainflag++;
            return;
        }
    }

    printf("%s\n", ctg[selected]);
    Sleep(250);
    pickkategori = selected;
    optmenu(selected);

}
//fungsi fungsi


int main(){
    load();
    while (mainflag == 0){
    mainmenu();
    }
    return 0;
}

//target
//main menu - done
//option menu - ok
//add - ok
//edit - done ga banh
//delete - all clear
//show all - done bang