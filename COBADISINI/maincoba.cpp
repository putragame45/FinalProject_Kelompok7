#include <iostream>
#include <string>
using namespace std;

struct Order {
    int orderId;
    string nama;
    string namaMenu;
    int jumlah;
    int harga;
    int totalHarga;
    string status;
    Order* next; // menyimpan alamat struct
};


int main(){
    cout << "=== Warung Keputih ===\n";
    cout << ". TAMBAH ORDERAN\n";
    cout << ". Edit Orderan\n";
    cout << ". Hapus Orderan\n";
    cout << ". Cari Id Orderan\n";
    cout << ". TAMBAHKAN KE ANTREAN\n";
    cout << ". PROSES ORDERAN TERBARU\n";
    cout << ". Undo Pesanan Terakhir\n";
    cout << ". Cetak Orderan\n";
    cout << ". Cetak Antrean\n";
    cout << ". Cetak History Orderan\n";
    cout << ". "
}