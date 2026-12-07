#include <stdio.h>
#include <string.h>
#define MAX_MHS 100
#define NAMA_FILE "data_mahasiswa.csv"
#define BOBOT_TUGAS 0.30f
#define BOBOT_UTS 0.30f
#define BOBOT_UAS 0.40f
#define BATAS_LULUS 60.0f

typedef struct {
    char nim[15], nama[50];
    float tugas, uts, uas, nilaiAkhir;
    char grade;
} Mahasiswa;

/* ---- Utilitas input/output ---- */
void bersihkanBuffer(void) { int c; while ((c = getchar()) != '\n' && c != EOF) { } }

void jedaLayar(void) { printf("\nTekan Enter untuk kembali ke menu..."); bersihkanBuffer(); }

/* Teks tidak boleh kosong / berisi koma (koma = pemisah kolom CSV) */
void inputTeks(char *label, char *tujuan, int ukuran) {
    char *enter;
    int valid;
    do {
        printf("%s: ", label);
        if (fgets(tujuan, ukuran, stdin) == NULL) { tujuan[0] = '\0'; return; }
        if ((enter = strchr(tujuan, '\n')) != NULL) *enter = '\0'; else bersihkanBuffer();
        valid = strlen(tujuan) > 0 && strchr(tujuan, ',') == NULL;
        if (!valid) printf("    [!] Input tidak boleh kosong atau mengandung koma.\n");
    } while (!valid);
}

/* Ulangi sampai nilai 0 - 100 */
float inputNilai(char *label) {
    float nilai;
    int ok;
    do {
        printf("%s (0-100): ", label);
        ok = scanf("%f", &nilai) == 1 && nilai >= 0 && nilai <= 100;
        bersihkanBuffer();
        if (!ok) printf("    [!] Nilai harus berupa angka 0 - 100.\n");
    } while (!ok);
    return nilai;
}

void cetakGaris(void) { printf("----------------------------------------------------------------------------------------------\n"); }

void cetakHeaderTabel(void) {
    cetakGaris();
    printf("| %-3s | %-12s | %-25s | %6s | %6s | %6s | %6s | %-5s |\n",
           "No", "NIM", "Nama", "Tugas", "UTS", "UAS", "Akhir", "Grade");
    cetakGaris();
}

void cetakBarisTabel(int no, Mahasiswa *m) {
    printf("| %-3d | %-12s | %-25.25s | %6.2f | %6.2f | %6.2f | %6.2f |   %c   |\n",
           no, m->nim, m->nama, m->tugas, m->uts, m->uas, m->nilaiAkhir, m->grade);
}

/* ---- Perhitungan ---- */
float hitungNilaiAkhir(float tugas, float uts, float uas) {
    return tugas * BOBOT_TUGAS + uts * BOBOT_UTS + uas * BOBOT_UAS;
}

char tentukanGrade(float n) {
    return n >= 80 ? 'A' : n >= 70 ? 'B' : n >= 60 ? 'C' : n >= 50 ? 'D' : 'E';
}

/* REKURSIF: jumlah nilai akhir n mahasiswa pertama (basis: n == 0 -> 0) */
float hitungTotalNilai(Mahasiswa *data, int n) {
    return n == 0 ? 0 : data[n - 1].nilaiAkhir + hitungTotalNilai(data, n - 1);
}

/* ---- File CSV: NIM,Nama,Tugas,UTS,UAS,NilaiAkhir,Grade ---- */
void muatData(Mahasiswa *data, int *jumlah) {
    FILE *fp = fopen(NAMA_FILE, "r");
    char judul[200];
    Mahasiswa m;
    *jumlah = 0;
    if (fp == NULL) {
        printf("[i] File %s belum ada. File baru akan dibuat saat data disimpan.\n", NAMA_FILE);
        return;
    }
    if (fgets(judul, sizeof(judul), fp) == NULL) { fclose(fp); return; }
    while (*jumlah < MAX_MHS &&
           fscanf(fp, " %14[^,],%49[^,],%f,%f,%f,%f,%c", m.nim, m.nama, &m.tugas,
                  &m.uts, &m.uas, &m.nilaiAkhir, &m.grade) == 7)
        data[(*jumlah)++] = m;
    fclose(fp);
    printf("[i] %d data berhasil dimuat dari %s\n", *jumlah, NAMA_FILE);
}

void simpanData(Mahasiswa *data, int jumlah) {
    FILE *fp = fopen(NAMA_FILE, "w");
    int i;
    if (fp == NULL) { printf("[!] Gagal membuka file %s untuk menyimpan data.\n", NAMA_FILE); return; }
    fprintf(fp, "NIM,Nama,Tugas,UTS,UAS,NilaiAkhir,Grade\n");
    for (i = 0; i < jumlah; i++)
        fprintf(fp, "%s,%s,%.2f,%.2f,%.2f,%.2f,%c\n", data[i].nim, data[i].nama,
                data[i].tugas, data[i].uts, data[i].uas, data[i].nilaiAkhir, data[i].grade);
    fclose(fp);
}

/* ---- Sorting & searching ---- */
void tukarData(Mahasiswa *a, Mahasiswa *b) { Mahasiswa temp = *a; *a = *b; *b = temp; }

/* BUBBLE SORT: nilai akhir terbesar -> terkecil */
void bubbleSortNilai(Mahasiswa *data, int jumlah) {
    int i, j;
    for (i = 0; i < jumlah - 1; i++)
        for (j = 0; j < jumlah - 1 - i; j++)
            if (data[j].nilaiAkhir < data[j + 1].nilaiAkhir) tukarData(&data[j], &data[j + 1]);
}

/* LINEAR SEARCH: indeks jika ketemu, -1 jika tidak ada */
int cariIndexNIM(Mahasiswa *data, int jumlah, char *nim) {
    int i;
    for (i = 0; i < jumlah; i++)
        if (strcmp(data[i].nim, nim) == 0) return i;
    return -1;
}

/* ---- Fitur menu ---- */
void tampilkanMenu(int jumlah) {
    printf("\n==========================================\n"
           "     SISTEM MANAJEMEN NILAI MAHASISWA\n"
           "==========================================\n"
           " Jumlah data tersimpan: %d\n"
           "------------------------------------------\n"
           " 1. Tambah Data Mahasiswa\n 2. Tampilkan Semua Data\n"
           " 3. Edit Nilai Mahasiswa\n 4. Hapus Data Mahasiswa\n"
           " 5. Ranking Nilai (Sorting)\n 6. Cari Mahasiswa (Searching)\n"
           " 7. Statistik Kelas\n 0. Simpan & Keluar\n"
           "==========================================\n", jumlah);
}

/* Baca 3 nilai lalu hitung nilai akhir & grade (dipakai Tambah dan Edit) */
void inputSemuaNilai(Mahasiswa *m) {
    m->tugas = inputNilai("Nilai Tugas");
    m->uts   = inputNilai("Nilai UTS  ");
    m->uas   = inputNilai("Nilai UAS  ");
    m->nilaiAkhir = hitungNilaiAkhir(m->tugas, m->uts, m->uas);
    m->grade      = tentukanGrade(m->nilaiAkhir);
}

/* Menu 1: tambah data baru, langsung disimpan */
void tambahData(Mahasiswa *data, int *jumlah) {
    Mahasiswa baru;
    printf("\n=== TAMBAH DATA MAHASISWA ===\n");
    if (*jumlah >= MAX_MHS) { printf("[!] Kapasitas penuh (maksimal %d data).\n", MAX_MHS); return; }
    inputTeks("NIM        ", baru.nim, sizeof(baru.nim));
    if (cariIndexNIM(data, *jumlah, baru.nim) != -1) { printf("[!] NIM %s sudah terdaftar.\n", baru.nim); return; }
    inputTeks("Nama       ", baru.nama, sizeof(baru.nama));
    inputSemuaNilai(&baru);
    data[(*jumlah)++] = baru;
    simpanData(data, *jumlah);
    printf("\n[v] Data berhasil ditambahkan dan disimpan.\n");
    printf("    Nilai akhir: %.2f (Grade %c)\n", baru.nilaiAkhir, baru.grade);
}

/* Menu 2: tampilkan semua data */
void tampilkanData(Mahasiswa *data, int jumlah) {
    int i;
    printf("\n=== DAFTAR NILAI MAHASISWA ===\n");
    if (jumlah == 0) { printf("Belum ada data.\n"); return; }
    cetakHeaderTabel();
    for (i = 0; i < jumlah; i++) cetakBarisTabel(i + 1, &data[i]);
    cetakGaris();
}

/* Menu 3: Edit Nilai Mahasiswa */
void editNilai(Mahasiswa *data, int jumlah) {
    char nim[15];
    int idx;

    printf("\n=== EDIT NILAI MAHASISWA ===\n");
    
    /* 1. Cek apakah ada data di dalam array */
    if (jumlah == 0) {
        printf("Belum ada data untuk diedit.\n");
        return;
    }

    /* 2. Minta input NIM yang ingin diubah nilainya */
    inputTeks("Masukkan NIM yang akan diedit", nim, sizeof(nim));
    
    /* 3. Cari indeks mahasiswa berdasarkan NIM */
    idx = cariIndexNIM(data, jumlah, nim);
    if (idx == -1) {
        printf("[!] NIM %s tidak ditemukan.\n", nim);
        return;
    }

    /* 4. Tampilkan konfirmasi data yang ditemukan */
    printf("\nData ditemukan: %s - %s\n", data[idx].nim, data[idx].nama);
    printf("--- Masukkan Nilai Baru ---\n");
    
    /* 5. Input nilai baru (Tugas, UTS, UAS) sekaligus hitung ulang Nilai Akhir & Grade */
    inputSemuaNilai(&data[idx]);

    /* 6. Simpan perubahan ke file CSV */
    simpanData(data, jumlah);
    
    printf("\n[v] Data nilai berhasil diperbarui dan disimpan ke file.\n");
}

void hapusData(Mahasiswa *data, int *jumlah) {
    char nim[15];
    int idx, i;

    printf("\n=== HAPUS DATA MAHASISWA ===\n");
    if (*jumlah == 0) {
        printf("Belum ada data untuk dihapus.\n"); 
        return;
    } /* cek apakah array kosong*/

    inputTeks("Masukkan NIM yang akan dihapus", nim, sizeof(nim)); /* input nim yang ingin dihapus*/

    idx = cariIndexNIM(data, *jumlah, nim); /* cari indeks nim */

    if (idx == -1) {
        printf("[!] NIM %s tidak ditemukan.\n", nim);
        return;
    } /* cek jika nim tidak ditemukan */

    for (i = idx; i < *jumlah - 1; i++) {
        data[i] = data[i + 1];
    } /* pergeseran data/array shifthing */

    (*jumlah)--; /* mengurangi jumlah data */

    simpanData(data, *jumlah); /* simpan perubahan kedalam file CSV */

    printf("\n[v] Data berhasil dihapus dan perubahan disimpan.\n");
}

/* Menu 5: Ranking nilai akhir (besar -> kecil) memakai Bubble Sort */
void rankingNilai(Mahasiswa *data, int jumlah) {
    Mahasiswa salinan[MAX_MHS];
    int i;

    printf("\n=== RANKING NILAI MAHASISWA ===\n");
    if (jumlah == 0) {
        printf("Belum ada data untuk diranking.\n");
        return;
    }

    /* salin data agar urutan asli di array utama tidak berubah */
    for (i = 0; i < jumlah; i++) salinan[i] = data[i];

    bubbleSortNilai(salinan, jumlah);

    cetakHeaderTabel();
    for (i = 0; i < jumlah; i++) cetakBarisTabel(i + 1, &salinan[i]);
    cetakGaris();
}

/* Menu 6: Cari Mahasiswa berdasarkan NIM (LINEAR SEARCH lewat cariIndexNIM) */
void cariMahasiswa(Mahasiswa *data, int jumlah) {
    char nim[15];
    int idx;

    printf("\n=== CARI MAHASISWA ===\n");
    if (jumlah == 0) {
        printf("Belum ada data untuk dicari.\n");
        return;
    }

    inputTeks("Masukkan NIM yang dicari", nim, sizeof(nim));

    idx = cariIndexNIM(data, jumlah, nim);
    if (idx == -1) {
        printf("[!] NIM %s tidak ditemukan.\n", nim);
        return;
    }

    printf("\n[v] Data ditemukan:\n");
    cetakHeaderTabel();
    cetakBarisTabel(idx + 1, &data[idx]);
    cetakGaris();
    printf("Status: %s\n", data[idx].nilaiAkhir >= BATAS_LULUS ? "LULUS" : "TIDAK LULUS");
}

/* Menu 7: Statistik Kelas */
void statistikKelas(Mahasiswa *data, int jumlah) {
    Mahasiswa salinan[MAX_MHS];
    Mahasiswa *p, *tertinggi, *terendah;      
    int hitungGrade[5] = {0, 0, 0, 0, 0};     
    int lulus = 0, i, j;
    float total, rata, median;

    printf("\n=== STATISTIK KELAS ===\n");
    if (jumlah == 0) {
        printf("Belum ada data untuk dihitung.\n");
        return;
    }

    /* total nilai akhir */
    total = hitungTotalNilai(data, jumlah);
    rata  = total / jumlah;

    /* cari tertinggi, terendah, hitung grade & kelulusan */
    tertinggi = terendah = &data[0];
    for (p = data; p < data + jumlah; p++) {
        if (p->nilaiAkhir > tertinggi->nilaiAkhir) tertinggi = p;
        if (p->nilaiAkhir < terendah->nilaiAkhir)  terendah  = p;
        if (p->nilaiAkhir >= BATAS_LULUS) lulus++;
        hitungGrade[p->grade - 'A']++;
    }

    /* mengurutkan salinan */
    for (i = 0; i < jumlah; i++) salinan[i] = data[i];
    bubbleSortNilai(salinan, jumlah);
    median = (jumlah % 2 == 1)
           ? salinan[jumlah / 2].nilaiAkhir
           : (salinan[jumlah / 2 - 1].nilaiAkhir + salinan[jumlah / 2].nilaiAkhir) / 2;

    printf("Jumlah mahasiswa   : %d\n", jumlah);
    printf("Rata-rata kelas    : %.2f\n", rata);
    printf("Median             : %.2f\n", median);
    printf("Nilai tertinggi    : %.2f (%s - %s)\n", tertinggi->nilaiAkhir, tertinggi->nim, tertinggi->nama);
    printf("Nilai terendah     : %.2f (%s - %s)\n", terendah->nilaiAkhir, terendah->nim, terendah->nama);
    printf("Lulus              : %d mahasiswa (%.1f%%)\n", lulus, lulus * 100.0f / jumlah);
    printf("Tidak lulus        : %d mahasiswa (%.1f%%)\n", jumlah - lulus, (jumlah - lulus) * 100.0f / jumlah);

    printf("\nDistribusi Grade:\n");
    for (i = 0; i < 5; i++) {
        printf("  Grade %c : %2d  ", 'A' + i, hitungGrade[i]);
        for (j = 0; j < hitungGrade[i]; j++) printf("*");
        printf("\n");
    }
}

/* ini buat klo mau nyobain biar output nya keluar gausah diapus gapapa */
/* abis nambahin ntar langsung tambahin ke bawah sini yaw */
int main(void) {
    Mahasiswa data[MAX_MHS];
    int jumlah = 0;
    int pilihan;

    /* muat data lama dari file CSV supaya tidak tertimpa saat disimpan */
    muatData(data, &jumlah);

    do {
        printf("\n==========================================\n");
        printf("     SISTEM MANAJEMEN NILAI MAHASISWA\n");
        printf("==========================================\n");
        printf(" Jumlah data tersimpan: %d\n", jumlah);
        printf("------------------------------------------\n");
        printf(" 1. Tambah Data Mahasiswa\n");
        printf(" 2. Tampilkan Semua Data\n");
        printf(" 3. Edit nilai mahasiswa\n");
        printf(" 4. Hapus Data\n");
        printf(" 5. Ranking Nilai (Sorting)\n");
        printf(" 6. Cari Mahasiswa (Searching)\n");
        printf(" 7. Statistik Kelas\n");
        printf(" 0. Simpan & Keluar\n");
        printf("==========================================\n");
        printf("Pilihan Anda: ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            printf("[!] Input harus angka.\n");
            jedaLayar();
            pilihan = -1; /* supaya pilihan tidak berisi nilai lama/acak saat continue */
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tambahData(data, &jumlah);
                jedaLayar();
                break;
            case 2:
                tampilkanData(data, jumlah);
                jedaLayar();
                break;
            case 3: 
                editNilai(data, jumlah);
                jedaLayar();
                break;
            case 4: 
                hapusData(data, &jumlah);
                jedaLayar();
                break;
            case 5:
                rankingNilai(data, jumlah);
                jedaLayar();
                break;
            case 6:
                cariMahasiswa(data, jumlah);
                jedaLayar();
                break;
            case 7:
                statistikKelas(data, jumlah);
                jedaLayar();
                break;
            case 0:
                simpanData(data, jumlah);
                printf("\nData disimpan. Keluar dari program...\n");
                break;
            default:
                printf("[!] Pilihan tidak valid.\n");
                jedaLayar();
                break;
        }
    } while (pilihan != 0);

    return 0;
} /* nambahin nya jangan dibawah coding an yg ini yak */
