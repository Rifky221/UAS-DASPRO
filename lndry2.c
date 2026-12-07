#include <stdio.h>
#include <string.h>

//buat pesanan
struct cuci {
    char nama[20];
    float berat;
    float harga;

};

void printLaundry(struct cuci Laundry[], int size);

int main (){
    //interface
    printf("=====Selamat datang di laundry kami=====\n");
    printf("=====Silahkan masukan pesanan anda=====\n");
    printf("\n");
    printf("\n");


   struct cuci Laundry[3];

   for (int i = 0; i < 3; i++){
    printf("Pesanan ke-%d\n", i+1);
    printf("masukan nama cucian ke-%d\n", i+1);
    scanf("%s", Laundry[i].nama);
    printf("masukan berat cucian ke-%d\n", i+1);
    scanf("%f", &Laundry[i].berat);
    printf("masukan harga cucian ke-%d\n", i+1);
    scanf("%f", &Laundry[i].harga);
    printf("\n");
   }

    //menampilakn daftar pesanan
    printLaundry(Laundry, 3);
    

    FILE *f = fopen("tes.csv", "w");
      if (f == NULL) {
      printf("Gagal membuka file\n");
       return 1;
       }
       for (int i = 0; i < 3; i++) {
           fprintf(f, "%s,%.2f,%.2f\n", Laundry[i].nama, Laundry[i].berat, Laundry[i].harga);
       }
       fclose(f);

return 0;

}

void printLaundry(struct cuci Laundry[], int size) {
    printf("=====Daftar pesanan=====\n");
    for (int i = 0; i < size; i++) {
        printf("Pesanan ke-%d\n", i + 1);
        printf("Nama: %s\n", Laundry[i].nama);
        printf("Berat: %.2f kg\n", Laundry[i].berat);
        printf("Harga: Rp %.2f\n", Laundry[i].harga);
        printf("\n");
    }
}