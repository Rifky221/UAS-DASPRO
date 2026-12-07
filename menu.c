#include <stdio.h>

int main(){
   int pilihan;

do {
    printf("\n");
    printf("=====Selamat datang di laundry kami=====\n");
    printf("1. Lihat data\n");
    printf("2. Tambah data\n");
    printf("0. Keluar\n");
    printf("Pilih: ");
    scanf("%d", &pilihan);

    switch (pilihan) {
        case 1:
            printf("ini nanti baca data\n");
            break;
        case 2:
            printf("ini nanti tambah data\n");
            printf("nama: ");
            printf("paket: ");
            
            break;
        case 0:
            printf("Sampai jumpa\n");
            break;
        default:
            printf("Pilihan tidak valid\n");
    }
} while (pilihan != 0);

}