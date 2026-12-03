#include <iostream>
#include <string>
#include <fstream>
using namespace std;


struct mymusic{ 
    string title;
    string singer;
    string genre;
    int durasi;
    bool favorit;
    mymusic*next;
};
mymusic* head = nullptr;

string convertToMMSS(int durasi){
    int menit = durasi / 60;
    int detik = durasi % 60;

    string mm = (menit < 10 ? "0" + to_string(menit) : to_string(menit));
    string ss = (detik < 10 ? "0" + to_string(detik) : to_string(detik));

    return mm + ":" + ss;
}

mymusic* createNode(string title, string singer, string genre, int durasi, bool favorit){
    mymusic* newsong = new mymusic;
    newsong->title = title;
    newsong->singer = singer;
    newsong->genre = genre;
    newsong->durasi = durasi;
    newsong->favorit = favorit;
    newsong->next = nullptr;
    return newsong;
}

void addsong(string title, string singer, string genre, int durasi, int favorit){
    mymusic* newsong = createNode(title, singer, genre, durasi, favorit);
    if(head == nullptr){
        head = newsong;
        cout << "yeey mYmusic baru!\n";
        return;
    }
    mymusic* temp = head;
    while(temp->next != nullptr){
        temp = temp->next;
    }
    temp->next = newsong;
    cout << "yeey mYmusic baru!\n";
}

void deletsong(string title) {
    if(head == nullptr) {
        cout << "========================\n";
        cout << "Daftar lagu masih kosong, tidak ada yang bisa dihapus!\n";
        cout << "========================\n";
        return;
    }
    
    if(head->title == title) {
        mymusic* temp = head;
        head = head->next;
        cout << "Lagu [" << temp->title << "] berhasil dihapus, yeey!\n( ´ ▽ ` )\n";
        delete temp;
        return;
    }
    
    //nyari lagunya
    mymusic* current = head;
    mymusic* previous = nullptr;
    
    while(current != nullptr && current->title != title) {
        previous = current;
        current = current->next;
    }
    
    //kalo gak ketemu
    if(current == nullptr) {
        cout << "========================\n";
        cout << "Yahh, lagu [" << title << "] gak ketemu...\n(。･´д`･。)\n";
        cout << "========================\n";
        return;
    }
    
    //kalo ketemu atau current->title == title
    previous->next = current->next;
    cout << "Lagu [" << current->title << "] berhasil dihapus, yeey!\n( ´ ▽ ` )\n";;
    delete current;
}

void deleteAll() {
    if(head == nullptr){
        cout << "========================\n";
        cout << "Daftar lagu masih kosong, tidak ada yang bisa dihapus!\n";
        cout << "========================\n";
        return;
    }
    
    while(head != nullptr){
        mymusic* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "========================\n";
    cout << "Semua lagu di myMusic sudah di hapus!\n";
    cout << "========================\n";
}

void displayAll() {
    if(head == nullptr){
        cout << "========================\n";
        cout << "mYmusic masih kosong, ayo tambahkan lagu!\n";
        cout << "========================\n";
        return;
    }
    
    cout << "\n=== Daftar lagu mYmusic gueh ===\n";
    mymusic* temp = head;
    int count = 1; //buat dijadiin number bulleting
    
    while(temp != nullptr) {
        cout << count << ". " << temp->title << " - " << temp->singer << endl;
        cout << "   Genre: " << temp->genre << " | Durasi: " << convertToMMSS(temp->durasi);
        cout << " | Favorit: " << (temp->favorit ? "Ya" : "Tidak") << endl;
        temp = temp->next;
        count++;
    }
    cout << "========================\n";
}

mymusic* createFavMusic(){
    mymusic* favHead = nullptr;
    mymusic* favTail = nullptr;
    mymusic* temp = head;

    while(temp != nullptr){
        if(temp -> favorit == true){
            mymusic* newFav = new mymusic;
            newFav -> title = temp -> title;
            newFav -> singer = temp -> singer;
            newFav -> genre = temp -> genre;
            newFav -> durasi = temp -> durasi;
            newFav -> favorit = temp -> favorit;
            newFav -> next = nullptr;

            if (favHead == nullptr){
                favHead = newFav;
                favTail = newFav;
            }
            else{
                favTail -> next = newFav;
                favTail = newFav;
            }
        }
        temp = temp -> next;
    }
    return favHead;
}

void findByArtist(mymusic* head, string singer) {
    mymusic* temp = head;
    bool found = false;

    cout << endl;

    if(head == nullptr){
        cout << "========================\n";
        cout << "mYmusic masih kosong, ayo tambahkan lagu!\n";
        cout << "========================\n";
        return;
    }

    while (temp != nullptr) {
        if (temp->singer == singer) {
            if (!found) {
                cout << "========================\n";
                cout << "Lagu dari penyanyi \"" << singer << "\":\n";
                found = true;
            }
            cout << "- " << temp->title << endl
            << "Genre: " << temp -> genre << " | Durasi: " << convertToMMSS(temp->durasi) << " | Favorit: " << (temp -> favorit ? "Ya" : "Tidak") << endl;
        }
        temp = temp->next;
    }
    cout << "========================\n";

    if (!found) {
        cout << "Lagu dari penyanyi " << singer << " tidak ditemukan." << endl;
        cout << "========================\n";
    }
}

void findByGenre(mymusic* head, string genre) {
    mymusic* temp = head;
    bool found = false;

    cout << endl;

    if(head == nullptr){
        cout << "========================\n";
        cout << "mYmusic masih kosong, ayo tambahkan lagu!\n";
        cout << "========================\n";
        return;
    }

    while (temp != nullptr) {
        if (temp->genre == genre) {
            if (!found) {
                cout << "========================\n";
                cout << "Lagu dengan genre \"" << genre << "\":\n";
                found = true;
            }
            cout << "- " << temp->title << endl
            << "Penyanyi: " << temp -> singer << " | Durasi: " << convertToMMSS(temp->durasi) << " | Favorit: " << (temp -> favorit ? "Ya" : "Tidak") << endl;
        }
        temp = temp->next;
    }
    cout << "========================\n";

    if (!found) {
        cout << "Lagu dengan genre " << genre << " tidak ditemukan." << endl;
        cout << "========================\n";
    }
}

void displayFavOnly() {
    if (head == nullptr) {
        cout << "========================\n";
        cout << "mYmusic masih kosong, ayo tambahkan lagu!\n";
        cout << "========================\n";
        return;
    }

    mymusic* temp = head;
    bool found = false;

    cout << "\n==== Daftar Lagu Favorit ====\n";

    while (temp != nullptr) {
        if (temp->favorit == true) {
            cout << "- " << temp->title << " - " << temp->singer << endl;
            cout << "Genre: " << temp -> genre << " | Durasi: " << convertToMMSS(temp -> durasi) << endl;
            found = true;
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "========================\n";
        cout << "Tidak ada lagu favorit.\n(。･´д`･。)\n";
    }

    cout << "========================\n";
}

void sortByTitle(){
    if (head == nullptr || head -> next == nullptr){
        cout << "========================\n";
        cout << "Ayo tambahkan lagu!\n";
        cout << "========================\n";
        return;
    }
    const int max_songs = 20;
    mymusic songs[max_songs];
    mymusic* temp = head;
    int count = 0;
    
    while (temp != nullptr && count < max_songs){
        songs[count].title = temp->title;
        songs[count].singer = temp->singer;
        songs[count].genre = temp->genre;
        songs[count].durasi = temp->durasi;
        songs[count].favorit = temp->favorit;
        count++;
        temp = temp->next;
    }
    for(int i = 0; i < count - 1; i++){
        int min_idx = i;
        for(int j = i; j < count; j++){
            if(songs[j].title < songs[min_idx].title){
                min_idx = j;
            }
        }
        mymusic swapTemp = songs[i];
        songs[i] = songs[min_idx];
        songs[min_idx] = swapTemp;
    }
    temp = head;
    for(int i = 0; i < count; i++){
        temp->title = songs[i].title;
        temp->singer = songs[i].singer;
        temp->genre = songs[i].genre;
        temp->durasi = songs[i].durasi;
        temp->favorit = songs[i].favorit;
        temp = temp->next;
    }
    cout << "========================\n";
    cout << "Yey mYmusic telah diurutkan berdasarkan judul!\n(ﾉ≧∀≦)ﾉ\n";
    cout << "========================\n";
}

void saveToFile() {
    if (head == nullptr) {
        cout << "========================\n";
        cout << "mYmusic masih kosong, ayo tambahkan lagu!\n";
        cout << "========================\n";
        return;
    }

    ofstream file("mymusic.txt");

    if (!file.is_open()) {
        cout << "Gagal membuka file!\n";
        return;
    }

    mymusic* temp = head;
    int index = 1;

    while (temp != nullptr) {

        file << "Lagu " << index << ":\n";
        file << "- Judul: " << temp->title << "\n";
        file << "- Penyanyi: " << temp->singer << "\n";
        file << "- Genre: " << temp->genre << "\n";
        file << "- Durasi: " << convertToMMSS(temp->durasi) << "\n";
        file << "- Favorit: " << (temp->favorit ? "Ya" : "Tidak") << "\n\n";

        temp = temp->next;
        index++;
    }

    file.close();
    cout << "========================\n";
    cout << "Data lagu berhasil disimpan dalam format rapi!\nヽ(〃＾▽＾〃)ﾉ\n";
    cout << "========================\n";
}


int main () {
    string title, singer, genre;
    int durasi;
    int choice;
    bool favorit;
    
    do {
    cout << "\n=== mYmusic Player ===\n";
    cout << "1. Tambah Lagu Baru\n";
    cout << "2. Hapus Lagu\n";
    cout << "3. Hapus Semua Lagu\n";
    cout << "4. Tampilkan Semua Lagu\n";
    cout << "5. Tampilkan Lagu Favorit\n";
    cout << "6. Tampilkan Lagu Berdasarkan Artis\n";
    cout << "7. Tampilkan Lagu Berdasarkan Genre\n";
    cout << "8. Urutkan Lagu Berdasarkan Judul\n";
    cout << "9. Simpan ke File\n";
    cout << "10. Keluar\n";
    cout << "Pilihan Anda: ";
    cin >> choice;
    cin.ignore();

    switch (choice){
        case 1: { //menambahkan lagu
            cout << "Judul lagu: ";
            getline(cin, title);
            cout << "Penyanyi: ";
            getline(cin, singer);
            cout << "Genre: ";
            getline(cin, genre);
            cout << "Durasi (detik): ";
            cin >> durasi;
            cin.ignore();
            cout << "Tambah ke favorit? (YES = 1 | NO = 0): ";
            cin >> favorit;
            cin.ignore();
            addsong(title, singer, genre, durasi, favorit);
            break;
        }
        case 2: { //menghapus lagu
            cout << "Judul lagu yang ingin dihapus: ";
            getline(cin, title);
            cout << endl;
            deletsong(title);
            break;
        }
        case 3: { //menghapus semua lagu 
            cout << endl;
            deleteAll();
            break;
        }
        case 4: { //menampilkan semua lagu
            cout << endl;
            displayAll();
            break;
        }
        case 5: {
            cout << endl;
            displayFavOnly();
            break;
        }
         case 6: {
            cout << "Masukkan nama penyanyi: ";
            getline(cin, singer);
            findByArtist(head, singer);
            break;
        }
        case 7: {
            cout << "Masukkan genre: ";
            getline(cin, genre);
            findByGenre(head, genre);
            break;
        }
        case 8: {
            cout << endl;
            sortByTitle();
            break;
        }
        case 9: {
            cout << endl;
            saveToFile();
            break;
        }
        default:
        cout << endl;
        cout << "Perintah tidak dikenali\n";
        break;
    }
    }
    while(choice != 10);

    
    return 0;
}