# 🧺 Sistem Manajemen & Kasir Laundry

Penjelasan program dengan bahasa yang gampang. Bayangkan program ini seperti **kasir di toko laundry**.

| File | Isinya |
|---|---|
| `lndry.c` | Kode program (satu file, 16 function) |
| `member.csv` | Buku daftar pelanggan |
| `transaksi.csv` | Buku daftar cucian |

---

## 1. Cara menjalankan

Taruh tiga file di atas di **satu folder**, lalu di terminal:

```
gcc -std=c11 -Wall -Wextra -pedantic lndry.c -o laundry
./laundry
```

Di Windows PowerShell jalankan dengan `.\laundry`.

> Kalau muncul `File ... tidak ditemukan`, artinya file CSV tidak berada di folder yang sama dengan program. Program akan menawari membuat file baru.

---

## 2. Program ini bisa apa?

```
==========================================
      SISTEM MANAJEMEN & KASIR LAUNDRY
==========================================
 1. Tampilkan Data
 2. Tambah Data
 3. Cari Data
 4. Urutkan Transaksi
 5. Fitur Laundry (status & rekap)
 6. Simpan Data
 0. Keluar
```

| Menu | Fungsinya |
|---|---|
| 1 | Melihat tabel member atau tabel transaksi |
| 2 | Menambah member baru atau transaksi baru (ID dibuat otomatis) |
| 3 | Mencari data (4 cara) |
| 4 | Mengurutkan transaksi berdasarkan ID atau total harga |
| 5 | Mengubah status cucian, rekap transaksi, rekap member |
| 6 | Menyimpan semua data ke file |
| 0 | Keluar (ditawari menyimpan dulu) |

---

## 3. Dua buku catatan (file CSV)

CSV itu file tulisan biasa. **Satu baris = satu data**, kolomnya dipisah **koma**.

### `member.csv` (daftar pelanggan)

```
IDPlg,Nama,NoHP
P000,Non-Member,-
P001,Andi Pratama,081234567801
```

- `P000` = **ID khusus untuk orang yang bukan member**. Semua pelanggan biasa memakai ID ini.

### `transaksi.csv` (daftar cucian)

```
IDTrx,IDPlg,NamaPlg,Layanan,Berat,Total,Status
T001,P001,Andi Pratama,Cuci Setrika,4.5,28350,2
```

- `IDPlg` = cucian ini punya siapa (nyambung ke buku member)
- `Status`: **0** = Diproses, **1** = Selesai, **2** = Diambil

> Dua buku ini **nyambung** lewat `IDPlg`. Cucian tidak boleh punya pemilik yang tidak ada di buku member.

---

## 4. Bagian atas kode

### Angka tetap
```c
#define MAX_MEMBER 100   // maksimal 100 member
#define MAX_TRX 500      // maksimal 500 cucian
```

### Konstanta bernama (`const`)
```c
const float DISKON_MEMBER = 0.10f;        // diskon member 10%
const char ID_NONMEMBER[] = "P000";       // ID khusus non-member
const char FILE_MEMBER[] = "member.csv";  // nama file member
const char FILE_TRX[] = "transaksi.csv";  // nama file transaksi
```
`const` artinya **"nilainya tidak boleh diubah"**. Kalau suatu saat diskon mau diganti jadi 15%, cukup ubah satu angka ini.

### Tiga daftar kecil
```c
NAMA_LAYANAN[4]  // Cuci Kering, Cuci Setrika, Setrika Saja, Express
HARGA_LAYANAN[4] // 5000, 7000, 4000, 10000  (pasangan urutannya sama dengan nama layanan)
NAMA_STATUS[3]   // Diproses, Selesai, Diambil
```

### Formulir data (`struct`)
`struct` itu seperti **formulir yang punya banyak kolom**.

```c
typedef struct {
    char idPlg[12];   // contoh "P001"
    char nama[40];
    char hp[16];
} Member;

typedef struct {
    char idTrx[12];   // contoh "T001"
    char idPlg[12];   // pemilik cucian
    char namaPlg[40]; // nama pemilik
    char layanan[20];
    float berat;      // kg
    int total;        // rupiah, sudah termasuk diskon
    int status;       // 0 / 1 / 2
} Transaksi;
```

### Dua rak di `main`
```c
Member mem[100];      // rak untuk 100 formulir member
Transaksi trx[500];   // rak untuk 500 formulir cucian
```
`nMem` dan `nTrx` adalah angka yang mencatat **rak sudah terisi berapa**.

---

## 5. Ada 16 function. Apa itu function?

**Function = pekerja kecil dengan satu tugas.** Daripada satu orang mengerjakan semuanya, tugas dibagi ke banyak pekerja. Kalau butuh, tinggal **panggil namanya**.

| Kelompok | Function |
|---|---|
| 🎤 Tanya kasir | `inputAngka`, `inputTeks` |
| 🧮 Hitung-hitungan | `adalahMember`, `hitungTotal`, `totalPendapatan` |
| 📁 Urusan file | `bacaData`, `simpanData` |
| 👀 Tampil dan tambah | `tampilData`, `tambahData` |
| 🔍 Mencari | `cariData`, `cariSequential`, `cariBinary` |
| ↕️ Mengurutkan | `urutkan`, `tukar` |
| ⭐ Fitur laundry | `fiturKhusus` |
| 🚪 Pintu utama | `main` |

---

### 🎤 Kelompok 1: Tanya kasir

#### 1) `inputAngka`
Meminta kasir mengetik **angka**. Kalau salah, ditanya lagi sampai benar. Dicek tiga hal:
1. Harus angka (bukan huruf, dan tidak boleh `3x`)
2. Harus di antara batas bawah dan batas atas
3. Kalau diminta bulat, tidak boleh pakai koma (`2.5` ditolak)

Contoh: menu hanya boleh 0 sampai 6. Kalau kasir mengetik `9`, muncul `Harus antara 0 - 6` lalu ditanya lagi.

#### 2) `inputTeks`
Meminta kasir mengetik **tulisan** (nama, ID, dll). Ditolak kalau:
- kosong
- ada tanda koma (koma itu pemisah kolom CSV, nanti file-nya kacau)
- terlalu panjang

Ada pilihan `hurufBesar`. Kalau dinyalakan, `p001` otomatis jadi `P001` (huruf kecil dikurangi 32, sesuai tabel kode ASCII).

---

### 🧮 Kelompok 2: Hitung-hitungan

#### 3) `adalahMember`
Menjawab "ini member atau bukan?"
- Jawab **1** kalau member
- Jawab **0** kalau ID-nya `P000` (non-member)

#### 4) `hitungTotal`
Menghitung harus bayar berapa.
```
total = berat x harga per kg
kalau member -> dikurangi 10%
```
Contoh: 4.5 kg Cuci Setrika (Rp7000/kg) = Rp31.500. Kalau member jadi **Rp28.350**.

#### 5) `totalPendapatan`
Menjumlahkan uang dari banyak cucian, bisa dipilih berdasarkan status. Diisi `-1` artinya semua status dijumlahkan.

---

### 📁 Kelompok 3: Urusan file

#### 6) `bacaData`
**Membaca file CSV** lalu memasukkannya ke rak di memori. Pakai angka `jenis` supaya tahu mau baca yang mana:
- `jenis = 1` → baca member
- `jenis = 2` → baca transaksi

Langkahnya:
1. Buka file. Kalau tidak bisa dibuka, jawab **-1** ("filenya tidak ada")
2. Baris pertama (judul kolom) dilewati
3. Tiap baris dipecah per kolom lalu dicek
4. Baris **rusak dilewati**, dan nomor barisnya dilaporkan
5. Jawab **berapa banyak data** yang berhasil dibaca

Baris dianggap rusak kalau:
- jumlah kolomnya salah, atau angkanya aneh
- ID kembar
- untuk cucian: pemiliknya (`IDPlg`) tidak ada di buku member

Kalau file kosong, muncul pesan "File ... kosong".

> Memecah baris memakai `sscanf`. Isinya seperti "gunting": `%11[^,]` artinya *ambil tulisan sampai ketemu koma*.

#### 7) `simpanData`
Kebalikan `bacaData`. **Menulis isi rak ke file CSV** supaya data tidak hilang waktu program ditutup. Menulis judul kolom dulu, lalu satu baris untuk satu data. Jawabannya: jumlah data yang tersimpan, atau **-1** kalau gagal.

---

### 👀 Kelompok 4: Tampil dan tambah

#### 8) `tampilData`
Mencetak tabel ke layar (`jenis = 1` tabel member, `jenis = 2` tabel transaksi). Kata `const` di depan rak artinya **"hanya boleh dilihat, tidak boleh diubah"**. Jadi data aman waktu ditampilkan.

#### 9) `tambahData`
Menambah data baru (`jenis = 1` member, `jenis = 2` transaksi). **ID dibuat otomatis**: cari nomor terbesar yang ada, lalu tambah 1. Kalau yang terbesar `P005`, yang baru `P006`.

**Tambah member:**
1. ID otomatis muncul
2. Kasir mengisi nama
3. Kasir mengisi No HP (angka saja, minimal 8 digit)
4. Masuk rak, lalu **langsung disimpan ke file**

**Tambah transaksi:**
1. ID transaksi otomatis muncul
2. Kasir mengisi ID pelanggan (`P000` kalau non-member)
3. Kalau ID tidak ada di buku member → ditolak
4. Kalau **member**: nama diambil otomatis dan muncul pesan diskon 10%
5. Kalau **non-member**: kasir mengetik nama pelanggannya
6. Kasir memilih layanan dan mengisi berat (0.1 sampai 100 kg)
7. Total dihitung pakai `hitungTotal`, rinciannya muncul (subtotal, diskon, total bayar)
8. Status awal = **Diproses**, lalu **langsung disimpan ke file**

> `nMem` dan `nTrx` dikirim sebagai pointer (`*`) karena nilainya bertambah dan perubahannya harus terlihat di `main`.

---

### 🔍 Kelompok 5: Mencari

#### 10) `cariSequential` ("cari satu-satu")
Seperti mencari buku di rak dengan **memeriksa dari buku pertama, satu per satu**, sampai ketemu.
- Ketemu: jawab posisinya
- Tidak ketemu: jawab **-1**
- Dia juga **menghitung berapa kali memeriksa** (`jumlahBanding`)

#### 11) `cariBinary` ("cari dengan membelah dua")
Seperti **main tebak angka 1-100**. Kamu tebak 50. Dibilang "terlalu besar", maka setengah bagian atas pasti salah dan bisa dibuang.

Caranya: lihat data **paling tengah**.
- Yang dicari lebih kecil → buang setengah kanan
- Yang dicari lebih besar → buang setengah kiri
- Ulangi sampai ketemu

⚠️ **Syarat: data harus sudah urut!** Kalau data acak, setengah yang dibuang bisa berisi data yang dicari.

Untuk 12 data, cari satu-satu paling lama 12 kali memeriksa, sedangkan membelah dua paling lama 4 kali.

#### 12) `cariData`
Ini **menu pencarian**:
1. Transaksi berdasarkan **ID transaksi** → pilih cara: satu-satu atau membelah dua. *(Kalau membelah dua, data diurutkan otomatis dulu.)*
2. Transaksi berdasarkan **ID pelanggan** (semua cucian milik satu orang)
3. Transaksi berdasarkan **nama pelanggan** → boleh **sebagian nama**, tidak peduli huruf besar atau kecil (mengetik `siti` menemukan "Siti Rahma")
4. **Member** berdasarkan ID atau nama

---

### ↕️ Kelompok 6: Mengurutkan

#### 13) `tukar`
Menukar posisi dua data, seperti **menukar dua kartu di tangan**. Memakai kotak sementara:
```
kotak sementara = A
A = B
B = kotak sementara
```
Tanda `*` (pointer) dipakai karena kita tidak mengirim *salinan*, tapi **alamat rumahnya**. Jadi yang tertukar benar-benar data aslinya.

#### 14) `urutkan` (Bubble Sort)
Merapikan data seperti **gelembung yang naik ke atas**:
1. Bandingkan dua data bersebelahan
2. Kalau urutannya salah → tukar (pakai `tukar`)
3. Lanjut ke pasangan berikutnya sampai ke ujung
4. Ulangi semua langkah sampai rapi

Bisa diurutkan berdasarkan **ID transaksi** atau **total harga**, menaik (kecil → besar) atau menurun (besar → kecil).

---

### ⭐ Kelompok 7: Fitur laundry

#### 15) `fiturKhusus`
Tiga pilihan:

**1. Ubah status cucian**
- Cari cucian berdasarkan ID
- Pilih status baru: Diproses, Selesai, atau Diambil
- **Status hanya boleh maju**, tidak boleh mundur
- Kalau sudah **Diambil**, tidak bisa diubah lagi
- Langsung disimpan ke file

**2. Rekap transaksi**
Menampilkan jumlah cucian per status, pendapatan dari cucian yang sudah diambil, uang yang belum diambil, total semua, rata-rata per transaksi, dan transaksi terbesar.

**3. Rekap member**
Menampilkan tiap member: berapa kali mencuci dan total belanjanya, member yang belanjanya paling besar, dan total dari non-member.

---

### 🚪 Kelompok 8: Pintu utama

#### 16) `main`
Tempat program **mulai berjalan**. `main` seperti **pemandu**: hanya mengatur urutan dan memanggil pekerja lain, tidak menghitung apa-apa sendiri.

Urutannya:
1. **Membaca file member** pakai `bacaData`. Kalau file tidak ada, ditanya "mau buat file baru?"
2. **Memastikan `P000` ada** di daftar member. Kalau belum, ditambahkan otomatis.
3. **Membaca file transaksi** (tiap baris dicek terhadap daftar member)
4. **Menampilkan menu terus-menerus** sampai kasir memilih 0
5. Tiap pilihan memanggil pekerja yang sesuai
6. Setelah selesai: *"Tekan Enter untuk kembali ke menu..."*
7. Waktu keluar, ditanya mau disimpan dulu atau tidak

---

## 6. Cerita lengkap satu cucian

Misalnya Andi (member) mencuci 4.5 kg Cuci Setrika:

1. Kasir pilih menu **2 → 2** (tambah transaksi)
2. `tambahData` memberi ID otomatis `T013`
3. Kasir mengetik `P001`. Program menemukan "Andi Pratama" dan mengumumkan diskon 10%
4. Kasir memilih layanan 2 dan berat 4.5
5. `hitungTotal` menghitung: 4.5 x 7000 = 31.500, dikurangi 10%, jadi **Rp28.350**
6. Cucian masuk rak dengan status **Diproses**, lalu `simpanData` menulisnya ke `transaksi.csv`
7. Besoknya cucian selesai → menu **5 → 1**, kasir mengetik `T013`, pilih **Selesai**
8. Saat Andi mengambil → ubah lagi jadi **Diambil**
9. Pemilik toko melihat menu **5 → 2**, dan uang Andi masuk ke "Pendapatan (diambil)"

---

## 7. Cara membaca kode dari atas ke bawah

Urutan di `lndry.c`:

1. Komentar besar di paling atas (ringkasan program)
2. `#include`, konstanta, daftar layanan, `struct`
3. Function pembantu: `inputAngka`, `inputTeks`
4. Function hitung: `adalahMember`, `hitungTotal`, `totalPendapatan`
5. Function file: `bacaData`, `simpanData`
6. Function fitur: `tampilData`, `tambahData`
7. Function cari dan urut: `cariSequential`, `cariBinary`, `tukar`, `urutkan`, `cariData`
8. `fiturKhusus`
9. `main` di paling bawah

Setiap function punya **komentar di atasnya** yang menjelaskan tugas, parameter, dan nilai baliknya. Di dalam function ada komentar pendek di samping baris yang penting.

---

## 8. Kamus kata-kata sulit

| Kata | Artinya (bahasa bayi) |
|---|---|
| **variabel** | Kotak bernama untuk menyimpan sesuatu |
| **array** | Rak berisi banyak kotak sejenis, nomor kotak mulai dari 0 |
| **struct** | Formulir yang punya banyak kolom |
| **function** | Pekerja kecil dengan satu tugas |
| **parameter** | Barang yang diberikan ke pekerja supaya dia bisa bekerja |
| **return** | Jawaban yang dikembalikan pekerja setelah selesai |
| **pointer** (`*`) | Alamat rumah, bukan isi rumahnya. Dipakai supaya function bisa mengubah data aslinya |
| **const** | "Hanya boleh dilihat, jangan diubah" |
| **NULL** | "Kosong, tidak ada alamat". Dicek supaya program tidak error |
| **`#define`** | Memberi nama pada angka tetap (diganti otomatis sebelum program dikompilasi) |
| **`if` / `else`** | "Kalau ... maka ... kalau tidak ..." |
| **`for` / `while`** | Mengulang pekerjaan |
| **`switch`** | Memilih satu dari banyak pilihan (dipakai di menu) |
| **`strcmp`** | Membandingkan dua tulisan. Hasil 0 berarti sama persis |
| **`strcpy`** | Menyalin tulisan |
| **`strlen`** | Menghitung panjang tulisan |
| **`strstr`** | Mencari apakah sebuah tulisan ada di dalam tulisan lain |
| **`sscanf`** | "Gunting" untuk memotong-motong tulisan |
| **`sprintf`** | Menulis ke dalam variabel (bukan ke layar), dipakai untuk membuat ID seperti `P006` |
| **`printf` / `scanf`** | Menulis ke layar / membaca ketikan |
| **`fopen` / `fclose`** | Membuka / menutup file |
| **ASCII** | Tabel angka kode untuk tiap huruf |
| **Bubble Sort** | Mengurutkan dengan menukar tetangga yang salah urutan |
| **Binary Search** | Mencari dengan membelah dua (data harus urut) |
| **Sequential Search** | Mencari satu-satu dari awal |

---

## 9. Kalau guru bertanya...

**Kenapa Binary Search harus data urut?**
Karena cara kerjanya membuang setengah data setiap kali melihat bagian tengah. Kalau data acak, setengah yang dibuang bisa berisi data yang dicari.

**Sorting-nya berapa?**
Satu algoritma (Bubble Sort) dengan dua kriteria: ID transaksi dan total harga, masing-masing bisa menaik atau menurun.

**Kenapa ada `P000`?**
Supaya pelanggan non-member juga punya ID di tabel transaksi. Dengan begitu aturan "tiap cucian harus punya pemilik yang terdaftar" tetap berlaku untuk semua orang.

**Kenapa ID dibuat otomatis?**
Supaya kasir tidak salah ketik dan ID tidak mungkin kembar.

**Kenapa ada pengecekan `NULL`?**
Supaya program tidak error kalau ada function yang menerima alamat kosong.

**Kenapa pakai `const`?**
Untuk function yang hanya menampilkan atau menghitung data, supaya datanya tidak bisa berubah tidak sengaja. Untuk konstanta seperti `DISKON_MEMBER`, supaya nilainya tidak berubah dan cukup diganti di satu tempat.

**Kenapa `main` tidak berisi hitungan?**
Supaya rapi. `main` hanya mengatur alur, hitungan dikerjakan function khusus (`hitungTotal`, `totalPendapatan`).

**Bagaimana hubungan dua data dijaga?**
Waktu membaca file, tiap cucian dicek: pemiliknya harus ada di data member. Waktu menambah cucian, ID pelanggan juga dicek. Kalau tidak ada, ditolak.

**Kalau file rusak atau hilang?**
- File tidak ada → ditawari membuat file baru
- File kosong → muncul pesan "kosong"
- Baris rusak → dilewati dan nomor barisnya ditampilkan

**Kenapa data langsung disimpan setelah menambah atau mengubah?**
Supaya kalau program tertutup mendadak, data yang sudah dimasukkan tidak hilang.