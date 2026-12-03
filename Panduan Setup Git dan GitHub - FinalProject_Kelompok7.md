# Panduan Setup Git dan GitHub

Untuk anggota kelompok FinalProject\_Kelompok7. Ikuti langkah berurutan. Kalau macet, kirim screenshot pesan errornya ke grup.

## 1. Buat akun GitHub

1. Buka https://github.com dan klik **Sign up**.
2. Buat akun dengan email yang aktif, lalu verifikasi email.
3. Kirim **username GitHub** kamu ke pemilik repo (putragame45) supaya diundang.

## 2. Terima undangan repo

1. Cek email atau notifikasi GitHub (ikon lonceng) dan cari undangan collaborator.
2. Klik **Accept invitation**.
3. Pastikan repo `putragame45/FinalProject_Kelompok7` bisa kamu buka.

## 3. Install Git

**Windows:** unduh dari https://git-scm.com/download/win, lalu install dengan semua pengaturan bawaan (klik Next sampai selesai).

**Linux atau WSL (Ubuntu):**

```bash
sudo apt update
sudo apt install git
```

Cek hasilnya dengan:

```bash
git --version
```

Kalau muncul nomor versi, instalasi berhasil.

## 4. Install compiler C dan VS Code

- **VS Code:** unduh dari https://code.visualstudio.com.
- **Compiler gcc (Linux atau WSL):**

```bash
sudo apt install build-essential
```

- **Windows tanpa WSL:** install MinGW atau MSYS2 supaya perintah `gcc` tersedia.

Cek dengan `gcc --version`.

## 5. Atur nama dan email Git (sekali saja)

```bash
git config --global user.name "Nama Kamu"
git config --global user.email "email-github-kamu@contoh.com"
```

Gunakan email yang sama dengan akun GitHub.

## 6. Login ke GitHub dari komputer

GitHub tidak menerima password biasa untuk `git push`. Pilih salah satu cara:

**Cara A, paling mudah (Windows):** saat pertama kali `git push` atau `git clone`, akan muncul jendela login GitHub di browser. Login dan setujui. Selesai.

**Cara B (Linux atau WSL), pakai GitHub CLI:**

```bash
sudo apt install gh
gh auth login
```

Pilih GitHub.com, HTTPS, lalu **Login with a web browser**, dan ikuti kode yang ditampilkan.

**Cara C, Personal Access Token:** di GitHub buka **Settings → Developer settings → Personal access tokens → Tokens (classic) → Generate new token**. Centang scope `repo`, buat tokennya, lalu salin. Saat Git meminta password, tempel token itu. Simpan token di tempat aman dan jangan dibagikan.

## 7. Clone repo

```bash
git clone https://github.com/putragame45/FinalProject_Kelompok7.git
cd FinalProject_Kelompok7
```

Buka foldernya di VS Code dengan perintah `code .`, atau lewat **File → Open Folder**.

## 8. Alur kerja harian

Kerjakan selalu di **branch sendiri**, jangan langsung di `main`.

```bash
# a. Ambil versi terbaru
git checkout main
git pull

# b. Buat branch untuk tugasmu
git checkout -b queue-anggota3

# c. Kerjakan kodenya, lalu simpan
git status
git add queue.c
git commit -m "Tambah fungsi enqueue dan dequeue"

# d. Kirim branch ke GitHub
git push -u origin queue-anggota3
```

Setelah itu buka GitHub, klik **Compare & pull request**, lalu **Create pull request**. Anggota lain meninjau, lalu salah satu menekan **Merge**. Setelah merge, semua orang menjalankan:

```bash
git checkout main
git pull
```

## 9. Aturan tim

- Satu file ada satu pemilik. Jangan mengedit file anggota lain tanpa izin.
- `order.h` dipakai semua orang. Kabari grup sebelum mengubahnya.
- Jalankan `git pull` sebelum mulai bekerja.
- Commit kecil-kecil dengan pesan yang jelas.
- Jangan `git add .` sembarangan. Sebutkan nama file yang mau ditambahkan.

## 10. Perintah yang sering dipakai

| Perintah | Fungsi |
| --- | --- |
| `git status` | Melihat file yang berubah |
| `git pull` | Mengambil perubahan terbaru |
| `git add <file>` | Memilih file untuk di-commit |
| `git commit -m "pesan"` | Menyimpan perubahan secara lokal |
| `git push` | Mengirim ke GitHub |
| `git checkout -b <nama>` | Membuat dan pindah ke branch baru |
| `git checkout <nama>` | Pindah branch |
| `git log --oneline` | Melihat riwayat commit |

## 11. Masalah yang sering muncul

- **Permission denied atau 403 saat push:** undangan belum di-accept, atau login belum benar (ulangi langkah 2 dan 6).
- **Authentication failed:** pakai token, bukan password akun.
- **Merge conflict:** Git menandai bagian yang bentrok dengan `<<<<<<<` dan `>>>>>>>`. Buka file itu, pilih versi yang benar, hapus tanda-tandanya, lalu `git add` dan `git commit`. Kalau bingung, tanya anggota lain sebelum menimpa apa pun.
- **Lupa pindah branch:** cek dengan `git branch`. Branch yang aktif ditandai bintang.
