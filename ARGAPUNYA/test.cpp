#include <iostream>
#include <string>
using namespace std;

struct Order {
    int orderId;
    string custName;
    string menuName;
    int jumlahMenu;
    int hargaMenu;
    int totalHarga;
    string status;
    Order* next;
};

// Parameter panjang: head & tail (pakai & karena bisa berubah), lalu tiap field Order satu per satu
void tambahOrder(Order*& head, Order*& tail, int id, const string& cust,
                 const string& menu, int jumlah, int harga, const string& status) {
    Order* baru = new Order;
    baru->orderId = id;
    baru->custName = cust;
    baru->menuName = menu;
    baru->jumlahMenu = jumlah;
    baru->hargaMenu = harga;
    baru->totalHarga = jumlah * harga;
    baru->status = status;
    baru->next = nullptr;

    if (head == nullptr) {
        head = baru;
        tail = baru;
    } else {
        tail->next = baru;
        tail = baru;
    }
}

void tampilOrder(Order* head) {
    if (head == nullptr) {
        cout << "\nBelum ada orderan yang masuk.\n";
        return;
    }

    cout << "\n=== DAFTAR ORDERAN ===\n";
    Order* curr = head;
    int no = 1;
    while (curr != nullptr) {
        cout << no++ << ". [ID: " << curr->orderId << "] "
             << curr->custName << " - " << curr->menuName
             << " (" << curr->jumlahMenu << " x " << curr->hargaMenu
             << " = " << curr->totalHarga << ") | Status: " << curr->status << endl;
        curr = curr->next;
    }
}

void hapusSemuaOrder(Order*& head, Order*& tail) {
    while (head != nullptr) {
        Order* hapus = head;
        head = head->next;
        delete hapus;
    }
    tail = nullptr;
}

int main() {
    Order* head = nullptr;
    Order* tail = nullptr;
    int pilihan;

    do {
        cout << "\n=== MENU ORDER ===\n";
        cout << "1. Tambah Order\n";
        cout << "2. Tampil Semua Order\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;

        if (pilihan == 1) {
            int id, jumlahMenu, hargaMenu;
            string custName, menuName, status;

            cout << "\n--- Input Order Baru ---\n";
            cout << "ID Order     : ";
            cin >> id;

            cin.ignore();
            cout << "Nama Cust    : ";
            getline(cin, custName);

            cout << "Nama Menu    : ";
            getline(cin, menuName);

            cout << "Jumlah Menu  : ";
            cin >> jumlahMenu;

            cout << "Harga Satuan : ";
            cin >> hargaMenu;

            cin.ignore();
            cout << "Status       : ";
            getline(cin, status);

            // Urutan argumen di sini harus cocok satu per satu dengan parameter tambahOrder
            tambahOrder(head, tail, id, custName, menuName, jumlahMenu, hargaMenu, status);
            cout << "Order berhasil ditambahkan!\n";
        } else if (pilihan == 2) {
            tampilOrder(head);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    hapusSemuaOrder(head, tail);
    return 0;
}
