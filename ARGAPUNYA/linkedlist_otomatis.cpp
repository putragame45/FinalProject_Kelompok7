#include <iostream>
#include <string>
using namespace std;

struct Produk{
    string nama;
    int jumlah;
    int harga;
    Produk* next;
};

int main(){
    int jumlah;
    cout << "Jumlah Produk: ";
    cin >> jumlah;
    Produk* head = nullptr;
    Produk* tail = nullptr;
    for(int i=0;i< jumlah;i++){
        Produk* baru = new Produk;
        baru->next = nullptr;
        printf("MAX DATA [%d]\n" ,jumlah);
        printf("\n===DATA KE- [%d]===\n", i+1);
        cout << "Nama: ";
        cin >> baru->nama;
        cout << "Jumlah: ";
        cin >> baru->jumlah;
        cout << "Harga: ";
        cin >> baru->harga;
        
        if(head==nullptr){
            head= baru;
            tail= baru;
        }else{
            tail->next = baru;
            tail = baru;
        }

    }
    cout << "\n===CETAK DATA===\n";
    Produk* curr = head;
    int num = 1;
    while (curr != nullptr) {
        printf("\n===DATA KE- %d===\n", num++);
        cout << "Nama: " << curr->nama << endl;
        cout << "Jumlah: " << curr->jumlah << endl;
        cout << "Harga: " << curr->harga << endl;
        curr = curr->next;
    }


    curr = head;
    while (curr != nullptr) {
        Produk* hapus = curr;
        curr = curr->next;
        delete hapus;
    }
    head = nullptr;
    tail = nullptr;
    curr = nullptr;
    return 0;
}

