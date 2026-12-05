#include <iostream>
#include <string>
using namespace std;

struct Order{
    int orderId;
    string custName;
    string menuName;
    int jumlah;
    int harga;
    string status;
    int totalHarga;
    Order* next;
};

void tambahPesanan(Order*&head, Order*&tail, int orderId, string custName,
    string menuName, int jumlah, int harga){
        Order* baru = new Order; // bikin node baru
        baru->orderId = orderId;
        baru->custName = custName;
        baru->menuName = menuName;
        baru->jumlah = jumlah;
        baru->harga = harga;
        baru->totalHarga = harga*jumlah;
        baru->next = nullptr;
        if(head == nullptr){
            head = baru;
            tail = baru;
        }else{
            tail->next = baru;
            tail = baru;
        }
    }

void tampilkanPesanan(Order* head){
    if(head == nullptr){
        cout << "=== BELUM ADA DATA ===\n\n";
    }else{
        Order* curr = head;
        while(curr != nullptr){
            printf("[%d] | [%s] | [%s] | [%d] | [%d] | ", curr->orderId, curr->custName.c_str(), curr->menuName.c_str(), curr->jumlah, curr->harga);
            printf("TOTAL HARGA Rp: %d\n", curr->totalHarga);
            cout << endl;
            curr = curr->next;
        }
    }
}

int main(){
    Order* head = nullptr;
    Order* tail = nullptr;
    int id, jumlah, harga, totalHarga;
    string name, menu, status;
    int pilihan = -1;
    cout << "\n===== RESTAURANT ORDER MANAGEMENT SYSTEM =====\n";
    cout << " 1. Tambah pesanan baru\n";
    cout << " 2. Tampilkan seluruh pesanan\n";
    cout << " 3. Ubah pesanan (PENDING)\n";
    cout << " 4. Hapus pesanan (PENDING)\n";
    cout << " 5. Cari pesanan berdasarkan ID\n";
    cout << " 6. Masukkan pesanan ke antrean\n";
    cout << " 7. Proses pesanan berikutnya\n";
    cout << " 8. Tampilkan antrean pesanan\n";
    cout << " 9. Tampilkan riwayat penyelesaian\n";
    cout << "10. Batalkan penyelesaian terakhir\n";
    cout << "11. Urutkan berdasarkan nama pelanggan\n";
    cout << "12. Urutkan berdasarkan total harga\n";
    cout << "13. Hitung total pendapatan\n";
    cout << "14. Hitung jumlah pesanan selesai\n";
    cout << " 0. Keluar";
    cout << "\n===============================================\n\n";
    
    while (pilihan != 0) {
        cout << "Pilih Menu: ";
        cin >> pilihan;
        switch (pilihan) {
            case 1:
                cout << "\n=== TAMBAH PESANAN ===\n";
                cout << "Order Id: ";
                cin >> id;
                cin.ignore(); // menghapus buffer
                cout << "Nama: ";
                getline(cin, name); // cara supaya bisa ada spasi
                cout << "Menu: ";
                getline(cin, menu);
                cout << "Jumlah: ";
                cin >> jumlah;
                cout << "Harga: ";
                cin >>  harga;
                tambahPesanan(head, tail, id, name, menu, jumlah, harga);
                printf("=== Id [ %d ] Di Tambahkan ===\n\n", id);     
                break;

            case 2:
                cout << "\n=== TAMPILKAN PESANAN ===\n";
                tampilkanPesanan(head);
            default:
                break;
        }
    }

    return 0;

}

