#include <iostream>
#include <string>
using namespace std;

struct Buku{
    int id;
    string judul;
    Buku* next; // untuk menghubungkan
};

struct QueueNode {
    Buku data;
    QueueNode* next;
};

struct Queue {
    QueueNode* head;
    QueueNode* tail;  
};

int main(){
    int n = 3;
    Buku* head = nullptr;
    Buku* tail = nullptr;
    for(int i = 0;i<3;i++){
        Buku* baru = new Buku;
        cout << "NODE- " << i+1 << endl;
        cout << "Id: ";
        cin >> baru->id;
        cout << "Judul: ";
        cin >>baru->judul;
        cout << endl;
        baru->next = nullptr;
        if(head == nullptr){
            head = baru;
            tail = baru;
        }else{
            tail->next = baru;
            tail = baru;
        }
    }

    Queue antrean;
    antrean.head = nullptr;
    antrean.tail = nullptr;
    int id;
    cout << "Cari id: "; cin >> id;
    
    Buku* ditemukan = nullptr;
    Buku* curr = head;
    while(curr != nullptr){
        if(curr->id == id){
            ditemukan = curr;
            break;
        }
        curr = curr->next;
    }
    if(ditemukan != nullptr){
        QueueNode* simpan = new QueueNode;
        simpan->data = *ditemukan;
        simpan->data.next = nullptr; // putus rantai node
        simpan->next = nullptr;
        if(antrean.head == nullptr){
            antrean.head = simpan;
            antrean.tail = simpan;
        }else{
            antrean.tail->next = simpan;
            antrean.tail = simpan;
        }

    }else{
        cout << "Tidak ada";
    }



}
