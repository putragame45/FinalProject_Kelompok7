#include <iostream>
#include <string>
#include <limits>
using namespace std;

const string STATUS_PENDING = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE = "DONE";

struct Order{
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
    Order data; // salinan pesanan
    QueueNode* next;
};
struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

struct StackNode{
    Order data;
    StackNode* next;
};
struct Stack {
    StackNode* top;
};

void tampilkanMenu(){
    cout << "\n\n=== L0VE KA$IR ===" << endl;
    cout << "01.    Tambah Pesanan\n";
    cout << "02.    Tampilkan Semua Pesanan\n";
    cout << "03.    Edit Pesanan\n";
    cout << "04.    Hapus Pesanan\n";
    cout << "05.    Cari Id\n";
    cout << "06.    Tambahkan ke Antrean\n";
    cout << "07.    Tambahkan ke Dapur\n";
    cout << "08.    Tampilkan Semua Antrean\n";
    cout << "09.    Tampilkan History Pesanan\n";
    cout << "10.    Tambahkan Ulang Pesanan Terakhir ke Antrean\n";
    cout << "11.    Urutkan Pesanan dari Nama\n";
    cout << "12.    Urutkan Pesanan dari Total Harga\n";
    cout << "13.    Hitung Pendapatan\n";
    cout << "14.    Hitung Pesanan Selesai\n";
    cout << "00.    KELUAR\n";
    cout << "==================\n"; 
    cout << "[Input Tanpa 0 di Depan]\n\n";
}

// FR01
// nambah pesennan baru di akhir daftar jika data valid dan ID belum ada
bool tambahPesanan(Order*& head, Order*& tail, int orderId, string custName, string menuName, int jumlah, int harga){
    if(custName.empty() || menuName.empty() || jumlah <= 0 || harga <= 0){
        return false;
    }

    Order* penelusur = head;
    while(penelusur != nullptr){
        if(penelusur->orderId == orderId){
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
    nodeBaru->status = STATUS_PENDING;
    nodeBaru->next = nullptr;

    if(head == nullptr){
        head = nodeBaru;
        tail = nodeBaru;
    }else{
        tail->next = nodeBaru;
        tail = nodeBaru;
    }
    return true;
}

// FR02
// Menampilkan seluruh pesanan dari head sampai nullptr
void tampilSemuaPesanan(Order* head){
    if(head == nullptr){
        cout << "Daftar pesanan kosong" << endl;
        return;
    }

    Order* penelusur = head;
    while(penelusur != nullptr){
        cout << "Order Id:  " << penelusur->orderId << endl;
        cout << "Nama:      " << penelusur->custName << endl;
        cout << "Menu:      " << penelusur->menuName << endl;
        cout << "Jumlah:    " << penelusur->jumlah << endl;
        cout << "Harga:     " << penelusur->harga << endl;
        cout << "Total:     " << penelusur->totalHarga << endl;
        cout << "Status:    " << penelusur->status << endl;
        cout << "===============================\n";
        penelusur = penelusur->next;
    }
}

// FR05
Order* cariPesananById(Order* head, int orderId){
    Order* curr = head;
    while (curr != nullptr) {
        if(curr->orderId == orderId){
            return curr;
            break;
        }
        curr = curr->next;
    }
    return nullptr;
}

// FR06
bool tambahkanAntrean(Queue& antrean, const Order &curr){
    QueueNode* baru = new QueueNode;
    baru->data = curr;
    baru->data.next = nullptr;
    baru->next = nullptr;
    if(antrean.front == nullptr){
        antrean.front = baru;
        antrean.rear = baru;
    }else{
        antrean.rear->next = baru;
        antrean.rear = baru;
    }
    return true;
}

// FR07: Proses pesanan paling depan dari antrean -> set DONE -> push ke riwayat -> dequeue
bool prosesPesananBerikutnya(Queue& antrean, Stack& riwayat, Order* head, Order& hasilDiproses){
    if(antrean.front == nullptr){
        return false;
    }

    QueueNode* temp = antrean.front;
    Order pesananDiproses = temp->data;
    pesananDiproses.status = STATUS_DONE;
    pesananDiproses.next = nullptr;

    Order* asli = cariPesananById(head, pesananDiproses.orderId);
    if(asli != nullptr){
        asli->status = STATUS_DONE;
    }

    StackNode* nodeRiwayat = new StackNode;
    nodeRiwayat->data = pesananDiproses;
    nodeRiwayat->next = riwayat.top;
    riwayat.top = nodeRiwayat;

    antrean.front = antrean.front->next;
    if(antrean.front == nullptr){
        antrean.rear = nullptr;
    }
    delete temp;

    hasilDiproses = pesananDiproses;
    return true;
}

// FR08: Tampilkan semua pesanan yang masih berada di antrean
void tampilkanSemuaAntrean(const Queue& antrean){
    if(antrean.front == nullptr){
        cout << "\n[Antrean Kosong]\n\n";
        return;
    }

    QueueNode* curr = antrean.front;
    int no = 1;
    while(curr != nullptr){
        cout << "\n--- Antrean #" << no++ << " ---\n";
        cout << "Order Id:  " << curr->data.orderId << endl;
        cout << "Nama:      " << curr->data.custName << endl;
        cout << "Menu:      " << curr->data.menuName << endl;
        cout << "Jumlah:    " << curr->data.jumlah << endl;
        cout << "Harga:     " << curr->data.harga << endl;
        cout << "Total:     " << curr->data.totalHarga << endl;
        cout << "Status:    " << curr->data.status << endl;
        curr = curr->next;
    }
    cout << "=======================\n\n";
}

int main(){
    Order* head = nullptr;
    Order* tail = nullptr;
    Order* curr = nullptr;
    Queue antrean;
    antrean.front = nullptr;
    antrean.rear = nullptr;
    Stack riwayat;
    riwayat.top = nullptr;
    int id, jumlah, harga;
    string nama, menu, status;
    int cariId = -1;
    int pilih = -1;
    bool inputValid = true;
    tampilkanMenu();
    while(pilih != 0){
        cout << "Pilih Menu: "; cin >> pilih;
        switch (pilih) {
            case 1:
                inputValid = true;
                cout << "\n======== Tambah Pesanan ========\n";
                cout << "Order Id:        ";
                if(!(cin >> id)){
                    cin.clear();
                    inputValid = false;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nama Pelanggan:  ";
                getline(cin, nama);
                cout << "Nama Menu:       ";
                getline(cin, menu);
                cout << "Jumlah:          ";
                if(!(cin >> jumlah)){
                    cin.clear();
                    inputValid = false;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Harga Satuan:    ";
                if(!(cin >> harga)){
                    cin.clear();
                    inputValid = false;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if(inputValid && tambahPesanan(head, tail, id, nama, menu, jumlah, harga)){
                    cout << "\n[Pesanan Berhasil Ditambahkan]\n\n";
                }else{
                    cout << "\n[Data Tidak Valid]\n\n";
                }
                break;
            case 2:
                cout << "\n======== Semua Pesanan ========\n";
                tampilSemuaPesanan(head);
                cout << endl;
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                cout << "\n======== Cari Id ========\n";
                cout << "Cari Id:   "; cin >> cariId;
                curr = cariPesananById(head, cariId);
                if(curr != nullptr){
                    cout << "\n[Id di Temukan]\nc";
                    cout << "Order Id:  " << curr->orderId << endl;
                    cout << "Nama:      " << curr->custName << endl;
                    cout << "Menu:      " << curr->menuName << endl;
                    cout << "Jumlah:    " << curr->jumlah << endl;
                    cout << "Harga:     " << curr->harga << endl;
                    cout << "Total:     " << curr->totalHarga << endl;
                    cout << "Status:    " << curr->status << endl;
                    cout << "===============================\n";
                    cout << endl;
                }else{
                    cout << "\n[Id Tidak Di Temukan]\n\n";
                }
                break;
            case 6:
                cout << "\n======== Tambahkan Antrean ========\n";
                cout << "Cari Id:   "; cin >> cariId;
                curr = cariPesananById(head, cariId);
                if(curr != nullptr){
                    if(curr->status == STATUS_PENDING){
                        curr->status = STATUS_PROCESSING;
                        if(tambahkanAntrean(antrean, *curr)){
                             cout << "\n[Sukses Di Tambahkan]\n\n";
                        }
                    }else{
                        cout << "\n[Tidak Sah]\n\n";
                    }

                }else{
                    cout << "\n[Id Tidak Di Temukan]\n\n";
                }
                break;
            case 7: {
                cout << "\n======== Proses Pesanan (Dapur) ========\n";
                Order pesananSelesai;
                if(prosesPesananBerikutnya(antrean, riwayat, head, pesananSelesai)){
                    cout << "\n[Pesanan Selesai Diproses]\n";
                    cout << "Order Id:  " << pesananSelesai.orderId << endl;
                    cout << "Nama:      " << pesananSelesai.custName << endl;
                    cout << "Menu:      " << pesananSelesai.menuName << endl;
                    cout << "Total:     " << pesananSelesai.totalHarga << endl;
                    cout << "Status:    " << pesananSelesai.status << endl;
                    cout << "========================================\n\n";
                }else{
                    cout << "\n[Antrean Kosong, Tidak Ada Pesanan Diproses]\n\n";
                }
                break;
            }
            case 8:
                cout << "\n======== Semua Antrean ========\n";
                tampilkanSemuaAntrean(antrean);
                break;
            case 9:
                break;
            case 10:
                break;
            case 11:
                break;
            case 14:
                break;
            case 0:
                break;
            default:
                break;
        }
    }
}