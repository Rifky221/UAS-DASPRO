# 🧺 Penjelasan Program Laundry (Bahasa Bayi)

File kode: `laundry_sederhana.c`
File data: `member.csv` dan `transaksi.csv`

Dokumen ini menjelaskan isi program dengan kata-kata yang gampang.
Bayangkan program ini seperti **kasir di toko laundry**.

---

## 1. Program ini buat apa?

Program ini dipakai kasir laundry untuk:

1. Melihat daftar pelanggan (member) dan daftar cucian (transaksi)
2. Menambah member baru dan cucian baru
3. Mencari data
4. Mengurutkan data
5. Mengubah status cucian (sedang dicuci, selesai, sudah diambil) dan melihat rekap
6. Menyimpan data ke file supaya tidak hilang

Semua data disimpan di dua file buku catatan: `member.csv` dan `transaksi.csv`.

---

## 2. Dua buku catatan (file CSV)

CSV itu cuma file tulisan biasa. Tiap baris = satu data. Tiap kolom dipisah **koma**.

### `member.csv` (buku daftar pelanggan)

```
IDPlg,Nama,NoHP
P000,Non-Member,-
P001,Andi Pratama,081234567801
```

- `IDPlg` = nomor ID pelanggan
- `P000` = **ID khusus untuk orang yang bukan member**. Semua pelanggan biasa (non-member) memakai ID ini.

### `transaksi.csv` (buku daftar cucian)

```
IDTrx,IDPlg,NamaPlg,Layanan,Berat,Total,Status
T001,P001,Andi Pratama,Cuci Setrika,4.5,28350,2
```

- `IDTrx` = nomor cucian
- `IDPlg` = cucian ini punya siapa (nyambung ke buku member)
- `Status` = 0 (Diproses), 1 (Selesai), 2 (Diambil)

> Dua buku ini **nyambung** lewat `IDPlg`. Cucian tidak boleh punya pemilik yang tidak ada di buku member.

---

## 3. Kotak penyimpan data (struct)

`struct` itu seperti **formulir**. Satu formulir isinya beberapa kolom.

```c
typedef struct {
    char idPlg[12];   // nomor ID, contoh "P001"
    char nama[40];    // nama pelanggan
    char hp[16];      // nomor HP
} Member;
```

```c
typedef struct {
    char idTrx[12];   // nomor cucian, contoh "T001"
    char idPlg[12];   // pemilik cucian
    char namaPlg[40]; // nama pemilik
    char layanan[20]; // jenis layanan
    float berat;      // berat cucian (kg)
    int total;        // total bayar (rupiah)
    int status;       // 0 / 1 / 2
} Transaksi;
```

Di `main`, data disimpan di dua **rak** (array):

```c
Member mem[100];       // rak untuk 100 formulir member
Transaksi trx[500];    // rak untuk 500 formulir cucian
```

`nMem` dan `nTrx` adalah angka yang mencatat **sekarang rak sudah terisi berapa**.

---

## 4. Angka-angka tetap di bagian atas (`#define`)

| Nama | Isinya | Artinya |
|---|---|---|
| `MAX_MEMBER` | 100 | Maksimal 100 member |
| `MAX_TRX` | 500 | Maksimal 500 cucian |
| `FILE_MEMBER` | "member.csv" | Nama file buku member |
| `FILE_TRX` | "transaksi.csv" | Nama file buku cucian |
| `NONMEMBER` | "P000" | ID khusus non-member |
| `DISKON` | 0.10 | Diskon member 10% |

Ada juga tiga daftar kecil:

- Daftar layanan dan harga per kg: Cuci Kering 5000, Cuci Setrika 7000, Setrika Saja 4000, Express 10000
- Daftar nama status: Diproses, Selesai, Diambil

---

## 5. Ada 16 function. Apa itu function?

Function = **pekerja kecil dengan satu tugas**.
Daripada satu orang mengerjakan semuanya, kita bagi tugas ke banyak pekerja.
Kalau butuh, tinggal **panggil** namanya.

Kelompok pekerjanya:

| Kelompok | Function |
|---|---|
| 🎤 Tanya kasir (input) | `inputAngka`, `inputTeks` |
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
**Tugasnya:** minta kasir mengetik **angka**. Kalau salah ketik, ditanya lagi sampai benar.

Dia mengecek tiga hal:
1. Yang diketik harus angka (bukan huruf)
2. Angkanya harus di antara batas bawah dan batas atas
3. Kalau diminta bulat, tidak boleh ada koma (misal 2.5 ditolak)

Contoh: menu hanya boleh 0 sampai 6. Kalau kasir mengetik 9, dia bilang `Harus antara 0 - 6` lalu bertanya lagi.

#### 2) `inputTeks`
**Tugasnya:** minta kasir mengetik **tulisan** (nama, ID, dsb).

Dia menolak kalau:
- Kosong
- Ada tanda koma (karena koma itu pemisah di file CSV, nanti kolomnya kacau)
- Terlalu panjang

Ada pilihan `hurufBesar`. Kalau dinyalakan, `p001` otomatis jadi `P001`.
Caranya: huruf kecil dan huruf besar selisih 32 di tabel kode (ASCII), jadi huruf kecil dikurangi 32.

---

### 🧮 Kelompok 2: Hitung-hitungan

#### 3) `adalahMember`
**Tugasnya:** menjawab "ini member atau bukan?"
- Jawab **1** kalau member
- Jawab **0** kalau ID-nya `P000` (non-member)

#### 4) `hitungTotal`
**Tugasnya:** menghitung harus bayar berapa.

```
total = berat x harga per kg
kalau member -> dikurangi 10%
```

Contoh: 4.5 kg Cuci Setrika (Rp7000/kg) = Rp31.500. Kalau member jadi Rp28.350.

#### 5) `totalPendapatan`
**Tugasnya:** menjumlahkan uang dari banyak cucian.
Bisa dipilih berdasarkan status. Kalau diisi `-1`, artinya semua status dijumlahkan.

---

### 📁 Kelompok 3: Urusan file

#### 6) `bacaData`
**Tugasnya:** **membaca isi file CSV** lalu memasukkannya ke rak di memori.

Pakai angka `jenis` supaya tahu mau baca yang mana:
- `jenis = 1` → baca member
- `jenis = 2` → baca transaksi

Caranya:
1. Buka file. Kalau tidak bisa dibuka, jawab **-1** ("filenya tidak ada")
2. Baris pertama (judul kolom) dilewati
3. Setiap baris berikutnya dipecah per kolom dan dicek
4. Baris yang **rusak dilewati**, lalu dilaporkan nomor barisnya
5. Jawab **berapa banyak data** yang berhasil dibaca

Baris dianggap rusak kalau:
- Jumlah kolomnya salah, atau angkanya aneh
- ID kembar
- Untuk cucian: pemiliknya (`IDPlg`) tidak ada di buku member

Kalau file kosong, dia bilang "File ... kosong".

> Memecah baris memakai `sscanf`. Isinya seperti "gunting": `%11[^,]` artinya *ambil tulisan sampai ketemu koma*.

#### 7) `simpanData`
**Tugasnya:** kebalikan `bacaData`. Menulis isi rak ke file CSV supaya data **tidak hilang** waktu program ditutup.

Pertama menulis judul kolom, lalu menulis satu baris untuk satu data. Jawabannya: banyak data yang tersimpan, atau **-1** kalau gagal.

---

### 👀 Kelompok 4: Tampil dan tambah

#### 8) `tampilData`
**Tugasnya:** mencetak tabel ke layar.
- `jenis = 1` → tabel member
- `jenis = 2` → tabel transaksi

Kata `const` di depan rak artinya **"hanya boleh dilihat, tidak boleh diubah"**. Jadi aman, data tidak akan rusak waktu ditampilkan.

#### 9) `tambahData`
**Tugasnya:** menambah data baru.
- `jenis = 1` → tambah member
- `jenis = 2` → tambah transaksi

**ID dibuat otomatis.** Caranya: cari nomor terbesar yang sudah ada, lalu tambah 1. Kalau terbesar `P005`, yang baru `P006`.

**Tambah member:**
1. ID otomatis muncul
2. Kasir mengisi nama
3. Kasir mengisi No HP (harus angka saja, minimal 8 digit)
4. Masuk rak, lalu **langsung disimpan ke file**

**Tambah transaksi:**
1. ID transaksi otomatis muncul
2. Kasir mengisi ID pelanggan (`P000` kalau non-member)
3. Kalau ID tidak ada di buku member → ditolak
4. Kalau **member**: nama diambil otomatis dan muncul pesan diskon 10%
5. Kalau **non-member**: kasir mengetik nama pelanggannya
6. Kasir memilih layanan dan mengisi berat (0.1 sampai 100 kg)
7. Total dihitung pakai `hitungTotal`, lalu rinciannya muncul (subtotal, diskon, total bayar)
8. Status awal = **Diproses**, lalu **langsung disimpan ke file**

---

### 🔍 Kelompok 5: Mencari

#### 10) `cariSequential` ("cari satu-satu")
Seperti mencari buku di rak dengan **memeriksa dari buku pertama, satu per satu**, sampai ketemu.
- Kalau ketemu: jawab posisinya
- Kalau tidak: jawab **-1**
- Dia juga **menghitung berapa kali memeriksa** (`jumlahBanding`)

#### 11) `cariBinary` ("cari dengan membelah dua")
Seperti **main tebak angka 1-100**. Kamu tebak 50. Dibilang "terlalu besar", maka kamu tahu setengah bagian sudah pasti salah.

Caranya: lihat data **paling tengah**.
- Kalau yang dicari lebih kecil → buang setengah kanan
- Kalau lebih besar → buang setengah kiri
- Ulangi sampai ketemu

⚠️ **Syarat: data harus sudah urut!**
Kalau data acak, "buang setengah" bisa membuang data yang justru dicari.

Untuk 12 data, cari satu-satu paling lama 12 kali memeriksa, sedangkan membelah dua paling lama 4 kali.

#### 12) `cariData`
Ini **menu pencarian**. Pilihannya:
1. Cari transaksi berdasarkan ID transaksi → pilih cara: cari satu-satu atau membelah dua. *(Kalau membelah dua, data diurutkan otomatis dulu.)*
2. Cari transaksi berdasarkan ID pelanggan (semua cucian milik satu orang)
3. Cari transaksi berdasarkan nama pelanggan → boleh **sebagian nama**, tidak peduli huruf besar atau kecil (mengetik `siti` menemukan "Siti Rahma")
4. Cari member berdasarkan ID atau nama

---

### ↕️ Kelompok 6: Mengurutkan

#### 13) `tukar`
**Tugasnya:** menukar posisi dua data, seperti **menukar dua kartu di tangan**.

Pakai kotak sementara:
```
kotak sementara = A
A = B
B = kotak sementara
```

Kenapa ada tanda `*` (pointer)? Karena kita tidak mengirim *salinan*, tapi **alamat rumahnya**. Jadi yang ditukar benar-benar data aslinya.

#### 14) `urutkan` (Bubble Sort)
**Tugasnya:** merapikan data.

Cara kerjanya seperti **gelembung naik ke atas**:
1. Bandingkan dua data bersebelahan
2. Kalau urutannya salah → tukar (pakai `tukar`)
3. Lanjut ke pasangan berikutnya, sampai ke ujung
4. Ulangi semua langkah sampai rapi

Bisa diurutkan berdasarkan:
- ID transaksi (A ke Z)
- Total harga

Dan arahnya bisa menaik (kecil → besar) atau menurun (besar → kecil).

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
Menampilkan: jumlah cucian per status, pendapatan dari cucian yang sudah diambil, uang yang belum diambil, total semua, rata-rata per transaksi, dan transaksi terbesar.

**3. Rekap member**
Menampilkan untuk tiap member: berapa kali nyuci dan total belanjanya, member yang belanjanya paling besar, dan total dari non-member.

---

### 🚪 Kelompok 8: Pintu utama

#### 16) `main`
Ini tempat program **mulai berjalan**. `main` seperti **pemandu**, dia hanya mengatur urutan dan memanggil pekerja lain. Dia tidak menghitung apa-apa sendiri.

Urutannya:

1. **Membaca file member** pakai `bacaData`. Kalau file tidak ada, ditanya "mau buat file baru?"
2. **Memastikan `P000` ada** di daftar member. Kalau belum ada, ditambahkan otomatis.
3. **Membaca file transaksi** (diperiksa sambil melihat daftar member)
4. **Menampilkan menu terus-menerus** sampai kasir memilih 0 (keluar)
5. Tiap pilihan menu memanggil pekerja yang sesuai
6. Setelah selesai tiap pekerjaan: *"Tekan Enter untuk kembali ke menu..."*
7. Waktu keluar, ditanya mau disimpan dulu atau tidak

Menunya:

| Pilihan | Fungsinya |
|---|---|
| 1 | Tampilkan data |
| 2 | Tambah data |
| 3 | Cari data |
| 4 | Urutkan transaksi |
| 5 | Fitur laundry (status dan rekap) |
| 6 | Simpan data |
| 0 | Keluar |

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
9. Pemilik toko melihat menu **5 → 2** dan uang Andi masuk ke "Pendapatan (diambil)"

---

## 7. Kamus kata-kata sulit

| Kata | Artinya (bahasa bayi) |
|---|---|
| **variabel** | Kotak bernama untuk menyimpan sesuatu |
| **array** | Rak berisi banyak kotak sejenis, nomor kotak mulai dari 0 |
| **struct** | Formulir yang punya banyak kolom |
| **function** | Pekerja kecil dengan satu tugas |
| **parameter** | Barang yang kamu berikan ke pekerja supaya dia bisa bekerja |
| **return** | Jawaban yang dikembalikan pekerja setelah selesai |
| **pointer** (`*`) | Alamat rumah, bukan isi rumahnya. Dipakai supaya function bisa mengubah data aslinya |
| **const** | "Hanya boleh dilihat, jangan diubah" |
| **NULL** | Artinya "kosong, tidak ada alamat". Dicek supaya program tidak error |
| **`#define`** | Memberi nama pada angka tetap |
| **`if` / `else`** | "Kalau ... maka ... kalau tidak ..." |
| **`for` / `while`** | Mengulang pekerjaan |
| **`switch`** | Memilih satu dari banyak pilihan (dipakai di menu) |
| **`strcmp`** | Membandingkan dua tulisan. Hasil 0 berarti sama persis |
| **`strcpy`** | Menyalin tulisan |
| **`strlen`** | Menghitung panjang tulisan |
| **`strstr`** | Mencari apakah sebuah tulisan ada di dalam tulisan lain |
| **`sscanf`** | "Gunting" untuk memotong-motong tulisan |
| **`printf` / `scanf`** | Menulis ke layar / membaca ketikan |
| **`fopen` / `fclose`** | Membuka / menutup file |
| **ASCII** | Tabel angka kode untuk tiap huruf |
| **Bubble Sort** | Cara mengurutkan dengan menukar tetangga yang salah urutan |
| **Binary Search** | Mencari dengan membelah dua (data harus urut) |
| **Sequential Search** | Mencari satu-satu dari awal |

---

## 8. Kalau guru bertanya...

**Kenapa Binary Search harus data urut?**
Karena cara kerjanya membuang setengah data setiap kali melihat bagian tengah. Kalau data acak, setengah yang dibuang bisa berisi data yang dicari.

**Kenapa ada `P000`?**
Supaya pelanggan non-member juga punya ID di tabel transaksi. Dengan begitu aturan "tiap cucian harus punya pemilik yang terdaftar" tetap berlaku untuk semua orang.

**Kenapa ID dibuat otomatis?**
Supaya kasir tidak salah ketik dan ID tidak mungkin kembar.

**Kenapa ada pengecekan `NULL`?**
Supaya program tidak error kalau ada function yang menerima alamat kosong.

**Kenapa pakai `const`?**
Untuk function yang hanya menampilkan atau menghitung data, supaya datanya tidak bisa terubah secara tidak sengaja.

**Kenapa `main` tidak berisi hitungan?**
Supaya rapi. `main` hanya mengatur alur, hitungan dikerjakan function khusus (`hitungTotal`, `totalPendapatan`).

**Bagaimana hubungan dua data dijaga?**
Waktu membaca file, setiap cucian dicek: pemiliknya harus ada di data member. Waktu menambah cucian, ID pelanggan juga dicek. Kalau tidak ada, ditolak.

**Kalau file rusak atau hilang?**
- File tidak ada → ditawari membuat file baru
- File kosong → muncul pesan "kosong"
- Baris rusak → dilewati dan nomor barisnya ditampilkan

---

## 9. Cara menjalankan

Taruh tiga file ini di **satu folder yang sama**:
- `laundry_sederhana.c`
- `member.csv`
- `transaksi.csv`

Lalu di terminal:

```
gcc -std=c11 -Wall -Wextra -pedantic laundry_sederhana.c -o laundry
./laundry
```

(Di Windows jalankan dengan `laundry.exe`.)

Kalau muncul pesan `File ... tidak ditemukan`, artinya file CSV tidak berada di folder yang sama dengan program.