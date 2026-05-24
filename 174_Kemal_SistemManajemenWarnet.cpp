#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// STRUCT MEMBER (STRUCT + POINTER + LINKED LIST)
struct Member {
    int id;
    string username;
    int saldo;
    int totalJam;

    Member* next;
};

Member* head = NULL;

// HASH TABLE
const int HASH_SIZE = 10;
Member* hashTable[HASH_SIZE];

// QUEUE
struct QueueNode {
    string username;
    QueueNode* next;
};

QueueNode* frontQueue = NULL;
QueueNode* rearQueue = NULL;

// STACK
struct StackNode {
    string transaksi;
    StackNode* next;
};

StackNode* topStack = NULL;

// BST
struct TreeNode {
    Member data;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* root = NULL;

// GRAPH
const int MAX_PC = 5;
int graph[MAX_PC][MAX_PC];

// HASH FUNCTION
int hashFunction(string username) {
    int sum = 0;

    for (int i = 0; i < username.length(); i++) {
        sum += username[i];
    }

    return sum % HASH_SIZE;
}

// INSERT HASH TABLE
void insertHash(Member* data) {
    int index = hashFunction(data->username);

    data->next = hashTable[index];
    hashTable[index] = data;
}

// BST INSERT
TreeNode* insertBST(TreeNode* root, Member data) {
    if (root == NULL) {
        TreeNode* baru = new TreeNode();

        baru->data = data;
        baru->left = NULL;
        baru->right = NULL;

        return baru;
    }

    if (data.id < root->data.id) {
        root->left = insertBST(root->left, data);
    }
    else {
        root->right = insertBST(root->right, data);
    }

    return root;
}

// BST INORDER (RECURSIVE)
void inorder(TreeNode* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);

    cout << "ID        : " << root->data.id << endl;
    cout << "Username  : " << root->data.username << endl;
    cout << "Saldo     : " << root->data.saldo << endl;
    cout << "Total Jam : " << root->data.totalJam << endl;
    cout << "------------------------" << endl;

    inorder(root->right);
}

// TAMBAH MEMBER
void tambahMember() {
    Member* baru = new Member();

    cout << "\n=== TAMBAH MEMBER ===\n";
    cout << "ID        : ";
    cin >> baru->id;

    cout << "Username  : ";
    cin >> baru->username;

    cout << "Saldo     : ";
    cin >> baru->saldo;

    baru->totalJam = 0;
    baru->next = NULL;

    if (head == NULL) {
        head = baru;
    }
    else {
        Member* temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = baru;
    }

    insertHash(baru);

    root = insertBST(root, *baru);

    cout << "\nMember berhasil ditambahkan!\n";
}

// TAMPIL MEMBER
void tampilMember() {
    if (head == NULL) {
        cout << "\nData kosong!\n";
        return;
    }

    Member* temp = head;

    cout << "\n=== DATA MEMBER ===\n";

    while (temp != NULL) {
        cout << "ID        : " << temp->id << endl;
        cout << "Username  : " << temp->username << endl;
        cout << "Saldo     : " << temp->saldo << endl;
        cout << "Total Jam : " << temp->totalJam << endl;
        cout << "----------------------\n";

        temp = temp->next;
    }
}

// SEARCHING MEMBER
Member* cariMember(string username) {
    Member* temp = head;

    while (temp != NULL) {
        if (temp->username == username) {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

// LOGIN MEMBER
void loginMember() {
    string username;

    cout << "\n=== LOGIN MEMBER ===\n";
    cout << "Username : ";
    cin >> username;

    int index = hashFunction(username);

    Member* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->username == username) {
            cout << "\nLogin berhasil!\n";
            cout << "Saldo : " << temp->saldo << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "\nMember tidak ditemukan!\n";
}

// QUEUE ENQUEUE
void enqueue() {
    QueueNode* baru = new QueueNode();

    cout << "\n=== TAMBAH ANTRIAN ===\n";
    cout << "Username : ";
    cin >> baru->username;

    baru->next = NULL;

    if (rearQueue == NULL) {
        frontQueue = rearQueue = baru;
    }
    else {
        rearQueue->next = baru;
        rearQueue = baru;
    }

    cout << "\nMasuk antrian!\n";
}

// QUEUE DEQUEUE
void dequeue() {
    if (frontQueue == NULL) {
        cout << "\nAntrian kosong!\n";
        return;
    }

    QueueNode* hapus = frontQueue;

    cout << "\n" << hapus->username
         << " dipanggil menuju PC.\n";

    frontQueue = frontQueue->next;

    if (frontQueue == NULL) {
        rearQueue = NULL;
    }

    delete hapus;
}

// TAMPIL QUEUE
void tampilQueue() {
    if (frontQueue == NULL) {
        cout << "\nAntrian kosong!\n";
        return;
    }

    QueueNode* temp = frontQueue;
    int no = 1;

    cout << "\n=== DAFTAR ANTRIAN ===\n";

    while (temp != NULL) {
        cout << no++ << ". "
             << temp->username << endl;

        temp = temp->next;
    }
}

// STACK PUSH
void pushTransaksi(string teks) {
    StackNode* baru = new StackNode();

    baru->transaksi = teks;
    baru->next = topStack;

    topStack = baru;
}

// STACK POP
void popTransaksi() {
    if (topStack == NULL) {
        cout << "\nRiwayat kosong!\n";
        return;
    }

    StackNode* hapus = topStack;

    cout << "\nUndo transaksi : "
         << hapus->transaksi << endl;

    topStack = topStack->next;

    delete hapus;
}

// TAMPIL STACK
void tampilStack() {
    if (topStack == NULL) {
        cout << "\nRiwayat kosong!\n";
        return;
    }

    StackNode* temp = topStack;

    cout << "\n=== RIWAYAT TRANSAKSI ===\n";

    while (temp != NULL) {
        cout << "- "
             << temp->transaksi << endl;

        temp = temp->next;
    }
}

// TOP UP SALDO
void topUpSaldo() {
    string username;
    int jumlah;

    cout << "\n=== TOP UP SALDO ===\n";
    cout << "Username : ";
    cin >> username;

    Member* member = cariMember(username);

    if (member == NULL) {
        cout << "\nMember tidak ditemukan!\n";
        return;
    }

    cout << "Jumlah   : ";
    cin >> jumlah;

    member->saldo += jumlah;

    string teks = "Top Up " + username;

    pushTransaksi(teks);

    cout << "\nTop up berhasil!\n";
}

// GUNAKAN PC
void gunakanPC() {
    string username;
    int jam;

    cout << "\n=== GUNAKAN PC ===\n";
    cout << "Username : ";
    cin >> username;

    Member* member = cariMember(username);

    if (member == NULL) {
        cout << "\nMember tidak ditemukan!\n";
        return;
    }

    cout << "Jumlah Jam : ";
    cin >> jam;

    int biaya = jam * 5000;

    if (member->saldo < biaya) {
        cout << "\nSaldo tidak cukup!\n";
        return;
    }

    member->saldo -= biaya;
    member->totalJam += jam;

    string teks = "Main PC " + username;

    pushTransaksi(teks);

    cout << "\nBerhasil menggunakan PC!\n";
}

// SORTING MEMBER (BUBBLE SORT)
void sortingMember() {
    if (head == NULL) {
        return;
    }

    bool tukar;

    do {
        tukar = false;

        Member* temp = head;

        while (temp->next != NULL) {

            if (temp->totalJam <
                temp->next->totalJam) {

                int tempId = temp->id;
                temp->id = temp->next->id;
                temp->next->id = tempId;

                string tempUser = temp->username;
                temp->username = temp->next->username;
                temp->next->username = tempUser;

                int tempSaldo = temp->saldo;
                temp->saldo = temp->next->saldo;
                temp->next->saldo = tempSaldo;

                int tempJam = temp->totalJam;
                temp->totalJam = temp->next->totalJam;
                temp->next->totalJam = tempJam;

                tukar = true;
            }

            temp = temp->next;
        }

    } while (tukar);
}

// TAMPIL RANKING
void tampilRanking() {
    sortingMember();

    Member* temp = head;
    int rank = 1;

    cout << "\n=== RANKING MEMBER ===\n";

    while (temp != NULL) {
        cout << rank++ << ". "
             << temp->username
             << " - "
             << temp->totalJam
             << " jam\n";

        temp = temp->next;
    }
}

// GRAPH
void tambahKoneksi() {
    int a, b;

    cout << "\n=== TAMBAH KONEKSI ===\n";
    cout << "PC Asal  : ";
    cin >> a;

    cout << "PC Tujuan: ";
    cin >> b;

    graph[a][b] = 1;
    graph[b][a] = 1;

    cout << "\nKoneksi berhasil!\n";
}

// TAMPIL GRAPH
void tampilGraph() {
    cout << "\n=== GRAPH JARINGAN ===\n";

    for (int i = 0; i < MAX_PC; i++) {

        for (int j = 0; j < MAX_PC; j++) {
            cout << graph[i][j] << " ";
        }

        cout << endl;
    }
}

// SIMPAN DATA
void simpanData() {
    ofstream file("member.txt");

    Member* temp = head;

    while (temp != NULL) {
        file << temp->id << " "
             << temp->username << " "
             << temp->saldo << " "
             << temp->totalJam << endl;

        temp = temp->next;
    }

    file.close();

    cout << "\nData berhasil disimpan!\n";
}

// LOAD DATA
void loadData() {
    ifstream file("member.txt");

    while (!file.eof()) {

        Member* baru = new Member();

        file >> baru->id
             >> baru->username
             >> baru->saldo
             >> baru->totalJam;

        if (file.fail()) {
            delete baru;
            break;
        }

        baru->next = NULL;

        if (head == NULL) {
            head = baru;
        }
        else {
            Member* temp = head;

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = baru;
        }

        insertHash(baru);

        root = insertBST(root, *baru);
    }

    file.close();

    cout << "\nData berhasil dimuat!\n";
}

// MENU MEMBER
void menuMember() {
    int pilih;

    do {
        cout << "\n=== KELOLA MEMBER ===\n";
        cout << "1. Tambah Member\n";
        cout << "2. Tampilkan Member\n";
        cout << "3. Cari Member\n";
        cout << "4. Login Member\n";
        cout << "5. Tampilkan BST\n";
        cout << "0. Kembali\n";

        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih) {

            case 1:
                tambahMember();
                break;

            case 2:
                tampilMember();
                break;

            case 3: {
                string username;

                cout << "Username : ";
                cin >> username;

                Member* hasil =
                    cariMember(username);

                if (hasil != NULL) {
                    cout << "\nMember ditemukan!\n";
                    cout << "ID : "
                         << hasil->id << endl;
                }
                else {
                    cout << "\nTidak ditemukan!\n";
                }

                break;
            }

            case 4:
                loginMember();
                break;

            case 5:
                inorder(root);
                break;
        }

    } while (pilih != 0);
}

// MENU QUEUE
void menuQueue() {
    int pilih;

    do {
        cout << "\n=== ANTRIAN WARNET ===\n";
        cout << "1. Tambah Antrian\n";
        cout << "2. Panggil Antrian\n";
        cout << "3. Tampilkan Antrian\n";
        cout << "0. Kembali\n";

        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih) {

            case 1:
                enqueue();
                break;

            case 2:
                dequeue();
                break;

            case 3:
                tampilQueue();
                break;
        }

    } while (pilih != 0);
}

// MENU TRANSAKSI
void menuTransaksi() {
    int pilih;

    do {
        cout << "\n=== TRANSAKSI ===\n";
        cout << "1. Top Up Saldo\n";
        cout << "2. Gunakan PC\n";
        cout << "3. Riwayat Transaksi\n";
        cout << "4. Undo Transaksi\n";
        cout << "0. Kembali\n";

        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih) {

            case 1:
                topUpSaldo();
                break;

            case 2:
                gunakanPC();
                break;

            case 3:
                tampilStack();
                break;

            case 4:
                popTransaksi();
                break;
        }

    } while (pilih != 0);
}

// MENU GRAPH
void menuGraph() {
    int pilih;

    do {
        cout << "\n=== GRAPH JARINGAN ===\n";
        cout << "1. Tambah Koneksi\n";
        cout << "2. Tampilkan Graph\n";
        cout << "0. Kembali\n";

        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih) {

            case 1:
                tambahKoneksi();
                break;

            case 2:
                tampilGraph();
                break;
        }

    } while (pilih != 0);
}

// MAIN
int main() {

    for (int i = 0; i < HASH_SIZE; i++) {
        hashTable[i] = NULL;
    }

    for (int i = 0; i < MAX_PC; i++) {

        for (int j = 0; j < MAX_PC; j++) {
            graph[i][j] = 0;
        }
    }

    int pilih;

    do {
        cout << "\n===============================\n";
        cout << " SISTEM MANAJEMEN WARNET\n";
        cout << "===============================\n";

        cout << "1. Kelola Member\n";
        cout << "2. Antrian Warnet\n";
        cout << "3. Transaksi\n";
        cout << "4. Ranking Member\n";
        cout << "5. Graph Jaringan\n";
        cout << "6. Simpan Data\n";
        cout << "7. Load Data\n";
        cout << "0. Exit\n";

        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih) {

            case 1:
                menuMember();
                break;

            case 2:
                menuQueue();
                break;

            case 3:
                menuTransaksi();
                break;

            case 4:
                tampilRanking();
                break;

            case 5:
                menuGraph();
                break;

            case 6:
                simpanData();
                break;

            case 7:
                loadData();
                break;
        }

    } while (pilih != 0);

    cout << "\nProgram selesai.\n";

    return 0;
}