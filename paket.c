#include <stdio.h>


int main(){
   int paket;

printf("paket1 ketik 1 = sertika doang\n");
printf("paket2 ketik 2 = sertika + cuci\n");
printf("paket3 ketik 3 = sertika + cuci + lipat\n");

printf("Masukkan pilihan: ");
scanf("%d", &paket);

switch (paket) {
    case 1:
        printf("kamu memilih paket 1 setrika \n");
        break;
    case 2:
        printf("kamu memilih paket 2 setrika + cuci \n");
        break;
    case 3:
        printf("kamu memilih paket 3 setrika + cuci + lipat \n");
        break;
    default:
        printf("Pilihan tidak valid\n");
}
}