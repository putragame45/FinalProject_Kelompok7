#include <iostream>
#include <string>
using namespace std;

const string STATUS_PENDING = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE = "DONE";

struct Atribut {
    int laundryId;
    string custName;
    string serviceType;
    float weight;
    int hargaKg;
    float totalHarga;
    string status;
    Atribut *next;
};

struct QueueNode {
    Atribut data;
    QueueNode* next;
};
struct Antrean {
    QueueNode* head;
    QueueNode* tail;
};
struct StackNode {
    Atribut Data;
    StackNode* next;
};
struct Riwayat {
    StackNode* top;
};

void tampilkanMenu(){
    cout << "\n=== Laundry Mama ===\n";
    cout << "01.    Tambahkan Transaksi Laundry\n";
    cout << "02.    Cetak Semua Transaksi\n";
    cout << "03.    Edit Transaksi [Khusus PENDING]\n";
    cout << "04.    Hapus Transaksi [Khusus PENDING]\n";
    cout << "05.    Cari Id Transaksi\n";
    cout << "06.    Tambahkan Ke Antrean\n";
    cout << "07.    Proses Laundry hingga Selesai\n";
    cout << "08.    Cetak semua Antrean\n";
    cout << "09.    Cetak History Transaksi\n";
    cout << "10.    Tambahkan Ulang Laundry Terakhir ke Antrean\n";
    cout << "11.    Urutkan Data [By Weight]\n";
    cout << "12.    Urutkan Data [by Biaya Total]\n";
    cout << "13.    Hitung Total Berat Laundry\n";
    cout << "14.    Hitung Total Pendapatan Laundry\n";
    cout << "00.    Keluar\n";
    cout << "======================\n";
}

// FR01
bool tambahLaundry(Atribut*&head, Atribut*&tail,  int Id, string custName, string type, float berat, int harga){
    Atribut* curr = head;
    while (curr != nullptr) {
        if(curr->laundryId == Id){
            return false;
        }
        curr = curr->next;
    }

    Atribut* baru = new Atribut;
    baru->laundryId = Id;
    baru->custName = custName;
    baru->serviceType = type;
    baru->weight = berat;
    baru->hargaKg = harga;
    baru->status = STATUS_PENDING;
    baru->totalHarga = baru->weight * baru->hargaKg;
    baru->next = nullptr;
    if(head == nullptr){
        head = baru;
        tail = baru;
    }else{
        tail->next =  baru;
        tail = baru;
    }
    return true;
}
// FR02
void tampilSemuaTransaksi(Atribut* head){
    Atribut* curr = head;
    while(curr != nullptr){
        cout << "Order ID:      " << curr->laundryId << endl;
        cout << "Cust Name:     " << curr->custName << endl;
        cout << "Service Type:  " << curr->serviceType << endl;
        cout << "Weight:        " << curr->weight << " Kg" << endl;
        cout << "Harga:         Rp" << curr->hargaKg << endl;
        cout << "Total:         Rp" << curr->totalHarga << endl;
        cout << "Status:        " << curr->status << endl;
        cout << "================";
        cout << endl;
        curr = curr->next; 
    }
}
// FR03
bool editTransaksi(Atribut* head,int Id, string nama ,string typeBaru, float beratBaru, int hargaBaru){
    Atribut* curr = head;
    while(curr != nullptr){
        if(curr->laundryId == Id){
            if(curr->status == STATUS_PENDING){
                curr->custName = nama;
                curr->serviceType = typeBaru;
                curr->weight =  beratBaru;
                curr->hargaKg = hargaBaru;
                curr->totalHarga = curr->weight * curr->hargaKg;
                return true;
            }
        }
        curr = curr->next;
    }
    return false;
}
// FRO5
Atribut* cariById(Atribut* head, int Id){
    Atribut* curr = head;
    while (curr != nullptr) {
        if(curr->laundryId == Id){
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}


int main(){
    Atribut* head = nullptr;
    Atribut* tail = nullptr;
    Atribut* curr = nullptr;
    Antrean queue;
    queue.head = nullptr;
    queue.tail = nullptr;
    Riwayat stack;
    stack.top = nullptr;
    int id, harga;
    float berat, total;
    string nama, type, status;
    int pilih_menu = -1;
    tampilkanMenu();
    while (pilih_menu != 0) {
        cout << "Pilih Menu: ";
        cin >> pilih_menu;
        switch (pilih_menu) {
            case 1:
                cout << "\n===Tambahkan Transaksi Laundry===\n";
                cout << "Laundry ID:    "; cin >> id; cin.ignore();
                cout << "Customer Name: "; getline(cin, nama);
                cout << "Service Type:  "; getline(cin, type);
                cout << "Berat:         "; cin >> berat; 
                cout << "Harga/kg:      "; cin >> harga;
                if(tambahLaundry(head, tail, id, nama, type, berat, harga)==true){
                    cout << "\n[SUKSES DI TAMBAHKAN]\n";
                }else{
                    cout << "\n[GAGAL]\n";
                    cout << "[ID SUDAH ADA]\n";
                }
                cout << endl;
                break;
            case 2:
                cout << "\n===Tampilkan Transaksi===\n";
                if(head == nullptr){
                    cout << "\n[TRANSAKSI KOSONG]\n\n";
                }else{
                    tampilSemuaTransaksi(head);
                    cout << "\n[DI TAMPILKAN SEMUA]\n\n";
                }
                break;
            case 3:
                cout << "\n===Edit Transaksi===\n";
                int cariId;
                cout << "Cari Id: "; cin >> cariId;
                curr = cariById(head, cariId);
                if(curr != nullptr){
                    if(curr->status == STATUS_PENDING){
                        cin.ignore();
                        cout << "Customer Name: "; getline(cin, nama);
                        cout << "Service Type:  "; getline(cin, type);
                        cout << "Berat:         "; cin >> berat; 
                        cout << "Harga/kg:      "; cin >> harga;
                        if(editTransaksi(head, cariId, nama, type, berat, harga)){
                            cout << "\n[DI EDIT]\n\n";
                        }
                        else{
                             cout << "\n[GAGAL]\n\n";
                        }
                        
                    }else{
                        cout << "\n[STATUS HARUS PENDING]\n\n";
                    }
                }else{
                    cout << "\n[ID TIDAK DI TEMUKAN]\n\n";
                }
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                break;
            case 9:
                break;
            case 10:
                break;
            case 11:
                break;
            case 12:
                break;
            case 13:
                break;
            case 14:
                break;
            case 0:
                cout << "\n[ANDA KELUAR]\n\n";
                break;
            default:
                break;
        }

    }

    return 0;
}

