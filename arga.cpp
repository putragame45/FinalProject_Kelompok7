#include <iostream>
#include <string>
using namespace std;

const string STATUS_PENDING    = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE       = "DONE";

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

struct QueueNode {
    Order data;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

struct StackNode {
    Order data;
    StackNode* next;
};

struct Stack {
    StackNode* top;
};

bool tambahPesanan(Order*&head, Order*&tail, int orderId, string custName, string menuName, int jumlah, int harga){
    Order *baru = new Order;
    baru->orderId = orderId;
    baru->custName = custName;
    baru->menuName = menuName;
    baru->jumlah = jumlah;
    baru->harga = harga;
    baru->totalHarga = jumlah * harga;
    baru->status = STATUS_PENDING;
    baru->next = nullptr;

    if(head == nullptr){
        head = baru;
        tail = baru;
    }else{
        tail->next = baru;
        tail = baru;
    }
    return true;
}

void tampilSemuaPesanan(Order* head){
    Order* curr = head;
    while(curr != nullptr){
        cout << "Order Id:  " << curr->orderId << endl;
        cout << "Nama:      " << curr->custName << endl;
        cout << "Menu:      " <<curr->menuName << endl;
        cout << "Jumlah:    " << curr->jumlah << endl;
        cout << "Harga:     " << curr->harga << endl;
        cout << "Total:     " << curr->totalHarga << endl;
        cout << "Status:    " << curr->status << endl;
        cout << "===============================\n";
        curr = curr->next;
        cout << endl;
    }
}

void tampilMenu(){
    cout << "\n\n=== L0VE KA$IR ===" << endl;
    cout << "1.     Tambah Pesanan\n";
    cout << "2.     Tampilkan Semua Pesanan\n";
    cout << "3.     Edit Pesanan\n";
    cout << "4.     Hapus Pesanan\n";
    cout << "5.     Cari Id\n";
    cout << "6.     Tambahkan ke Antrean\n";
    cout << "7.     Tambahkan ke Dapur\n";
    cout << "8.     Tampilkan Semua Antrean\n";
    cout << "9.     Tampilkan History Pesanan\n";
    cout << "10.    Tambahkan Ulang Pesanan Terakhir ke Antrean\n";
    cout << "11.    Urutkan Pesanan dari Nama\n";
    cout << "12.    Urutkan Pesanan dari Total Harga\n";
    cout << "13.    Hitung Pendapatan\n";
    cout << "14.    Hitung Pesanan Selesai\n";
    cout << "==================\n\n";  
}

Order* cariPesananById(Order* head, int orderId){

    return nullptr;
}

bool enqueue(Queue& q, const Order& pesanan){

    return false;
}

int main() {
    // deklarasi variabel
    Order* head = nullptr;
    Order* tail = nullptr;
    int id, jumlah, harga;
    string nama, menu;
    int pilih = -1;


    // menu
    tampilMenu(); 
    
    while (pilih != 0) {
        cout << "Pilih: ";
        cin >> pilih;
        switch (pilih) {
            case 1:
                cout << "\n======= Tambahkan Pesanan =======\n";
                cout << "Id:        ";
                cin >> id;
                cin.ignore();
                cout << "Nama:      ";
                getline(cin, nama);
                cout << "Menu:      ";
                getline(cin, menu);
                cout << "Jumlah:    ";
                cin >> jumlah;
                cout << "Harga:     ";
                cin >> harga;
                tambahPesanan(head, tail, id, nama, menu, jumlah, harga);
                cout << "=== Pesanan Id " << id << " Ditambahkan ===\n";
                cout << endl;
                break;

            case 2:
                cout << "\n======== Cetak Pesanan ========\n";
                if(head == nullptr){
                    cout << "\n[Belum Ada Pesanan]\n";
                }
                tampilSemuaPesanan(head);
                cout << endl;
                break;
            default:
                cout << "\n[Anda Telah Keluar]\n\n";
                break;
        }
    }
    

    return 0;
}

