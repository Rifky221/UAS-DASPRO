#include <stdio.h>
#include <string.h>

#define MAX_MEMBER 100
#define MAX_TRX 500
#define FILE_MEMBER "member.csv"
#define FILE_TRX "transaksi.csv"
#define NONMEMBER "P000" /* ID khusus semua pelanggan non-member */
#define DISKON 0.10f     /* diskon untuk member */

/* member.csv    : IDPlg,Nama,NoHP                                  */
/* transaksi.csv : IDTrx,IDPlg,NamaPlg,Layanan,Berat,Total,Status   */
typedef struct
{
    char idPlg[12], nama[40], hp[16];
} Member;
typedef struct
{
    char idTrx[12], idPlg[12], namaPlg[40], layanan[20];
    float berat;
    int total, status; /* status: 0 = Diproses, 1 = Selesai, 2 = Diambil */
} Transaksi;

const char *NAMA_LAYANAN[4] = {"Cuci Kering", "Cuci Setrika", "Setrika Saja", "Express"};
const int HARGA_LAYANAN[4] = {5000, 7000, 4000, 10000};
const char *NAMA_STATUS[3] = {"Diproses", "Selesai", "Diambil"};

/* Meminta angka sampai benar: harus angka, dalam rentang min-max, dan bulat jika bulat = 1 */
double inputAngka(const char *label, double min, double max, int bulat)
{
    double nilai;
    int hasilBaca, c;
    while (1)
    {
        printf("%s (%g-%g): ", label, min, max);
        hasilBaca = scanf("%lf", &nilai);
        if (hasilBaca == EOF)
            return min; /* input sudah habis */
        c = getchar();
        if (hasilBaca == 1 && c != '\n')
            hasilBaca = 0; /* ada huruf setelah angka, mis. "3x" */
        while (c != '\n' && c != EOF)
            c = getchar(); /* buang sisa baris */
        if (hasilBaca != 1)
            printf("    [!] Harus berupa angka.\n");
        else if (!(nilai >= min && nilai <= max))
            printf("    [!] Harus antara %g - %g.\n", min, max);
        else if (bulat == 1 && nilai != (int)nilai)
            printf("    [!] Harus bilangan bulat.\n");
        else
            return nilai;
    }
}

/* Meminta teks sampai benar (tidak kosong, tanpa koma, muat di ukuran). hurufBesar = 1 -> jadi kapital */
void inputTeks(const char *label, char *tujuan, int ukuran, int hurufBesar)
{
    char buf[100], *enter;
    int i, c, terlaluPanjang, valid = 0;
    while (valid == 0)
    {
        printf("%s: ", label);
        if (fgets(buf, sizeof(buf), stdin) == NULL)
        {
            tujuan[0] = '\0';
            return;
        }
        enter = strchr(buf, '\n');
        terlaluPanjang = (enter == NULL); /* tidak ada enter = baris lebih panjang dari buffer */
        if (enter != NULL)
            *enter = '\0';
        else
        {
            c = getchar();
            while (c != '\n' && c != EOF)
                c = getchar();
        }
        if (buf[0] == '\0')
            printf("    [!] Input tidak boleh kosong.\n");
        else if (strchr(buf, ',') != NULL)
            printf("    [!] Input tidak boleh mengandung koma.\n");
        else if (terlaluPanjang == 1 || (int)strlen(buf) >= ukuran)
            printf("    [!] Maksimal %d karakter.\n", ukuran - 1);
        else
            valid = 1;
    }
    strcpy(tujuan, buf);
    if (hurufBesar == 1)
        for (i = 0; tujuan[i] != '\0'; i++)
            if (tujuan[i] >= 'a' && tujuan[i] <= 'z')
                tujuan[i] = (char)(tujuan[i] - 32); /* huruf kecil -> kapital (selisih ASCII = 32) */
}

/* Mengembalikan 1 jika member, 0 jika non-member (ID = P000) */
int adalahMember(const char *idPlg)
{
    if (idPlg == NULL || strcmp(idPlg, NONMEMBER) == 0)
        return 0;
    return 1;
}
/* Total bayar = berat x harga per kg. Member mendapat diskon */
int hitungTotal(float berat, int hargaPerKg, const char *idPlg)
{
    float total = berat * (float)hargaPerKg;
    if (adalahMember(idPlg) == 1)
        total = total * (1.0f - DISKON);
    return (int)(total + 0.5f);
}
/* Rekap: jumlah total transaksi untuk status tertentu (status -1 = semua status) */
long totalPendapatan(const Transaksi data[], int n, int status)
{
    long jumlah = 0;
    int i;
    if (data == NULL)
        return 0;
    for (i = 0; i < n; i++)
        if (status == -1 || data[i].status == status)
            jumlah = jumlah + data[i].total;
    return jumlah;
}

/* jenis 1 = baca member, jenis 2 = baca transaksi. Return jumlah data terbaca, atau -1 jika file tidak bisa dibuka */
int bacaData(const char *namaFile, int jenis, Member mem[], int nMem, Transaksi trx[])
{
    FILE *fp;
    char baris[256];
    const char *alasan;
    int noBaris = 0, n = 0, maks = MAX_TRX, pos, j, ada;
    Member m;
    Transaksi t;
    if (namaFile == NULL || mem == NULL || trx == NULL)
        return -1;
    fp = fopen(namaFile, "r");
    if (fp == NULL)
        return -1;
    if (jenis == 1)
        maks = MAX_MEMBER;
    while (fgets(baris, sizeof(baris), fp) != NULL)
    {
        noBaris++;
        for (j = 0; baris[j] != '\0'; j++) /* buang enter di akhir baris */
            if (baris[j] == '\n' || baris[j] == '\r')
                baris[j] = '\0';
        if (noBaris == 1 || baris[0] == '\0')
            continue;  /* lewati judul kolom & baris kosong */
        alasan = NULL; /* alasan baris dilewati (NULL = baris baik) */
        if (jenis == 1)
        {
            if (sscanf(baris, "%11[^,],%39[^,],%15[^\n]", m.idPlg, m.nama, m.hp) != 3)
                alasan = "format salah";
            for (j = 0; alasan == NULL && j < n; j++)
                if (strcmp(mem[j].idPlg, m.idPlg) == 0)
                    alasan = "ID duplikat";
        }
        else
        {
            pos = 0;
            if (sscanf(baris, "%11[^,],%11[^,],%39[^,],%19[^,],%f,%d,%d%n", t.idTrx, t.idPlg, t.namaPlg,
                       t.layanan, &t.berat, &t.total, &t.status, &pos) != 7 ||
                baris[pos] != '\0' || t.berat <= 0 || t.total < 0 || t.status < 0 || t.status > 2)
                alasan = "kolom atau nilai tidak valid";
            else
            {
                ada = 0;
                for (j = 0; j < nMem; j++)
                    if (strcmp(mem[j].idPlg, t.idPlg) == 0)
                        ada = 1;
                if (ada == 0)
                    alasan = "ID pelanggan tidak ada di data member";
                for (j = 0; alasan == NULL && j < n; j++)
                    if (strcmp(trx[j].idTrx, t.idTrx) == 0)
                        alasan = "ID transaksi duplikat";
            }
        }
        if (alasan != NULL)
        {
            printf("    [!] %s baris %d dilewati: %s.\n", namaFile, noBaris, alasan);
            continue;
        }
        if (n >= maks)
        {
            printf("    [!] Kapasitas penuh, sisa baris diabaikan.\n");
            break;
        }
        if (jenis == 1)
            mem[n] = m;
        else
            trx[n] = t;
        n++;
    }
    fclose(fp);
    if (noBaris == 0)
        printf("    [i] File %s kosong.\n", namaFile);
    else if (n == 0)
        printf("    [i] File %s belum berisi data.\n", namaFile);
    return n;
}
/* jenis 1 = simpan member, jenis 2 = simpan transaksi. Return jumlah data tersimpan, atau -1 jika gagal */
int simpanData(const char *namaFile, int jenis, const Member mem[], int nMem, const Transaksi trx[], int nTrx)
{
    FILE *fp;
    int i;
    if (namaFile == NULL || mem == NULL || trx == NULL)
        return -1;
    fp = fopen(namaFile, "w");
    if (fp == NULL)
        return -1;
    if (jenis == 1)
    {
        fprintf(fp, "IDPlg,Nama,NoHP\n");
        for (i = 0; i < nMem; i++)
            fprintf(fp, "%s,%s,%s\n", mem[i].idPlg, mem[i].nama, mem[i].hp);
        fclose(fp);
        return nMem;
    }
    fprintf(fp, "IDTrx,IDPlg,NamaPlg,Layanan,Berat,Total,Status\n");
    for (i = 0; i < nTrx; i++)
        fprintf(fp, "%s,%s,%s,%s,%.1f,%d,%d\n", trx[i].idTrx, trx[i].idPlg, trx[i].namaPlg,
                trx[i].layanan, (double)trx[i].berat, trx[i].total, trx[i].status);
    fclose(fp);
    return nTrx;
}
/* jenis 1 = tampilkan member, jenis 2 = tampilkan transaksi. Data hanya dibaca, maka memakai const */
void tampilData(const Member mem[], int nMem, const Transaksi trx[], int nTrx, int jenis)
{
    int i;
    if (mem == NULL || trx == NULL)
        return;
    if (jenis == 1)
    {
        printf("\n=== DATA MEMBER ===\n");
        if (nMem == 0)
            printf("Belum ada data.\n");
        else
        {
            printf("%-4s %-6s %-25s %s\n", "No", "ID", "Nama", "No HP");
            printf("------------------------------------------------------\n");
            for (i = 0; i < nMem; i++)
                printf("%-4d %-6s %-25.25s %s\n", i + 1, mem[i].idPlg, mem[i].nama, mem[i].hp);
        }
    }
    else
    {
        printf("\n=== DATA TRANSAKSI ===\n");
        if (nTrx == 0)
            printf("Belum ada data.\n");
        else
        {
            printf("%-4s %-6s %-6s %-18s %-13s %6s %9s  %s\n", "No", "IDTrx", "IDPlg", "Nama", "Layanan", "Berat", "Total", "Status");
            printf("-----------------------------------------------------------------------------------\n");
            for (i = 0; i < nTrx; i++)
                printf("%-4d %-6s %-6s %-18.18s %-13s %6.1f %9d  %s\n", i + 1, trx[i].idTrx, trx[i].idPlg,
                       trx[i].namaPlg, trx[i].layanan, (double)trx[i].berat, trx[i].total, NAMA_STATUS[trx[i].status]);
        }
    }
}

/* jenis 1 = tambah member, jenis 2 = tambah transaksi. ID otomatis (nomor terbesar + 1), langsung disimpan ke file */
void tambahData(Member mem[], int *nMem, Transaksi trx[], int *nTrx, int jenis)
{
    Member m;
    Transaksi t;
    int i, angka, nomor, subtotal, pilih, maks = 0, idx = -1;
    if (mem == NULL || nMem == NULL || trx == NULL || nTrx == NULL)
        return;
    if (jenis == 1)
    {
        printf("\n=== TAMBAH MEMBER ===\n");
        if (*nMem >= MAX_MEMBER)
        {
            printf("[!] Kapasitas penuh.\n");
            return;
        }
        for (i = 0; i < *nMem; i++) /* cari nomor ID terbesar, mis. P005 -> 5 */
            if (sscanf(mem[i].idPlg + 1, "%d", &angka) == 1 && angka > maks)
                maks = angka;
        nomor = maks + 1;
        if (nomor < 1 || nomor > 999)
        {
            printf("[!] Nomor ID member sudah habis.\n");
            return;
        }
        sprintf(m.idPlg, "P%03d", nomor);
        printf("ID Pelanggan otomatis: %s\n", m.idPlg);
        inputTeks("Nama", m.nama, sizeof(m.nama), 0);
        while (1) /* No HP: angka saja, minimal 8 digit */
        {
            inputTeks("No HP (angka saja, min. 8 digit)", m.hp, sizeof(m.hp), 0);
            if (m.hp[0] == '\0')
                return; /* input habis, batalkan penambahan */
            angka = 1;  /* 1 = semua karakter berupa angka */
            for (i = 0; m.hp[i] != '\0'; i++)
                if (m.hp[i] < '0' || m.hp[i] > '9')
                    angka = 0;
            if (strlen(m.hp) >= 8 && angka == 1)
                break;
            printf("    [!] No HP harus angka saja, minimal 8 digit.\n");
        }
        mem[*nMem] = m;
        (*nMem)++;
        if (simpanData(FILE_MEMBER, 1, mem, *nMem, trx, *nTrx) < 0)
            printf("[!] Gagal menyimpan ke file.\n");
        else
            printf("\n[v] Member %s ditambahkan dan disimpan.\n", m.idPlg);
    }
    else
    {
        printf("\n=== TAMBAH TRANSAKSI ===\n");
        if (*nTrx >= MAX_TRX)
        {
            printf("[!] Kapasitas penuh.\n");
            return;
        }
        for (i = 0; i < *nTrx; i++) /* cari nomor ID terbesar, mis. T012 -> 12 */
            if (sscanf(trx[i].idTrx + 1, "%d", &angka) == 1 && angka > maks)
                maks = angka;
        nomor = maks + 1;
        if (nomor < 1 || nomor > 999)
        {
            printf("[!] Nomor ID transaksi sudah habis.\n");
            return;
        }
        sprintf(t.idTrx, "T%03d", nomor);
        printf("ID Transaksi otomatis: %s\n", t.idTrx);
        inputTeks("ID Pelanggan (P000 = non-member)", t.idPlg, sizeof(t.idPlg), 1);
        for (i = 0; i < *nMem; i++) /* ID pelanggan harus sudah terdaftar */
            if (strcmp(mem[i].idPlg, t.idPlg) == 0)
                idx = i;
        if (idx == -1)
        {
            printf("[!] ID pelanggan %s belum terdaftar. Tambahkan dulu sebagai member.\n", t.idPlg);
            return;
        }
        if (adalahMember(t.idPlg) == 1)
        {
            strcpy(t.namaPlg, mem[idx].nama);
            printf(">> MEMBER: %s mendapat diskon %.0f%%\n", t.namaPlg, (double)(DISKON * 100));
        }
        else
        {
            inputTeks("Nama pelanggan non-member", t.namaPlg, sizeof(t.namaPlg), 0);
            printf(">> Non-member: tidak mendapat diskon.\n");
        }
        for (i = 0; i < 4; i++)
            printf("  %d. %-13s Rp%d/kg\n", i + 1, NAMA_LAYANAN[i], HARGA_LAYANAN[i]);
        pilih = (int)inputAngka("Pilih layanan", 1, 4, 1) - 1;
        strcpy(t.layanan, NAMA_LAYANAN[pilih]);
        t.berat = (float)inputAngka("Berat cucian (kg)", 0.1, 100, 0);
        t.total = hitungTotal(t.berat, HARGA_LAYANAN[pilih], t.idPlg);
        t.status = 0;
        subtotal = (int)(t.berat * (float)HARGA_LAYANAN[pilih] + 0.5f); /* harga sebelum diskon */
        printf("\n  Subtotal    : Rp%d\n", subtotal);
        if (adalahMember(t.idPlg) == 1)
            printf("  Diskon %.0f%%  : -Rp%d\n", (double)(DISKON * 100), subtotal - t.total);
        printf("  Total bayar : Rp%d\n", t.total);
        trx[*nTrx] = t;
        (*nTrx)++;
        if (simpanData(FILE_TRX, 2, mem, *nMem, trx, *nTrx) < 0)
            printf("[!] Gagal menyimpan ke file.\n");
        else
            printf("\n[v] Transaksi %s ditambahkan dan disimpan.\n", t.idTrx);
    }
}

/* Sequential Search berdasarkan ID transaksi. Return indeks, atau -1 jika tidak ada. Jumlah perbandingan lewat pointer */
int cariSequential(const Transaksi data[], int n, const char *kunci, int *jumlahBanding)
{
    int i;
    if (data == NULL || kunci == NULL || jumlahBanding == NULL)
        return -1;
    *jumlahBanding = 0;
    for (i = 0; i < n; i++)
    {
        (*jumlahBanding)++;
        if (strcmp(data[i].idTrx, kunci) == 0)
            return i;
    }
    return -1;
}
/* Binary Search berdasarkan ID transaksi. SYARAT: data sudah terurut menaik menurut ID */
int cariBinary(const Transaksi data[], int n, const char *kunci, int *jumlahBanding)
{
    int kiri = 0, kanan = n - 1, tengah, hasil;
    if (data == NULL || kunci == NULL || jumlahBanding == NULL)
        return -1;
    *jumlahBanding = 0;
    while (kiri <= kanan)
    {
        tengah = (kiri + kanan) / 2;
        hasil = strcmp(kunci, data[tengah].idTrx);
        (*jumlahBanding)++;
        if (hasil == 0)
            return tengah;
        if (hasil < 0)
            kanan = tengah - 1;
        else
            kiri = tengah + 1;
    }
    return -1;
}
void tukar(Transaksi *a, Transaksi *b)
{
    Transaksi temp;
    if (a == NULL || b == NULL)
        return;
    temp = *a;
    *a = *b;
    *b = temp;
}
/* kriteria 1 = ID transaksi (teks), 2 = total harga (angka). menaik 1 = naik, 0 = turun */
void urutkan(Transaksi data[], int n, int kriteria, int menaik)
{
    int i, j, selisih;
    if (data == NULL)
        return;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
        {
            if (kriteria == 1)
                selisih = strcmp(data[j].idTrx, data[j + 1].idTrx);
            else
                selisih = data[j].total - data[j + 1].total;
            if ((menaik == 1 && selisih > 0) || (menaik == 0 && selisih < 0))
                tukar(&data[j], &data[j + 1]);
        }
}

/* Menu cari: ID transaksi (Sequential/Binary), ID pelanggan, nama pelanggan, atau member */
void cariData(const Member mem[], int nMem, Transaksi trx[], int nTrx)
{
    Transaksi hasilT[MAX_TRX]; /* penampung transaksi yang cocok */
    Member hasilM[MAX_MEMBER]; /* penampung member yang cocok */
    char kunci[40], kecil[40], besar[40], tmp[40];
    const char *id, *nama;
    int pilih, metode, idx, banding, i, j, cocok, jumlahData, k = 0;
    if (mem == NULL || trx == NULL)
        return;
    printf(" 1. Transaksi berdasarkan ID Transaksi\n 2. Transaksi berdasarkan ID Pelanggan\n 3. Transaksi berdasarkan Nama Pelanggan\n 4. Member (ID atau nama)\n");
    pilih = (int)inputAngka("Pilih", 1, 4, 1);
    if (pilih == 1)
    {
        if (nTrx == 0)
        {
            printf("Belum ada data.\n");
            return;
        }
        metode = (int)inputAngka("Metode: 1=Sequential, 2=Binary", 1, 2, 1);
        inputTeks("ID Transaksi", kunci, sizeof(kunci), 1);
        if (metode == 2)
        {
            urutkan(trx, nTrx, 1, 1); /* Binary Search wajib data terurut */
            printf("[i] Data diurutkan menaik berdasarkan ID transaksi dulu.\n");
            idx = cariBinary(trx, nTrx, kunci, &banding);
        }
        else
            idx = cariSequential(trx, nTrx, kunci, &banding);
        if (idx == -1)
            printf("[!] %s tidak ditemukan. Jumlah perbandingan: %d\n", kunci, banding);
        else
        {
            printf("[v] Ditemukan. Jumlah perbandingan: %d\n", banding);
            tampilData(mem, nMem, &trx[idx], 1, 2);
        }
        return;
    }
    inputTeks("Kata kunci", kunci, sizeof(kunci), 0);
    for (i = 0; i <= (int)strlen(kunci); i++) /* salinan kata kunci: huruf kecil & huruf besar */
    {
        kecil[i] = kunci[i];
        besar[i] = kunci[i];
        if (kunci[i] >= 'A' && kunci[i] <= 'Z')
            kecil[i] = (char)(kunci[i] + 32);
        if (kunci[i] >= 'a' && kunci[i] <= 'z')
            besar[i] = (char)(kunci[i] - 32);
    }
    jumlahData = nTrx; /* pilih 4 memeriksa data member, pilih 2 dan 3 memeriksa data transaksi */
    if (pilih == 4)
        jumlahData = nMem;
    for (i = 0; i < jumlahData; i++)
    {
        id = trx[i].idPlg;
        nama = trx[i].namaPlg;
        if (pilih == 4)
        {
            id = mem[i].idPlg;
            nama = mem[i].nama;
        }
        for (j = 0; nama[j] != '\0'; j++) /* ubah nama ke huruf kecil */
        {
            tmp[j] = nama[j];
            if (tmp[j] >= 'A' && tmp[j] <= 'Z')
                tmp[j] = (char)(tmp[j] + 32);
        }
        tmp[j] = '\0';
        cocok = (strcmp(id, besar) == 0); /* ID persis sama */
        if (pilih == 3)
            cocok = 0; /* pilih 3: hanya dilihat dari nama */
        if (pilih != 2 && strstr(tmp, kecil) != NULL)
            cocok = 1; /* pilih 3 dan 4: nama mengandung kata kunci */
        if (cocok == 1)
        {
            if (pilih == 4)
                hasilM[k] = mem[i];
            else
                hasilT[k] = trx[i];
            k++;
        }
    }
    if (k == 0 && pilih == 4)
        printf("[!] Member '%s' tidak ditemukan.\n", kunci);
    else if (k == 0)
        printf("[!] Transaksi tidak ditemukan. Jumlah perbandingan: %d\n", nTrx);
    else if (pilih == 4)
        tampilData(hasilM, k, trx, 0, 1);
    else
    {
        tampilData(mem, nMem, hasilT, k, 2);
        printf("Ditemukan %d transaksi. Jumlah perbandingan: %d\n", k, nTrx);
    }
}

void fiturKhusus(const Member mem[], int nMem, Transaksi trx[], int nTrx)
{
    char id[12];
    int pilih, i, j, jml, baru, banding, idx, top = -1, jmlStatus[3] = {0, 0, 0};
    long belanja, belanjaTop = -1, belanjaNon = 0;
    if (mem == NULL || trx == NULL)
        return;
    printf(" 1. Ubah status laundry\n 2. Rekap transaksi\n 3. Rekap member\n");
    pilih = (int)inputAngka("Pilih", 1, 3, 1);
    if (nTrx == 0 && pilih != 3)
    {
        printf("Belum ada transaksi.\n");
        return;
    }
    if (pilih == 1)
    {
        inputTeks("ID Transaksi", id, sizeof(id), 1);
        idx = cariSequential(trx, nTrx, id, &banding);
        if (idx == -1)
        {
            printf("[!] Transaksi %s tidak ditemukan.\n", id);
            return;
        }
        printf("%s - %s (%s). Status sekarang: %s\n", trx[idx].idTrx, trx[idx].namaPlg, trx[idx].layanan, NAMA_STATUS[trx[idx].status]);
        if (trx[idx].status == 2)
        {
            printf("[i] Sudah diambil, status tidak dapat diubah lagi.\n");
            return;
        }
        printf(" 1. Diproses\n 2. Selesai\n 3. Diambil\n");
        baru = (int)inputAngka("Status baru", 1, 3, 1) - 1;
        if (baru <= trx[idx].status)
        {
            printf("[!] Status hanya boleh maju.\n");
            return;
        }
        trx[idx].status = baru;
        if (simpanData(FILE_TRX, 2, mem, nMem, trx, nTrx) < 0)
            printf("[!] Gagal menyimpan ke file.\n");
        else
            printf("[v] Status %s menjadi %s dan disimpan.\n", id, NAMA_STATUS[baru]);
    }
    else if (pilih == 2)
    {
        for (i = 0; i < nTrx; i++)
        {
            jmlStatus[trx[i].status]++;
            if (top == -1 || trx[i].total > trx[top].total)
                top = i;
        }
        printf("\n----- REKAP TRANSAKSI -----\n");
        printf("Jumlah transaksi      : %d (Diproses %d, Selesai %d, Diambil %d)\n", nTrx, jmlStatus[0], jmlStatus[1], jmlStatus[2]);
        printf("Pendapatan (diambil)  : Rp%ld\nBelum diambil         : Rp%ld\n", totalPendapatan(trx, nTrx, 2), totalPendapatan(trx, nTrx, 0) + totalPendapatan(trx, nTrx, 1));
        printf("Total semua transaksi : Rp%ld\nRata-rata/transaksi   : Rp%ld\n", totalPendapatan(trx, nTrx, -1), totalPendapatan(trx, nTrx, -1) / nTrx);
        printf("Transaksi tertinggi   : %s - %s (Rp%d)\n", trx[top].idTrx, trx[top].namaPlg, trx[top].total);
    }
    else
    {
        printf("\n----- REKAP MEMBER -----\n%-6s %-25s %9s %13s\n", "ID", "Nama", "Transaksi", "Total Belanja");
        for (i = 0; i < nMem; i++)
        {
            if (adalahMember(mem[i].idPlg) == 0)
                continue; /* lewati P000 */
            jml = 0;
            belanja = 0;
            for (j = 0; j < nTrx; j++)
                if (strcmp(trx[j].idPlg, mem[i].idPlg) == 0)
                {
                    jml++;
                    belanja = belanja + trx[j].total;
                }
            printf("%-6s %-25.25s %9d %13ld\n", mem[i].idPlg, mem[i].nama, jml, belanja);
            if (belanja > belanjaTop)
            {
                belanjaTop = belanja;
                top = i;
            }
        }
        jml = 0;
        for (j = 0; j < nTrx; j++)
            if (adalahMember(trx[j].idPlg) == 0)
            {
                jml++;
                belanjaNon = belanjaNon + trx[j].total;
            }
        if (top != -1)
            printf("Member belanja tertinggi: %s (Rp%ld)\n", mem[top].nama, belanjaTop);
        printf("Non-member              : %d transaksi, total Rp%ld\n", jml, belanjaNon);
    }
}

int main(void)
{
    Member mem[MAX_MEMBER];
    Transaksi trx[MAX_TRX];
    int nMem = 0, nTrx = 0, i, c, ada, pilihan, jenis, kriteria, menaik;
    nMem = bacaData(FILE_MEMBER, 1, mem, 0, trx);
    if (nMem < 0)
    {
        printf("[!] File %s tidak ditemukan.\n", FILE_MEMBER);
        if ((int)inputAngka("Buat file baru? 1=ya, 0=tidak", 0, 1, 1) == 1)
            simpanData(FILE_MEMBER, 1, mem, 0, trx, 0);
        nMem = 0;
    }
    ada = 0; /* pastikan ID P000 (non-member) ada di data member */
    for (i = 0; i < nMem; i++)
        if (adalahMember(mem[i].idPlg) == 0)
            ada = 1;
    if (ada == 0 && nMem < MAX_MEMBER)
    {
        strcpy(mem[nMem].idPlg, NONMEMBER);
        strcpy(mem[nMem].nama, "Non-Member");
        strcpy(mem[nMem].hp, "-");
        nMem++;
    }
    nTrx = bacaData(FILE_TRX, 2, mem, nMem, trx);
    if (nTrx < 0)
    {
        printf("[!] File %s tidak ditemukan.\n", FILE_TRX);
        if ((int)inputAngka("Buat file baru? 1=ya, 0=tidak", 0, 1, 1) == 1)
            simpanData(FILE_TRX, 2, mem, nMem, trx, 0);
        nTrx = 0;
    }
    printf("[i] Data dimuat: %d member, %d transaksi.\n", nMem, nTrx);
    do
    {
        printf("\n==========================================\n      SISTEM MANAJEMEN & KASIR LAUNDRY\n==========================================\n Member: %d | Transaksi: %d\n", nMem, nTrx);
        printf("------------------------------------------\n 1. Tampilkan Data\n 2. Tambah Data\n 3. Cari Data\n 4. Urutkan Transaksi\n 5. Fitur Laundry (status & rekap)\n 6. Simpan Data\n 0. Keluar\n");
        printf("==========================================\n");
        pilihan = (int)inputAngka("Pilihan Anda", 0, 6, 1);
        switch (pilihan)
        {
        case 1:
        case 2:
            printf(" 1. Member\n 2. Transaksi\n");
            jenis = (int)inputAngka("Pilih", 1, 2, 1);
            if (pilihan == 1)
                tampilData(mem, nMem, trx, nTrx, jenis);
            else
                tambahData(mem, &nMem, trx, &nTrx, jenis);
            break;
        case 3:
            cariData(mem, nMem, trx, nTrx);
            break;
        case 4:
            printf(" 1. ID Transaksi\n 2. Total Harga\n");
            kriteria = (int)inputAngka("Urut berdasarkan", 1, 2, 1);
            printf(" 1. Menaik\n 2. Menurun\n");
            menaik = ((int)inputAngka("Arah", 1, 2, 1) == 1);
            urutkan(trx, nTrx, kriteria, menaik);
            tampilData(mem, nMem, trx, nTrx, 2);
            break;
        case 5:
            fiturKhusus(mem, nMem, trx, nTrx);
            break;
        case 6:
            if (simpanData(FILE_MEMBER, 1, mem, nMem, trx, nTrx) < 0 || simpanData(FILE_TRX, 2, mem, nMem, trx, nTrx) < 0)
                printf("[!] Gagal menyimpan data.\n");
            else
                printf("[v] Semua data tersimpan.\n");
            break;
        default:
            if ((int)inputAngka("Simpan sebelum keluar? 1=ya, 0=tidak", 0, 1, 1) == 1)
            {
                simpanData(FILE_MEMBER, 1, mem, nMem, trx, nTrx);
                simpanData(FILE_TRX, 2, mem, nMem, trx, nTrx);
            }
            printf("Terima kasih.\n");
            break;
        }
        if (pilihan != 0)
        {
            printf("\nTekan Enter untuk kembali ke menu...");
            c = getchar();
            while (c != '\n' && c != EOF)
                c = getchar();
        }
    } while (pilihan != 0);
    return 0;
}