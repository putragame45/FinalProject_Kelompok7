#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Order {
    int orderId;
    string custName;
    string menuName;
    int jumlah;
    int harga;
    int totalHarga;
    string status;
    Order* next;
};

// Menambah pesanan baru di akhir daftar jika data valid dan ID belum ada
bool tambahPesanan(Order*& head, Order*& tail, int orderId, string custName, string menuName, int jumlah, int harga) {
    if (custName.empty() || menuName.empty() || jumlah <= 0 || harga <= 0) {
        return false;
    }

    Order* penelusur = head;
    while (penelusur != nullptr) {
        if (penelusur->orderId == orderId) {
            return false;
        }
        penelusur = penelusur->next;
    }

    Order* nodeBaru = new Order;
    nodeBaru->orderId = orderId;
    nodeBaru->custName = custName;
    nodeBaru->menuName = menuName;
    nodeBaru->jumlah = jumlah;
    nodeBaru->harga = harga;
    nodeBaru->totalHarga = jumlah * harga;
    nodeBaru->status = "PENDING";
    nodeBaru->next = nullptr;

    if (head == nullptr) {
        head = nodeBaru;
        tail = nodeBaru;
    } else {
        tail->next = nodeBaru;
        tail = nodeBaru;
    }
    return true;
}

// Menampilkan seluruh pesanan dari head sampai nullptr
void tampilSemuaPesanan(Order* head) {
    if (head == nullptr) {
        cout << "Daftar pesanan kosong" << endl;
        return;
    }

    Order* penelusur = head;
    while (penelusur != nullptr) {
        cout << "Order ID    : " << penelusur->orderId << endl;
        cout << "Pelanggan   : " << penelusur->custName << endl;
        cout << "Menu        : " << penelusur->menuName << endl;
        cout << "Jumlah      : " << penelusur->jumlah << endl;
        cout << "Harga       : " << penelusur->harga << endl;
        cout << "Total Harga : " << penelusur->totalHarga << endl;
        cout << "Status      : " << penelusur->status << endl;
        cout << "---------------------" << endl;
        penelusur = penelusur->next;
    }
}

int main() {
    Order* head = nullptr;
    Order* tail = nullptr;
    int pilihan = -1;

    do {
        cout << endl;
        cout << "===== RESTAURANT ORDER MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Tambah pesanan" << endl;
        cout << "2. Tampil semua pesanan" << endl;
        cout << "3. Ubah pesanan" << endl;
        cout << "4. Hapus pesanan" << endl;
        cout << "5. Cari pesanan berdasarkan ID" << endl;
        cout << "6. Masuk antrean" << endl;
        cout << "7. Proses pesanan" << endl;
        cout << "8. Tampil antrean" << endl;
        cout << "9. Tampil riwayat" << endl;
        cout << "10. Batalkan penyelesaian terakhir" << endl;
        cout << "11. Urutkan berdasarkan nama pelanggan" << endl;
        cout << "12. Urutkan berdasarkan total harga" << endl;
        cout << "13. Hitung total pendapatan" << endl;
        cout << "14. Hitung jumlah pesanan selesai" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            pilihan = -1;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else if (pilihan == 1) {
            int idPesanan = 0;
            int jumlahPorsi = 0;
            int hargaSatuan = 0;
            string namaPelanggan;
            string namaMenu;

            cout << "Order ID        : ";
            if (!(cin >> idPesanan)) {
                cin.clear();
                idPesanan = 0;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nama pelanggan  : ";
            getline(cin, namaPelanggan);

            cout << "Nama menu       : ";
            getline(cin, namaMenu);

            cout << "Jumlah          : ";
            if (!(cin >> jumlahPorsi)) {
                cin.clear();
                jumlahPorsi = 0;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Harga satuan    : ";
            if (!(cin >> hargaSatuan)) {
                cin.clear();
                hargaSatuan = 0;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            bool berhasil = tambahPesanan(head, tail, idPesanan, namaPelanggan, namaMenu, jumlahPorsi, hargaSatuan);
            if (berhasil) {
                cout << "Pesanan berhasil ditambahkan" << endl;
            } else {
                cout << "Data tidak valid" << endl;
            }
        } else if (pilihan == 2) {
            tampilSemuaPesanan(head);
        } else if (pilihan >= 3 && pilihan <= 14) {
            cout << "Menu ini dikerjakan anggota lain, belum digabung" << endl;
        } else {
            cout << "Menu tidak valid" << endl;
        }
    } while (pilihan != 0);

    return 0;
}