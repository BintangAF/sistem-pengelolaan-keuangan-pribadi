#include <iostream>
using namespace std;

const int HASH_SIZE = 20;

struct Category {
    int id;
    string name;
    Category* next;
};

struct HashNode {
    Category* category;
    HashNode* next;
};

struct HashTable {
    HashNode* slots[HASH_SIZE];
};

struct Asset {
    int id;
    string name;
    double amount;     
    Asset* next;
    Asset* prev;
};

struct Transaction {
    int id;
    string description;
    double amount;
    string type; // "income" atau "expense"
    string tanggal;
    Asset* asset;
    Category* category;
    Transaction* next;
    Transaction* prev;
};

// Queue
struct Scheduler {
    string description;
    double amount;
    string type; // "income" atau "expense"
    string tanggal;
    Category* category;
    Scheduler* next;
    Scheduler* prev;
};

// ===================== BST NODE =====================
struct BSTNode {
    string tanggal;       
    Transaction* transaction;
    BSTNode* left;
    BSTNode* right;
};

// ===================== GRAPH =====================
// Edge: merepresentasikan satu transfer dari aset A ke aset B
struct GraphEdge {
    Asset* to;          // aset tujuan transfer
    double amount;      
    string tanggal;     
    GraphEdge* next;    // linked list edge berikutnya
};

struct GraphVertex {
    Asset* asset;           
    GraphEdge* edges;       // linked list semua edge keluar dari vertex ini
    GraphVertex* next;      
};

struct Graph {
    GraphVertex* head;  
};

int isTransactionEmpty(int count);
Transaction* addTransaction(Asset* activeAsset, int &transactionCount, const string &description, double amount, const string &date, const string &type, Category* category, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction);
void showActiveTransaction(Transaction* activeTransaction, int transactionCount);
void showTransactionsById(Transaction* headTransaction, int transactionCount);
void deleteTransaction(Asset* &activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction, BSTNode* &bstRoot);
void deleteTransactionsAsset(Asset* &activeAsset, int &transactionCount, Transaction* &headTransaction, Transaction* &tailTransaction, BSTNode* &bstRoot);
void undoTransaction(Asset* &activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction, BSTNode* &bstRoot);
void nextTransaction(Transaction* &activeTransaction, Asset* &activeAsset);
void prevTransaction(Transaction* &activeTransaction, Asset* &activeAsset);
void setActiveAsset(Transaction* activeTransaction, Asset* &activeAsset);

int isAssetEmpty(int count);
void addAsset(Asset* &headAsset, Asset* &tailAsset, int &assetCount, const string &name, Asset* &activeAsset);
Asset* findAsset(Asset* headAsset, const string &name);
void showAnAsset(Asset* activeAsset, Transaction* headTransaction);
void showAllAssets(Asset* headAsset, int assetCount, Transaction* headTransaction);
void deleteAsset(Asset* &headAsset, Asset* &tailAsset, int &assetCount, Asset* &activeAsset, int &transactionCount, Transaction* &headTransaction, Transaction* &tailTransaction, Transaction* &activeTransaction, BSTNode* &bstRoot, Graph &g);
double calculateAssetBalance(Asset* asset, Transaction* headTransaction);
double calculateTotalAssetsBalance(Asset* currentAsset, Asset* startAsset, Transaction* headTransaction);
void nextAsset(Asset* &activeAsset, Transaction* &activeTransaction, Transaction* headTransaction);
void prevAsset(Asset* &activeAsset, Transaction* &activeTransaction, Transaction* headTransaction);
void setActiveTransaction(Asset* &activeAsset, Transaction* &activeTransaction, Transaction* headTransaction);
double recursiveBalance(Asset* current, Asset* start, Transaction* headTransaction, bool isFirst);

int isCategoryEmpty(int count);
Category* addCategory(Category* &headCategory, int &categoryCount, const string &name);
Category* findCategory(Category* headCategory, const string &name);

void initHashTable(HashTable &ht);
int hashFunction(const string &name);
void hashInsert(HashTable &ht, Category* category, const string &name);
void hashSearchByName(HashTable &ht, Category* headCategory, int categoryCount, const string &keyword, Transaction* headTransaction);
void displayHashTable(HashTable &ht, Category* headCategory);

// Scheduler 
int isSchedulerEmpty(Scheduler* headScheduler);
void addToScheduler(Scheduler* &headScheduler, Scheduler* &tailScheduler, const string &description, double amount, const string &type, const string &date, Category* category);
void finishSchedule(Scheduler* &headScheduler, Scheduler* &tailScheduler, Asset* &activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction);

// BST
BSTNode* bstInsert(BSTNode* root, Transaction* transaction);
BSTNode* bstSearch(BSTNode* root, const string &tanggal);
void bstInOrder(BSTNode* root);
void bstDelete(BSTNode* &root, Transaction* transaction);

void transfer(Asset* activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction, Asset* targetAsset, BSTNode* &bstRoot, double amount, Category* &headCategory, int &categoryCount, HashTable &ht, const string &date);

// Graph
void graphInit(Graph &g);
GraphVertex* graphFindVertex(Graph &g, Asset* asset);
void graphAddVertex(Graph &g, Asset* asset);
void graphAddEdge(Graph &g, Asset* from, Asset* to, double amount, const string &tanggal);
void graphDisplay(Graph &g);
void graphRemoveVertex(Graph &g, Asset* asset);

int main() {        

    Transaction* headTransaction = nullptr;
    Transaction* tailTransaction = nullptr;
    Asset* headAsset = nullptr;
    Asset* tailAsset = nullptr;
    Category* headCategory = nullptr;    
    Scheduler* headScheduler = nullptr;
    Scheduler* tailScheduler = nullptr;

    // Inisialisasi hash table
    HashTable ht;
    initHashTable(ht);

    BSTNode* bstRoot = nullptr; // root BST transaksi

    Graph transferGraph;
    graphInit(transferGraph);

    int transactionCount = 0;
    int assetCount = 0;
    int categoryCount = 0;

    Transaction* activeTransaction = nullptr;
    Asset* activeAsset = nullptr;

    addAsset(headAsset, tailAsset, assetCount, "Tunai", activeAsset);
    graphAddVertex(transferGraph, activeAsset);
    
    cout << "Selamat datang di Sistem Pengelolaan Keuangan Pribadi" << endl;

    int n = 0;
    do
    {
        if (activeTransaction == nullptr) {
            cout << "Tidak ada transaksi aktif." << endl;
        } else {
            cout << "Transaksi Aktif: " << activeTransaction->description << endl;
            cout << "Jumlah: " << (activeTransaction->type == "income" ? "+" : "-") << activeTransaction->amount << endl;
        }

        if (activeAsset == nullptr) {
            cout << "Tidak ada aset aktif." << endl;
        } else {
            cout << "Aset Aktif: " << activeAsset->name << endl;
        }       
       
        cout << "Menu: " << endl;
        cout << "0. Undo Transaksi" << endl;
        cout << "1. Tambah Transaksi" << endl;
        cout << "2. Lihat Transaksi" << endl;
        cout << "3. Hapus Transaksi" << endl;
        cout << "4. Pindah Transaksi" << endl;
        cout << "5. Tambah Aset" << endl;
        cout << "6. Lihat Aset" << endl; 
        cout << "7. Lihat semua Aset & saldo" << endl; 
        cout << "8. Hapus Aset" << endl; 
        cout << "9. Pindah Aset" << endl; 
        cout << "10. Cari Transaksi Berdasarkan Kategori" << endl;
        cout << "11. Jadwalkan Transaksi" << endl;
        cout << "12. Selesaikan Jadwal Transaksi" << endl;
        cout << "13. Lihat Hash Table" << endl;        
        cout << "14. Lihat semua Transaksi (Urut ID via Bubble Sort)" << endl;        
        cout << "15. Lihat laporan urut tanggal" << endl;        
        cout << "16. Cari transaksi berdasarkan tanggal" << endl;        
        cout << "17. Transfer" << endl;        
        cout << "18. Lihat Riwayat Transfer (Graph)" << endl;        
        cout << "19. Keluar" << endl;
        cout << "Pilih Opsi: ";
        cin >> n;
        cin.ignore();        
        system("clear");

        if (n == 0) {
            undoTransaction(activeAsset, transactionCount, activeTransaction, headTransaction, tailTransaction, bstRoot);

        } else if (n == 1) {
            if (isAssetEmpty(assetCount)) {
                cout << "Belum ada aset untuk ditambahkan transaksi. Silakan tambahkan aset terlebih dahulu." << endl;
            } else {
            
                string description, date, type, categoryName;
                double amount;
                int choice = 0;

                cout << "Tipe: " << endl;
                cout << "1. Pemasukan" << endl;
                cout << "2. Pengeluaran" << endl;
                cout << "Pilih tipe: ";
                cin >> choice;
                cin.ignore();

                type = choice == 1 ? "income" : "expense";
                
                cout << "Deskripsi: ";
                getline(cin, description);
                
                cout << "Jumlah: ";
                cin >> amount;
                cin.ignore();

                cout << "Kategori: ";
                getline(cin, categoryName);

                cout << "Tanggal (YYYY-MM-DD): ";
                getline(cin, date);

                // Cari kategori, jika tidak ada buat baru
                Category* kategori = findCategory(headCategory, categoryName);
                if (kategori == nullptr) {
                    kategori = addCategory(headCategory, categoryCount, categoryName);
                    hashInsert(ht, kategori, categoryName);
                    kategori = findCategory(headCategory, categoryName);
                }

                Transaction* newTransaction = addTransaction(activeAsset, transactionCount, description, amount, date, type, kategori, activeTransaction, headTransaction, tailTransaction);
                if (newTransaction == nullptr) {
                    cout << "Gagal menambahkan transaksi." << endl;                    
                } else {
                    bstRoot = bstInsert(bstRoot, newTransaction);
                }

            }
            
        } else if (n == 2) {
            showActiveTransaction(activeTransaction, transactionCount);

        } else if (n == 3) {
            deleteTransaction(activeAsset, transactionCount, activeTransaction, headTransaction, tailTransaction, bstRoot);

        } else if (n == 4) {
            if (isTransactionEmpty(transactionCount)) {
                cout << "Belum ada transaksi untuk dipilih." << endl;
            } else {
            
                int choice = 0;
                cout << " 1. Berikutnya" << endl;
                cout << " 2. Sebelumnya" << endl;
                cout << "Pilih arah: ";
                cin >> choice;
                cin.ignore();

                if(choice == 1) {
                    nextTransaction(activeTransaction, activeAsset);
                } else if (choice == 2) {
                    prevTransaction(activeTransaction, activeAsset);
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }

        } else if (n == 5) {
            string name;
            cout << "Nama aset: ";
            getline(cin, name);
            // Cek apakah aset dengan nama yang sama sudah ada
            Asset* existingAsset = findAsset(headAsset, name);
            if (existingAsset != nullptr) {
                cout << "Aset dengan nama '" << name << "' sudah ada." << endl;                
            } else {
                addAsset(headAsset, tailAsset, assetCount, name, activeAsset);
                activeTransaction = nullptr;
                graphAddVertex(transferGraph, activeAsset);
            }

        } else if (n == 6) {
            showAnAsset(activeAsset, headTransaction);

        } else if (n == 7) {
            if (isAssetEmpty(assetCount) or isTransactionEmpty(transactionCount)) {
                cout << "Belum ada aset atau transaksi." << endl;
            } else {
                double totalBalance = calculateTotalAssetsBalance(headAsset, headAsset, headTransaction);
                cout << "=== Total Saldo Semua Aset ===" << endl;
                cout << "Total: Rp. " << totalBalance << endl;
                showAllAssets(headAsset, assetCount, headTransaction);
            }

        } else if (n == 8) {
            if (isAssetEmpty(assetCount)) {
                cout << "Tidak ada aset untuk dihapus." << endl;                
            } else {                        
                deleteAsset(headAsset, tailAsset, assetCount, activeAsset, transactionCount, headTransaction, tailTransaction, activeTransaction, bstRoot, transferGraph);
            }

        } else if (n == 9) {
            if (isAssetEmpty(assetCount)) 
            {
                cout << "Belum ada aset untuk dipilih." << endl;
            } else {                                
                int choice = 0;
                cout << " 1. Berikutnya" << endl;
                cout << " 2. Sebelumnya" << endl;
                cout << "Pilih arah: ";
                cin >> choice;
                cin.ignore();

                if(choice == 1) {
                    nextAsset(activeAsset, activeTransaction, headTransaction);
                } else if (choice == 2) {
                    prevAsset(activeAsset, activeTransaction, headTransaction);
                } else {
                    cout << "Pilihan tidak valid." << endl;
                }
            }

        } else if (n == 10) {
            string keyword;
            cout << "Masukkan nama kategori yang ingin dicari: ";
            getline(cin, keyword);
            hashSearchByName(ht, headCategory, categoryCount, keyword, headTransaction);
        } else if (n == 11) {
            string description, date, type, categoryName;
            double amount;
            int choice = 0;

            cout << "Tipe: " << endl;
            cout << "1. Pemasukan" << endl;
            cout << "2. Pengeluaran" << endl;
            cout << "Pilih tipe: ";
            cin >> choice;
            cin.ignore();

            type = choice == 1 ? "income" : "expense";
            
            cout << "Deskripsi: ";
            getline(cin, description);
            
            cout << "Jumlah: ";
            cin >> amount;
            cin.ignore();

            cout << "Kategori: ";
            getline(cin, categoryName);

            cout << "Tanggal (YYYY-MM-DD): ";
            getline(cin, date);

             // Cari kategori, jika tidak ada buat baru
            Category* kategori = findCategory(headCategory, categoryName);
            if (kategori == nullptr) {
                kategori = addCategory(headCategory, categoryCount, categoryName);
                hashInsert(ht, kategori, categoryName);
                kategori = findCategory(headCategory, categoryName);
            }

            addToScheduler(headScheduler, tailScheduler, description, amount, type, date, kategori);

        } else if (n == 12) {            
            int prevCount = transactionCount;
            finishSchedule(headScheduler, tailScheduler, activeAsset, transactionCount, activeTransaction, headTransaction, tailTransaction);
            // Kalau transaksi berhasil ditambahkan, insert ke BST
            if (transactionCount > prevCount) {
                bstRoot = bstInsert(bstRoot, activeTransaction);
            }
                    
        } else if (n == 13) {
            displayHashTable(ht, headCategory);                  

        } else if (n == 14) {
            showTransactionsById(headTransaction, transactionCount);

        } else if (n == 15) {
            if (bstRoot == nullptr) {
                cout << "Belum ada transaksi." << endl;
            } else {
                cout << "=== Semua Transaksi (Urut Tanggal) ===" << endl;
                bstInOrder(bstRoot);
            }
            
        } else if (n == 16) {
            string tanggal;
            cout << "Masukkan tanggal (YYYY-MM-DD): ";
            getline(cin, tanggal);
            BSTNode* result = bstSearch(bstRoot, tanggal);
            if (result == nullptr) {
                cout << "Tidak ada transaksi pada tanggal " << tanggal << endl;
            } else {
                cout << "=== Transaksi pada " << tanggal << " ===" << endl;
                // Tampilkan semua node dengan tanggal yang sama (bisa lebih dari satu)
                // BST kita simpan duplikat di kanan, jadi traverse dari result ke kanan
                BSTNode* temp = result;
                while (temp != nullptr && temp->tanggal == tanggal) {
                    Transaction* t = temp->transaction;
                    cout << "  " << t->description
                        << " | " << (t->type == "income" ? "+" : "-") << "Rp." << t->amount
                        << " | Aset: " << t->asset->name << endl;
                    temp = temp->right;
                }
            }
            
        } else if (n == 17) {
            if (isAssetEmpty(assetCount) || isTransactionEmpty(transactionCount)) {
                cout << "Belum ada aset atau transaksi untuk melakukan transfer." << endl;
            } else if (assetCount < 2) {
                cout << "Diperlukan minimal 2 aset untuk melakukan transfer." << endl;
            } else {
                string targetAssetName, date;
                double amount;
                cout << "Nama aset tujuan: ";
                getline(cin, targetAssetName);
                Asset* targetAsset = findAsset(headAsset, targetAssetName);
                if (targetAsset == nullptr) {
                    cout << "Aset tujuan tidak ditemukan." << endl;
                } else {
                    cout << "Jumlah yang ingin ditransfer: ";
                    cin >> amount;
                    cin.ignore();
                    cout << "Tanggal transfer (YYYY-MM-DD): ";
                    getline(cin, date);
                    
                    double saldoBefore = calculateAssetBalance(activeAsset, headTransaction);
                    transfer(activeAsset, transactionCount, activeTransaction, headTransaction, tailTransaction, targetAsset, bstRoot, amount, headCategory, categoryCount, ht, date);
                    double saldoAfter = calculateAssetBalance(activeAsset, headTransaction);
                    
                    // Kalau saldo berkurang, berarti transfer berhasil → catat di graph
                    if (saldoAfter < saldoBefore) {
                        graphAddEdge(transferGraph, activeAsset, targetAsset, amount, date);
                    }
                }
            }

        } else if (n == 18) {
            graphDisplay(transferGraph);
       
        } else {
            cout << "Pilihan tidak valid." << endl;
        }

        cout << endl;
        
    } while (n != 19);
    
}

// ===================== TRANSACTION FUNCTIONS =====================

int isTransactionEmpty(int count) {
    return count <= 0 ? 1 : 0;
}

Transaction* addTransaction(Asset* activeAsset, int &transactionCount, const string &description, double amount, const string &date, const string &type, Category* category, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction) {

    if (amount <= 0) {
        cout << "Jumlah transaksi harus positif." << endl;
        return nullptr;
    }
    
    Transaction* newTransaction = new Transaction;
    newTransaction->id = transactionCount + 1;
    newTransaction->description = description;
    newTransaction->amount = amount;
    newTransaction->tanggal = date;
    newTransaction->type = type;
    newTransaction->category = category;
    newTransaction->asset = activeAsset;
    newTransaction->next = newTransaction;
    newTransaction->prev = newTransaction;

    if (headTransaction == nullptr) {
        headTransaction = newTransaction;
        tailTransaction = newTransaction;        
        activeTransaction = newTransaction;
    } else {                                
        tailTransaction->next = newTransaction;
        newTransaction->prev = tailTransaction;
        tailTransaction = newTransaction;
        newTransaction->next = headTransaction;
        headTransaction->prev = newTransaction;
        activeTransaction = newTransaction;
    }

    transactionCount++;    
    return newTransaction;
}

void showActiveTransaction(Transaction* activeTransaction, int transactionCount) {
    if (isTransactionEmpty(transactionCount) || activeTransaction == nullptr) {
        cout << "Belum ada transaksi." << endl;
        return;
    }    

    cout << "Transaksi Aktif: " << endl;
    cout << "Aset: " << activeTransaction->asset->name << endl;
    cout << "ID: " << activeTransaction->id << endl;
    cout << "Tipe: " << activeTransaction->type << endl;
    cout << "Tanggal: " << activeTransaction->tanggal << endl;
    cout << "Kategori: " << activeTransaction->category->name << endl;
    cout << "Jumlah: " << activeTransaction->amount << endl;
    cout << "Deskripsi: " << activeTransaction->description << endl;
}

void showTransactionsById(Transaction* headTransaction, int transactionCount) {
    if (transactionCount <= 0 || headTransaction == nullptr) {
        cout << "Belum ada transaksi." << endl;
        return;
    }

    Transaction** list = new Transaction*[transactionCount];
    Transaction* temp = headTransaction;
    for (int i = 0; i < transactionCount; i++) {
        list[i] = temp;
        temp = temp->next;
    }

    for (int i = 0; i < transactionCount - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < transactionCount - 1 - i; j++) {
            if (list[j]->id > list[j + 1]->id) {
                Transaction* swapTemp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = swapTemp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }

    cout << "=== Semua Transaksi (Urut ID) ===" << endl;
    for (int i = 0; i < transactionCount; i++) {
        Transaction* t = list[i];
        cout << i + 1 << ". [ID " << t->id << "] " << t->description
             << " | " << (t->type == "income" ? "+" : "-") << "Rp." << t->amount
             << " | " << t->tanggal
             << " | Aset: " << t->asset->name
             << " | Kategori: " << t->category->name
             << endl;
    }

    delete[] list;
}

void deleteTransaction(Asset* &activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction, BSTNode* &bstRoot) {
    if (isTransactionEmpty(transactionCount) || activeAsset == nullptr || activeTransaction == nullptr) {
        cout << "Tidak ada transaksi untuk dihapus." << endl;
        return;
    }

    Transaction* toDelete = activeTransaction;    
    bstDelete(bstRoot, toDelete);

    if (toDelete->next == toDelete) {
        headTransaction = nullptr;
        tailTransaction = nullptr;
        activeTransaction = nullptr;        
        
    } else if (toDelete == headTransaction) {
        headTransaction = toDelete->next;
        headTransaction->prev = tailTransaction;
        tailTransaction->next = headTransaction;
        activeTransaction = headTransaction;

    } else if (toDelete == tailTransaction) {
        tailTransaction = toDelete->prev;
        tailTransaction->next = headTransaction;
        headTransaction->prev = tailTransaction;
        activeTransaction = tailTransaction;

    } else {
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
        activeTransaction = toDelete->next;
    }
    
    setActiveAsset(activeTransaction, activeAsset);
    cout << "Menghapus transaksi " << toDelete->description << " dengan jumlah " << toDelete->amount << endl;

    delete toDelete;
    transactionCount--;    
}

void deleteTransactionsAsset(Asset* &activeAsset, int &transactionCount, Transaction* &headTransaction, Transaction* &tailTransaction, BSTNode* &bstRoot) {
    if (isTransactionEmpty(transactionCount) || activeAsset == nullptr) {
        return;
    }

    bool found = true;
    while (found) {
        found = false;

        if (headTransaction == nullptr) break;

        Transaction* temp = headTransaction;
        do {
            if (temp->asset == activeAsset) {
                found = true;

                // 1. Hapus dari BST dulu (SEBELUM free memory)
                bstDelete(bstRoot, temp);

                // 2. Unlink dari circular linked list
                if (temp->next == temp) {
                    // Satu-satunya transaksi
                    headTransaction = nullptr;
                    tailTransaction = nullptr;
                } else if (temp == headTransaction) {
                    headTransaction = temp->next;
                    headTransaction->prev = tailTransaction;
                    tailTransaction->next = headTransaction;
                } else if (temp == tailTransaction) {
                    tailTransaction = temp->prev;
                    tailTransaction->next = headTransaction;
                    headTransaction->prev = tailTransaction;
                } else {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;
                }

                cout << "Menghapus transaksi: " << temp->description << endl;

                // 3. Baru free memory
                delete temp;
                transactionCount--;
                break; // keluar dari do-while, ulangi pencarian dari head
            }
            temp = temp->next;
        } while (temp != headTransaction);
    }
}

void undoTransaction(Asset* &activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction, BSTNode* &bstRoot) {
    if (isTransactionEmpty(transactionCount)) {
        cout << "Tidak ada transaksi untuk dibatalkan." << endl;
        return;
    }
  
    Transaction* toDelete = tailTransaction;    
    bstDelete(bstRoot, toDelete);

    if (toDelete->next == toDelete) {
        headTransaction = nullptr;
        tailTransaction = nullptr;
        activeTransaction = nullptr;        
            
    } else {
        tailTransaction = toDelete->prev;
        tailTransaction->next = headTransaction;
        headTransaction->prev = tailTransaction;
        activeTransaction = tailTransaction;
    }
    
    setActiveAsset(activeTransaction, activeAsset);
    cout << "Membatalkan transaksi " << toDelete->description << " dengan jumlah " << toDelete->amount << endl;

    delete toDelete;
    transactionCount--;    
}

void nextTransaction(Transaction* &activeTransaction, Asset* &activeAsset) {
    if (activeTransaction != nullptr) {        
        activeTransaction = activeTransaction->next;                
        setActiveAsset(activeTransaction, activeAsset);
    } 
}

void prevTransaction(Transaction* &activeTransaction, Asset* &activeAsset) {
    if (activeTransaction != nullptr) {      
        activeTransaction = activeTransaction->prev;        
        setActiveAsset(activeTransaction, activeAsset);
    }
}

void setActiveAsset(Transaction* activeTransaction, Asset* &activeAsset) {
    if (activeTransaction != nullptr) {        
        activeAsset = activeTransaction->asset;
    } 
}

// ===================== ASSET FUNCTIONS =====================

int isAssetEmpty(int count) {
    return count <= 0 ? 1 : 0;
}

void addAsset(Asset* &headAsset, Asset* &tailAsset, int &assetCount, const string &name, Asset* &activeAsset) {    
    
    Asset* newAsset = new Asset;
    newAsset->id = assetCount + 1;
    newAsset->name = name;
    newAsset->amount = 0.0;    
    newAsset->next = newAsset;
    newAsset->prev = newAsset;

    if (headAsset == nullptr) {
        headAsset = newAsset;
        tailAsset = newAsset;
        activeAsset = headAsset;
    } else {
        tailAsset->next = newAsset;
        newAsset->prev = tailAsset;
        tailAsset = newAsset;
        tailAsset->next = headAsset;
        headAsset->prev = tailAsset;
        activeAsset = newAsset;
    }

    assetCount++;
    cout << "Menambahkan aset: " << name << endl;    
}

Asset* findAsset(Asset* headAsset, const string &name) {
    if (headAsset == nullptr) {
        cout << "Belum ada aset." << endl;
        return nullptr;
    }

    Asset* temp = headAsset;
    do {
        if (temp->name == name) {
            return temp;
        }
        temp = temp->next;        
    } while (temp != headAsset);
    return nullptr; // aset tidak ditemukan
}

void showAnAsset(Asset* activeAsset, Transaction* headTransaction) {
    if (activeAsset == nullptr) {
        cout << "Belum ada aset." << endl;
        return;
    }

    if (headTransaction == nullptr) {
        cout << "Belum ada transaksi untuk aset ini." << endl;
        return;
    }
    
    activeAsset->amount = calculateAssetBalance(activeAsset, headTransaction);
    cout << "Aset: " << activeAsset->name << endl;
    cout << "Jumlah: Rp. " << activeAsset->amount << endl;

    if (headTransaction == nullptr) {
        cout << "Belum ada transaksi untuk aset ini." << endl;
        return;
    }

    cout << "Daftar Transaksi: " << endl;
    Transaction* temp = headTransaction;
    int no = 1;
    do {
        if (temp->asset == activeAsset) {
            cout << no << ". " << temp->description << " - " << temp->amount << " (" << temp->type << ") - " << temp->tanggal << " [" << temp->category->name << "]" << endl;
            temp = temp->next;
            no++;
        } else {
            temp = temp->next;
        }
    } while (temp != headTransaction);

}

void showAllAssets(Asset* headAsset, int assetCount, Transaction* headTransaction) {
    if (isAssetEmpty(assetCount)) {
        cout << "Belum ada aset." << endl;
        return;
    }

    if (headTransaction == nullptr) {
        cout << "Belum ada transaksi untuk menghitung saldo aset." << endl;
        return;
    }

    Asset* temp = headAsset;
    int no = 1;
    do {
        temp->amount = calculateAssetBalance(temp, headTransaction);
        cout << no << ". Aset: " << temp->name << " - Jumlah: Rp. " << temp->amount << endl;
        temp = temp->next;
        no++;
    } while (temp != headAsset);
}

void deleteAsset(Asset* &headAsset, Asset* &tailAsset, int &assetCount, Asset* &activeAsset, int &transactionCount, Transaction* &headTransaction, Transaction* &tailTransaction, Transaction* &activeTransaction, BSTNode* &bstRoot, Graph &g) {

    Asset* toDelete = activeAsset;    
       
    deleteTransactionsAsset(activeAsset, transactionCount, headTransaction, tailTransaction, bstRoot);
    
    if (toDelete->next == toDelete) {
        headAsset = nullptr;
        tailAsset = nullptr;
        activeAsset = nullptr;
    } else if (toDelete == headAsset) {
        headAsset = toDelete->next;
        headAsset->prev = tailAsset;
        tailAsset->next = headAsset;
        activeAsset = headAsset;  

    } else if (toDelete == tailAsset) {
        tailAsset = toDelete->prev;
        tailAsset->next = headAsset;
        headAsset->prev = tailAsset;
        activeAsset = tailAsset;
    } else {
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
        activeAsset = toDelete->next;
    }
    
    setActiveTransaction(activeAsset, activeTransaction, headTransaction);
    cout << "Menghapus aset: " << toDelete->name << endl;
    graphRemoveVertex(g, toDelete);
    delete toDelete;
    assetCount--;
}

double calculateAssetBalance(Asset* asset, Transaction* headTransaction) {
    if (asset == nullptr || headTransaction == nullptr) {
        return 0.0;
    }

    double balance = 0.0;
    Transaction* temp = headTransaction;
    do {
        if (temp->asset == asset) {
            if (temp->type == "income") {
                balance += temp->amount;
            } else if (temp->type == "expense") {
                balance -= temp->amount;
            }
        }
            temp = temp->next;
    } while (temp != headTransaction);

    return balance;
}

// Fungsi rekursif untuk menghitung total saldo dari semua aset
// currentAsset: pointer ke aset yang sedang diproses
// startAsset: pointer ke aset pertama (untuk kondisi stop pada circular list)
// headTransaction: pointer ke transaksi pertama
// Returns: total saldo semua aset
// Helper rekursif internal
double recursiveBalance(Asset* current, Asset* start, Transaction* headTransaction, bool isFirst) {
    if (current == start && !isFirst) {
        return 0.0;
    }
    return calculateAssetBalance(current, headTransaction) +
           recursiveBalance(current->next, start, headTransaction, false);
}

// Fungsi publik yang dipanggil dari main (signature tidak berubah)
double calculateTotalAssetsBalance(Asset* currentAsset, Asset* startAsset, Transaction* headTransaction) {
    if (currentAsset == nullptr) return 0.0;
    return recursiveBalance(currentAsset, startAsset, headTransaction, true);
}

void nextAsset(Asset* &activeAsset, Transaction* &activeTransaction, Transaction* headTransaction) {    
    if (activeAsset == nullptr) {
        return;
    }

    activeAsset = activeAsset->next;
    if (headTransaction == nullptr) {
        activeTransaction = nullptr;
        return;
    }

    bool foundTransaction = false;
    Transaction* temp = headTransaction;
    do {
        if (temp->asset == activeAsset) {
            activeTransaction = temp;
            foundTransaction = true;
            break;
        }
        temp = temp->next;
    } while (temp != headTransaction);

    if (!foundTransaction) {
        activeTransaction = nullptr;
    }
}

void prevAsset(Asset* &activeAsset, Transaction* &activeTransaction, Transaction* headTransaction) {    
    if (activeAsset == nullptr) {
        return;
    }

    activeAsset = activeAsset->prev;
    if (headTransaction == nullptr) {
        activeTransaction = nullptr;
        return;
    }

    bool foundTransaction = false;
    Transaction* temp = headTransaction;
    do {
        if (temp->asset == activeAsset) {
            activeTransaction = temp;
            foundTransaction = true;
            break;
        }
        temp = temp->next;
    } while (temp != headTransaction);

    if (!foundTransaction) {
        activeTransaction = nullptr;
    }
}

void setActiveTransaction(Asset* &activeAsset, Transaction* &activeTransaction, Transaction* headTransaction) {    
    if (activeAsset == nullptr) {
        return;
    }
    
    if (headTransaction == nullptr) {
        activeTransaction = nullptr;
        return;
    }

    bool foundTransaction = false;
    Transaction* temp = headTransaction;
    do {
        if (temp->asset == activeAsset) {
            activeTransaction = temp;
            foundTransaction = true;
            break;
        }
        temp = temp->next;
    } while (temp != headTransaction);

    if (!foundTransaction) {
        activeTransaction = nullptr;
    }
}

// ===================== CATEGORY FUNCTIONS =====================
int isCategoryEmpty(int count) {
    return count <= 0 ? 1 : 0;
}

Category* addCategory(Category* &headCategory, int &categoryCount, const string &name) {
   
    Category* newCategory = new Category;
    newCategory->id = categoryCount + 1;
    newCategory->name = name;
    newCategory->next = nullptr;

    if (headCategory == nullptr) {
        headCategory = newCategory;
    } else {
        Category* temp = headCategory;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newCategory;
    }

    categoryCount++;
    cout << "Menambahkan kategori: " << name << endl;
    return newCategory;
}

Category* findCategory(Category* headCategory, const string &name) {
    Category* temp = headCategory;
    while (temp != nullptr) {
        if (temp->name == name) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr; // kategori tidak ditemukan
}

// ===================== HASH TABLE FUNCTIONS =====================
// Inisialisasi semua slot jadi NULL
void initHashTable(HashTable &ht) {
    for (int i = 0; i < HASH_SIZE; i++) {
        ht.slots[i] = nullptr;
    }
}

// Hash function: jumlahkan nilai ASCII tiap karakter subject, lalu modulo HASH_SIZE
// Analoginya: kamu tambahkan "berat" tiap huruf, lalu tentukan loker mana
int hashFunction(const string &name) {
    int total = 0;
    for (char c : name) {
        total += (int)c;
    }
    return total % HASH_SIZE;
}

// Masukkan email ke hash table berdasarkan subject-nya
void hashInsert(HashTable &ht, Category* category, const string &name) {
    int slot = hashFunction(name);

    // Buat node baru
    HashNode* newNode = new HashNode();
    newNode->category = category;
    newNode->next = nullptr;

    // Kalau slot kosong, langsung isi
    if (ht.slots[slot] == nullptr) {
        ht.slots[slot] = newNode;
    } else {
        // Collision! Sambungkan ke akhir linked list di slot ini
        HashNode* curr = ht.slots[slot];
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

// Cari email berdasarkan keyword nama kategori, tampilkan semua yang cocok
void hashSearchByName(HashTable &ht, Category* headCategory, int categoryCount, const string &keyword, Transaction* headTransaction) {    
    int slot = hashFunction(keyword); // cari di slot yang sesuai keyword

    cout << "=== Hash Search: Mencari di slot " << slot << " ===" << endl;

    Category* kategori;
    HashNode* curr = ht.slots[slot];
    bool found = false;
    int no = 0;

    while (curr != nullptr ) {
        string category = curr->category->name;        
        if (category.find(keyword) != string::npos) {
            cout << ++no << ". " << curr->category->name << endl;
            found = true;
            kategori = curr->category;                
            // Tampilkan transaksi yang termasuk kategori ini
            Transaction* temp = headTransaction;
            int tNo = 1;
            cout << "   Transaksi dengan kategori '" << kategori->name << "':" << endl;
            do {
                if (temp->category == kategori) {
                    cout << "   " << tNo << ". " << temp->description << " - " << temp->amount << " (" << temp->type << ") - " << temp->tanggal << " [Aset: " << temp->asset->name << "]" << endl;
                    tNo++;
                }
                temp = temp->next;
            } while (temp != headTransaction);
        }
        curr = curr->next;
    }

    if (!found) {
        cout << "Tidak ditemukan di slot hash" << endl;        
    } 
}

// Tampilkan isi hash table (untuk debugging / visualisasi)
void displayHashTable(HashTable &ht, Category* headCategory) {
    cout << "=== Isi Hash Table ===" << endl;
    for (int i = 0; i < HASH_SIZE; i++) {
        cout << "Slot [" << i << "]: ";
        HashNode* curr = ht.slots[i];
        if (curr == nullptr) {
            cout << "kosong";
        }
        while (curr != nullptr) {
            cout << "[" << curr->category->name << "]";
            if (curr->next != nullptr) cout << " → ";
            curr = curr->next;
        }
        cout << endl;
    }
}

// ===================== Scheduler FUNCTIONS =====================
int isSchedulerEmpty(Scheduler* headScheduler) {
    return headScheduler == nullptr ? 1 : 0;
}

void addToScheduler(Scheduler* &headScheduler, Scheduler* &tailScheduler, const string &description, double amount, const string &type, const string &date, Category* category) {

    if (amount <= 0) {
        cout << "Jumlah transaksi harus positif." << endl;
        return;
    }
    
    Scheduler* newNode = new Scheduler;
    newNode->description = description;
    newNode->amount = amount;
    newNode->type = type;
    newNode->tanggal = date;
    newNode->category = category;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (headScheduler == nullptr) {
        headScheduler = newNode;
        tailScheduler = newNode;
    } else {
        tailScheduler->next = newNode;
        newNode->prev = tailScheduler;
        tailScheduler = newNode;        
    }

    cout << "Menambahkan ke scheduler: " << description << " - " << amount << " (" << type << ") pada " << date << " [" << category->name << "]" << endl;
}

void finishSchedule(Scheduler* &headScheduler, Scheduler* &tailScheduler, Asset* &activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction) {
    if (isSchedulerEmpty(headScheduler)) {
        cout << "Tidak ada jadwal untuk diselesaikan." << endl;
        return;
    }

    Scheduler* toFinish = headScheduler;

    // Tambahkan transaksi berdasarkan jadwal
    Transaction* newTransaction = addTransaction(activeAsset, transactionCount, toFinish->description, toFinish->amount, toFinish->tanggal, toFinish->type, toFinish->category, activeTransaction, headTransaction, tailTransaction);    

    // Hapus jadwal yang sudah selesai
    if (toFinish->next == nullptr) {
        headScheduler = nullptr;
        tailScheduler = nullptr;
    } else {
        headScheduler = toFinish->next;
        headScheduler->prev = nullptr;
    }

    cout << "Menyelesaikan jadwal: " << toFinish->description << " - " << toFinish->amount << " (" << toFinish->type << ") pada " << toFinish->tanggal << " [" << toFinish->category->name << "]" << endl;

    delete toFinish;
}


// ===================== BST FUNCTIONS =====================

// Insert transaksi ke BST berdasarkan tanggal
// Analoginya: kamu taruh buku di rak, yang lebih lama di kiri, lebih baru di kanan
BSTNode* bstInsert(BSTNode* root, Transaction* transaction) {
    // Base case: posisi kosong ditemukan, buat node baru di sini
    if (root == nullptr) {
        BSTNode* newNode = new BSTNode;
        newNode->tanggal = transaction->tanggal;
        newNode->transaction = transaction;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    // Kalau tanggal transaksi lebih kecil (lebih lama), masuk ke kiri
    if (transaction->tanggal < root->tanggal) {
        root->left = bstInsert(root->left, transaction);
    }
    // Kalau tanggal lebih besar (lebih baru), masuk ke kanan
    else if (transaction->tanggal > root->tanggal) {
        root->right = bstInsert(root->right, transaction);
    }
    // Kalau tanggal sama, tetap masuk ke kanan (duplikat diperbolehkan)
    else {
        root->right = bstInsert(root->right, transaction);
    }

    return root;
}

// Cari transaksi by tanggal exact, tampilkan semua yang cocok
BSTNode* bstSearch(BSTNode* root, const string &tanggal) {
    // Base case: node tidak ditemukan
    if (root == nullptr) {
        return nullptr;
    }

    if (tanggal == root->tanggal) {
        return root; // ketemu!
    } else if (tanggal < root->tanggal) {
        return bstSearch(root->left, tanggal);  // cari ke kiri
    } else {
        return bstSearch(root->right, tanggal); // cari ke kanan
    }
}

// In-order traversal: tampilkan semua transaksi urut dari tanggal terlama ke terbaru
// In-order = kiri dulu, lalu root, lalu kanan → hasilnya selalu terurut di BST
void bstInOrder(BSTNode* root) {
    if (root == nullptr) return;

    bstInOrder(root->left);  // kunjungi subtree kiri dulu

    // Tampilkan transaksi di node ini
    Transaction* t = root->transaction;
    cout << "  [" << t->tanggal << "] "
         << t->description
         << " | " << (t->type == "income" ? "+" : "-") << "Rp." << t->amount
         << " | Aset: " << t->asset->name
         << " | Kategori: " << t->category->name
         << endl;

    bstInOrder(root->right); // kunjungi subtree kanan
}

// Hapus node BST yang menunjuk ke transaksi tertentu
// Dipanggil saat transaksi dihapus dari linked list
void bstDelete(BSTNode* &root, Transaction* transaction) {
    if (root == nullptr) return;

    if (transaction->tanggal < root->tanggal) {
        bstDelete(root->left, transaction);
    } else if (transaction->tanggal > root->tanggal) {
        bstDelete(root->right, transaction);
    } else {
        // Tanggal cocok, cek apakah ini node yang dimaksud
        if (root->transaction == transaction) {
            // Case 1: node daun (tidak punya anak)
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            }
            // Case 2: punya satu anak
            else if (root->left == nullptr) {
                BSTNode* temp = root; 
                root = root->right; 
                delete temp;
            } else if (root->right == nullptr) {
                BSTNode* temp = root;
                root = root->left;
                delete temp;
            }
            // Case 3: punya dua anak
            // Cari successor (node terkecil di subtree kanan)
            else {
                BSTNode* successor = root->right; // mulai dari anak kanan
                while (successor->left != nullptr) { // terus ke kiri sampai yang paling kecil
                    successor = successor->left; // 
                }
                // Salin data successor ke node ini
                root->tanggal = successor->tanggal;
                root->transaction = successor->transaction;
                // Hapus successor dari subtree kanan
                bstDelete(root->right, successor->transaction);
            }
        } else {
            // Tanggal sama tapi bukan node yang dimaksud, cek kanan (duplikat)
            bstDelete(root->right, transaction);
        }
    }
}

void transfer(Asset* activeAsset, int &transactionCount, Transaction* &activeTransaction, Transaction* &headTransaction, Transaction* &tailTransaction, Asset* targetAsset, BSTNode* &bstRoot, double amount, Category* &headCategory, int &categoryCount, HashTable &ht, const string &date) {
    if (activeAsset == nullptr || targetAsset == nullptr) {
        cout << "Aset sumber atau tujuan tidak valid." << endl;
        return;
    }

    if (amount <= 0) {
        cout << "Jumlah transfer harus positif." << endl;
        return;
    }

    // Buat dua transaksi: satu untuk pengeluaran di aset sumber, satu untuk pemasukan di aset tujuan
    string descriptionOut = "Transfer ke " + targetAsset->name;
    string descriptionIn = "Transfer dari " + activeAsset->name;
    Category* transferCategory = findCategory(headCategory, "Transfer");
    if (transferCategory == nullptr) {
        transferCategory = addCategory(headCategory, categoryCount, "Transfer");
        hashInsert(ht, transferCategory, "Transfer");
        transferCategory = findCategory(headCategory, "Transfer");
    }

    Transaction* outTransaction = addTransaction(activeAsset, transactionCount, descriptionOut, amount, date, "expense", transferCategory, activeTransaction, headTransaction, tailTransaction);
    Transaction* inTransaction = addTransaction(targetAsset, transactionCount, descriptionIn, amount, date, "income", transferCategory, activeTransaction, headTransaction, tailTransaction);

    if (outTransaction == nullptr || inTransaction == nullptr) {
        cout << "Gagal membuat transaksi transfer." << endl;
        return;
    }
    
    // Insert kedua transaksi ke BST
    bstRoot = bstInsert(bstRoot, outTransaction);
    bstRoot = bstInsert(bstRoot, inTransaction);

    cout << "Berhasil mentransfer Rp. " << amount << " dari " << activeAsset->name << " ke " << targetAsset->name << endl;
}

// ===================== GRAPH FUNCTIONS =====================

// Inisialisasi graph kosong
void graphInit(Graph &g) {
    g.head = nullptr;
}

// Cari vertex berdasarkan pointer aset
GraphVertex* graphFindVertex(Graph &g, Asset* asset) {
    GraphVertex* temp = g.head;
    while (temp != nullptr) {
        if (temp->asset == asset) return temp;
        temp = temp->next;
    }
    return nullptr;
}

// Tambah vertex baru untuk aset yang baru dibuat
void graphAddVertex(Graph &g, Asset* asset) {
    // Cegah duplikat
    if (graphFindVertex(g, asset) != nullptr) return;

    GraphVertex* newVertex = new GraphVertex;
    newVertex->asset = asset;
    newVertex->edges = nullptr;
    newVertex->next = nullptr;

    if (g.head == nullptr) {
        g.head = newVertex;
    } else {
        GraphVertex* temp = g.head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newVertex;
    }
}

// Tambah edge (arah dari → to) dengan nominal dan tanggal
void graphAddEdge(Graph &g, Asset* from, Asset* to, double amount, const string &tanggal) {
    GraphVertex* fromVertex = graphFindVertex(g, from);
    if (fromVertex == nullptr) return; // vertex tidak ditemukan

    GraphEdge* newEdge = new GraphEdge;
    newEdge->to = to;
    newEdge->amount = amount;
    newEdge->tanggal = tanggal;
    newEdge->next = nullptr;

    // Tambahkan ke akhir linked list edge di vertex ini
    if (fromVertex->edges == nullptr) {
        fromVertex->edges = newEdge;
    } else {
        GraphEdge* temp = fromVertex->edges;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newEdge;
    }
}

// Tampilkan semua koneksi transfer di graph
void graphDisplay(Graph &g) {
    if (g.head == nullptr) {
        cout << "Belum ada riwayat transfer." << endl;
        return;
    }

    cout << "=== Riwayat Transfer Antar Aset ===" << endl;
    GraphVertex* vertex = g.head;
    bool adaTransfer = false;

    while (vertex != nullptr) {
        if (vertex->edges != nullptr) {
            adaTransfer = true;
            cout << "[" << vertex->asset->name << "]" << endl;
            GraphEdge* edge = vertex->edges;
            int no = 1;
            while (edge != nullptr) {
                cout << "  " << no++ << ". → [" << edge->to->name << "]"
                     << "  Rp." << edge->amount
                     << "  (" << edge->tanggal << ")" << endl;
                edge = edge->next;
            }
        }
        vertex = vertex->next;
    }

    if (!adaTransfer) {
        cout << "Belum ada transfer yang tercatat." << endl;
    }
}

// Bersihkan vertex dan semua edge-nya saat aset dihapus
void graphRemoveVertex(Graph &g, Asset* asset) {
    // 1. Hapus semua edge yang menuju aset ini (dari vertex lain)
    GraphVertex* v = g.head;
    while (v != nullptr) {
        GraphEdge* edge = v->edges; 
        GraphEdge* prevEdge = nullptr;
        while (edge != nullptr) {
            if (edge->to == asset) {
                // Cabut edge ini
                if (prevEdge == nullptr) {
                    v->edges = edge->next;
                } else {
                    prevEdge->next = edge->next;
                }
                GraphEdge* toDelete = edge;
                edge = edge->next;
                delete toDelete;
            } else { 
                prevEdge = edge; 
                edge = edge->next;
            }
        }
        v = v->next;
    }

    // 2. Hapus vertex aset ini beserta semua edge keluarnya
    GraphVertex* temp = g.head;
    GraphVertex* prev = nullptr;
    while (temp != nullptr) {
        if (temp->asset == asset) {
            // Hapus semua edge keluar dulu
            GraphEdge* edge = temp->edges;
            while (edge != nullptr) {
                GraphEdge* toDelete = edge;
                edge = edge->next;
                delete toDelete;
            }
            // Cabut vertex dari linked list
            if (prev == nullptr) {
                g.head = temp->next;
            } else {
                prev->next = temp->next;
            }
            delete temp;
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}