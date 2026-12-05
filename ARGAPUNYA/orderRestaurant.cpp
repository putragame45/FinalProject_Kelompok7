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

int main(){
    int jumlah;
    cout << "Jumlah Order: ";
    cin >> jumlah;
    Order* head= nullptr;
    Order* tail = nullptr;


    for(int i= 0;i<jumlah;i++){
        Order* baru = new Order;
        baru->next = nullptr;

        cout << "\n===MAX DATA " << jumlah << "===" << endl;
        cout << "DATA KE- " << i+1 << endl;
        cout << "Id: ";
        cin >> baru->orderId;
        cout << "Nama: ";
        cin >> baru->custName;
        cout << "Menu: ";
        cin >> baru->menuName;
        cout<< "Jumlah: ";
        cin >> baru->jumlahMenu;
        cout<< "Harga: ";
        cin >> baru->hargaMenu;
        baru->totalHarga = baru->jumlahMenu * baru->hargaMenu;
        if(head == nullptr){
            head = baru;
            tail = baru;
        }else{
            tail->next = baru;
            tail = baru;
        }
    }

    Order* curr = head;
    int num = 1;
    cout << "\n===CETAK DATA===\n";
    while(curr != nullptr){
        printf("\nDATA KE- %d\n", num++);
        cout << "Order Id: " << curr->orderId << endl;
        cout << "Nama: " <<  curr->custName << endl;
        cout << "Menu: " << curr->menuName << endl;
        cout << "Jumlah: " << curr->jumlahMenu << endl;
        cout << "Harga: " << curr->hargaMenu << endl;
        cout << "Total: Rp" << curr->totalHarga<< endl;
        curr = curr->next;
    }

    curr = head;
    while(curr != nullptr){
        Order* hapus = curr;
        curr = curr->next;
        delete hapus;
    }
    head = nullptr;
    tail = nullptr;
    curr = nullptr;
    return 0;

}

