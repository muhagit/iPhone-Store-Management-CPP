#include <iostream>
#include <queue>
#include <string>
#include <iomanip>
#include <algorithm>


using namespace std;


// Struktur node untuk daftar tertaut iPhone
struct iPhone {
    int id;
    string model;
    float price;
    int stock;
    int storage;  // Bidang baru untuk penyimpanan
    iPhone* next;
};

// Struktur node untuk Pesanan
struct Order {
    int orderId;
    int iPhoneId;
    int quantity;
};

// fungsi untuk memeriksa apakah ID iPhone sudah ada dalam daftar
bool iPhoneExists(iPhone* head, int id) {
    iPhone* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

bool orderExists(queue<Order> orders, int orderId) {
    queue<Order> temp = orders;
    while (!temp.empty()) {
        if (temp.front().orderId == orderId) {
            return true;
        }
        temp.pop();
    }
    return false;
}

bool isDuplicateiPhone(iPhone* head, const string& model, int storage) {
    iPhone* temp = head;
    while (temp != nullptr) {
        if (temp->model == model && temp->storage == storage) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}



int countiPhones(iPhone* head) {
    int count = 0;
    iPhone* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

// fungsi untuk menambahkan iPhone ke dalam daftar
void addiPhone(iPhone*& head, int id, const string& model, float price, int stock, int storage) {
    if (countiPhones(head) >= 50) {
        cout << "Daftar iPhone sudah mencapai batas maksimal (50 iPhone)." << endl;
        return;
    }

    if (iPhoneExists(head, id)) {
        cout << "iPhone dengan ID " << id << " sudah ada di daftar." << endl;
        return;
    }

    if (isDuplicateiPhone(head, model, storage)) {
        cout << "iPhone dengan model " << model << " dan storage " << storage << "GB sudah ada di daftar." << endl;
        return;
    }

    iPhone* newNode = new iPhone;
    newNode->id = id;
    newNode->model = model;
    newNode->price = price;
    newNode->stock = stock;
    newNode->storage = storage;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    }
    else {
        iPhone* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    cout << model << " berhasil dimasukkan ke dalam daftar." << endl;
}

// fungsi untuk menghapus iPhone dari daftar
void deleteiPhone(iPhone*& head, int id) {
    if (head == nullptr) {
        cout << "Daftar kosong. Tidak ada yang perlu dihapus." << endl;
        return;
    }

    if (head->id == id) {
        iPhone* temp = head;
        head = head->next;
        delete temp;
        cout << "iPhone dengan ID " << id << " sudah dihapus" << endl;
        return;
    }

    iPhone* current = head;
    iPhone* previous = nullptr;

    while (current != nullptr && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "iPhone dengan ID " << id << " tidak ditemukan" << endl;
        return;
    }

    previous->next = current->next;
    delete current;
    cout << "iPhone dengan ID " << id << " sudah dihapus" << endl;
}

// fungsi untuk memperbarui iPhone dalam daftar
void updateiPhone(iPhone* head, int id) {
    if (head == nullptr) {
        cout << "Tidak ada iPhone yang tersedia." << endl;
        return;
    }

    iPhone* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) {
            cout << "Memperbarui iPhone dengan ID: " << id << endl;
            int pil;
            while (true) {
                cout << endl;
                cout << "Pilih bagian yang ingin diperbarui: " << endl;
                cout << "<--------------------->" << endl;
                cout << "| 1. Model            |" << endl;
                cout << "| 2. Penyimpanan      |" << endl;
                cout << "| 3. Harga            |" << endl;
                cout << "| 4. Stok             |" << endl;
                cout << "| 5. Exit             |" << endl;
                cout << "<--------------------->" << endl;


                cout << "Masukan pilihan: (1-5) ";
                cin >> pil;

                if (cin.fail() || pil < 1 || pil > 5) {
                    cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
                    cin.clear(); // Menghapus flag kesalahan
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Mengabaikan karakter yang tersisa di buffer
                    continue;
                }

                if (pil == 5) {
                    cout << "Keluar dari update." << endl;
                    return;
                }

                switch (pil) {
                case 1:
                    cout << "Masukkan model baru: ";
                    cin.ignore();
                    getline(cin, temp->model);
                    cout << "Model berhasil di perbarui" << endl;
                    break; 
                case 2:
                    while (true) {
                        cout << "Masukkan penyimpanan baru (GB): ";
                        if (cin >> temp->storage && temp->storage > 0) {
                            cout << "Penyimpanan berhasil di perbarui" << endl;

                            break;
                        }
                        else {
                            cout << "Input salah. Mohon masukkan angka untuk penyimpanan." << endl;
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        }
                    }
                    break;
                case 3:
                    while (true) {
                        cout << "Masukkan harga baru: Rp. ";
                        if (cin >> temp->price && temp->price > 0) {
                            cout << "Harga berhasil di perbarui" << endl;

                            break;
                        }
                        else {
                            cout << "Input salah. Mohon masukkan angka untuk harga." << endl;
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        }
                    }
                    break;
                case 4:
                    while (true) {
                        cout << "Masukkan stok baru: ";
                        if (cin >> temp->stock && temp->stock >= 0) {
                            cout << "Stok berhasil di perbarui" << endl;

                            break;
                        }
                        else {
                            cout << "Input salah. Mohon masukkan angka untuk stok." << endl;
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        }
                    }
                    break;
                }

                cout << "iPhone dengan ID " << temp->id << " berhasil diperbarui" << endl;
            }
            return;

        }
        temp = temp->next;
    }

    cout << "iPhone dengan ID " << id << " tidak ditemukan" << endl;
}


// fungsi untuk mengurutkan berdasarkan ID
iPhone* sortiPhonesById(iPhone* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    iPhone* sortedHead = nullptr;
    iPhone* current = head;

    while (current != nullptr) {
        iPhone* next = current->next;

        if (sortedHead == nullptr || sortedHead->id >= current->id) {
            current->next = sortedHead;
            sortedHead = current;
        }
        else {
            iPhone* sortedCurrent = sortedHead;
            while (sortedCurrent->next != nullptr && sortedCurrent->next->id < current->id) {
                sortedCurrent = sortedCurrent->next;
            }
            current->next = sortedCurrent->next;
            sortedCurrent->next = current;
        }

        current = next;
    }

    return sortedHead;
}

iPhone* sortiPhonesByPrice(iPhone* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    iPhone* sortedHead = nullptr;
    iPhone* current = head;

    while (current != nullptr) {
        iPhone* next = current->next;

        if (sortedHead == nullptr || sortedHead->price >= current->price) {
            current->next = sortedHead;
            sortedHead = current;
        }
        else {
            iPhone* sortedCurrent = sortedHead;
            while (sortedCurrent->next != nullptr && sortedCurrent->next->price < current->price) {
                sortedCurrent = sortedCurrent->next;
            }
            current->next = sortedCurrent->next;
            sortedCurrent->next = current;
        }

        current = next;
    }

    return sortedHead;
}

// Fungsi untuk menampilkan daftar iPhone
void displayiPhones(iPhone*& head) {
    if (head == nullptr) {
        system("cls");
        cout << "<-" << string(72, '-') << "->" << endl;
        cout << "|" << string(31, ' ') << "Daftar iPhone" << string(30, ' ') << "|" << endl;
        cout << "<-" << string(72, '-') << "->" << endl;


        cout << "<-" << string(72, '-') << "->" << endl;
        cout << "| " << left << setw(10) << "ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << left << setw(14) << "Harga" << "| " << setw(11) << "Stock" << "|" << endl;
        cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(13, '-') << "-|-" << string(10, '-') << "-|" << endl;
        cout << "|" << string(27, ' ') << "Daftar iPhone Kosong" << string(27, ' ') << "|" << endl;
        cout << "<-" << string(72, '-') << "->" << endl;
        return;
    }
    int pil;
    while (true) {
        cout << endl;
        cout << "Pilih metode pengurutan: " << endl;
        cout << "<------------------------>" << endl;
        cout << "| 1. Berdasarkan ID      |" << endl;
        cout << "| 2. Berdasarkan Harga   |" << endl;
        cout << "| 3. Tanpa Urutan        |" << endl;
        cout << "<------------------------>" << endl;

        cout << "Masukan pilihan: (1-3) ";
        cin >> pil;
        if (cin.fail() || pil < 1 || pil > 3) {
            cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
            cin.clear(); // Menghapus flag kesalahan
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Mengabaikan karakter yang tersisa di buffer
            continue;
        }
        if (pil == 1) {
            head = sortiPhonesById(head);
            system("cls");

            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "|" << string(31, ' ') << "Daftar iPhone" << string(30, ' ') << "|" << endl;
            cout << "<-" << string(72, '-') << "->" << endl;


            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "| " << left << setw(10) << "ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << left << setw(14) << "Harga" << "| " << setw(11) << "Stock" << "|" << endl;
            cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(13, '-') << "-|-" << string(10, '-') << "-|" << endl;

            iPhone* temp = head;
            while (temp != nullptr) {
                cout << "| " << left << setw(10) << temp->id << "| " << setw(20) << temp->model << "| " << setw(7) << temp->storage << "GB " << "| Rp. " << left << setw(10) << fixed << setprecision(0) << temp->price << "| " << setw(10) << temp->stock << " |" << endl;

                temp = temp->next;
            }
            cout << "<-" << string(72, '-') << "->" << endl;
        }
        else if (pil == 2) {
            head = sortiPhonesByPrice(head);
            system("cls");

            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "|" << string(31, ' ') << "Daftar iPhone" << string(30, ' ') << "|" << endl;
            cout << "<-" << string(72, '-') << "->" << endl;


            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "| " << left << setw(10) << "ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << left << setw(14) << "Harga" << "| " << setw(11) << "Stock" << "|" << endl;
            cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(13, '-') << "-|-" << string(10, '-') << "-|" << endl;

            iPhone* temp = head;
            while (temp != nullptr) {
                cout << "| " << left << setw(10) << temp->id << "| " << setw(20) << temp->model << "| " << setw(7) << temp->storage << "GB " << "| Rp. " << left << setw(10) << fixed << setprecision(0) << temp->price << "| " << setw(10) << temp->stock << " |" << endl;

                temp = temp->next;
            }
            cout << "<-" << string(72, '-') << "->" << endl;
        }
        else {
            system("cls");

            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "|" << string(31, ' ') << "Daftar iPhone" << string(30, ' ') << "|" << endl;
            cout << "<-" << string(72, '-') << "->" << endl;


            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "| " << left << setw(10) << "ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << left << setw(14) << "Harga" << "| " << setw(11) << "Stock" << "|" << endl;
            cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(13, '-') << "-|-" << string(10, '-') << "-|" << endl;

            iPhone* temp = head;
            while (temp != nullptr) {
                cout << "| " << left << setw(10) << temp->id << "| " << setw(20) << temp->model << "| " << setw(7) << temp->storage << "GB " << "| Rp. " << left << setw(10) << fixed << setprecision(0) << temp->price << "| " << setw(10) << temp->stock << " |" << endl;

                temp = temp->next;
            }
            cout << "<-" << string(72, '-') << "->" << endl;
        }
        break;
    }
    
    
}

// Fungsi untuk mencari iPhone berdasarkan ID
void searchiPhone(iPhone* head, int id) {
    if (head == nullptr) {
        cout << "iPhone tidak ditemukan" << endl;
        return;
    }

    iPhone* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) {
            system("cls");
            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "|" << string(29, ' ') << "iPhone ditemukan" << string(29, ' ') << "|" << endl;
            cout << "<-" << string(72, '-') << "->" << endl;



            cout << "<-" << string(72, '-') << "->" << endl;
            cout << "| " << left << setw(10) << "ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << left << setw(14) << "Harga" << "| " << setw(11) << "Stock" << "|" << endl;
            cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(13, '-') << "-|-" << string(10, '-') << "-|" << endl;
            cout << "| " << left << setw(10) << temp->id << "| " << setw(20) << temp->model << "| " << setw(7) << temp->storage << "GB " << "| Rp. " << left << setw(10) << fixed << setprecision(0) << temp->price << "| " << setw(10) << temp->stock << " |" << endl;

            cout << "<-" << string(72, '-') << "->" << endl;
            return;
        }
        temp = temp->next;
    }

    cout << "iPhone dengan ID " << id << " tidak ditemukan" << endl;
}

// Fungsi untuk proses pembayaran
bool processPayment(float totalAmount) {
    float amountPaid;
    cout << "Jumlah total yang harus dibayar: Rp. " << fixed << setprecision(0) << totalAmount << endl;
    cout << "Masukkan jumlah yang dibayar: Rp. ";
    cin >> amountPaid;

    if (amountPaid >= totalAmount) {
        float change = amountPaid - totalAmount;
        cout << "Pembayaran berhasil. Kembalian: " << change << endl;
        return true;
    }
    else {
        cout << "Pembayaran tidak mencukupi. Pesanan gagal di proses" << endl;
        return false;
    }
}



// Fungsi untuk menambahakan order
void addOrder(queue<Order>& orderQueue, iPhone* iPhoneHead, int orderId, int iPhoneId, int quantity) {
    iPhone* temp = iPhoneHead;
    while (temp != nullptr && temp->id != iPhoneId) {
        temp = temp->next;
    }
    if (orderExists(orderQueue, orderId)) {
        cout << "Order dengan ID " << orderId << " sudah ada dalam antrean." << endl;
        return;
    }

    if (temp == nullptr) {
        cout << "iPhone dengan ID " << iPhoneId << " tidak ditemukan" << endl;
        return;
    }

    if (temp->stock < quantity) {
        cout << "Stock tidak mencukupi untuk iPhone ID " << iPhoneId << "." << endl;
        return;
    }

    float totalAmount = temp->price * quantity;
    if (!processPayment(totalAmount)) {
        return; // Berhenti jika pembayaran tidak berhasil
    }

    Order newOrder = { orderId, iPhoneId, quantity };
    orderQueue.push(newOrder);
    temp->stock -= quantity;
    cout << "Pesanan telah berhasil ditambahkan" << endl;
}

// Fungsi untuk memporses pesanan dari queue
void processOrder(queue<Order>& orderQueue, iPhone* iPhoneHead) {
    if (orderQueue.empty()) {
        cout << "Tidak ada pesanan untuk diproses" << endl;
        return;
    }

    Order order = orderQueue.front();
    orderQueue.pop();

    iPhone* temp = iPhoneHead;
    while (temp != nullptr && temp->id != order.iPhoneId) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "iPhone dengan ID " << order.iPhoneId << " tidak ditemukan" << endl;
        return;
    }

    system("cls");
    cout << "<-" << string(95, '-') << "->" << endl;
    cout << "|" << string(37, ' ') << "Pesanan telah di proses" << string(37, ' ') << "|" << endl;
    cout << "<-" << string(95, '-') << "->" << endl;

    cout << "<-" << string(95, '-') << "->" << endl;
    cout << "| " << left << setw(10) << "Order ID" << "| " << setw(20) << "iPhone ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << right << setw(10) << "Jumlah" << "| " << setw(15) << "Total Harga" << " |" << endl;
    cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(9, '-') << "-|-" << string(15, '-') << "-|" << endl;
    cout << "| " << left << setw(10) << order.orderId << "| " << setw(20) << order.iPhoneId << "| " << setw(20) << temp->model << "| " << setw(7) << temp->storage << " GB| " << right << setw(10) << order.quantity << "| " << left << setw(14) << fixed << setprecision(0) << "Rp. " << temp->price * order.quantity << " |" << endl;
    cout << "<-" << string(95, '-') << "->" << endl;

    cout << endl;
}

// Fungsi untuk menampilkan daftar pesanan
void displayOrders(queue<Order> orderQueue, iPhone* iPhoneHead) {
    if (orderQueue.empty()) {
        cout << "Tidak ada pesanan yang tersedia" << endl;
        return;
    }

    system("cls");
    cout << "<-" << string(94, '-') << "->" << endl;
    cout << "|" << string(37, ' ') << "Daftar Antrian Pesanan" << string(37, ' ') << "|" << endl;
    cout << "<-" << string(94, '-') << "->" << endl;

    cout << "<-" << string(94, '-') << "->" << endl;
    cout << "| " << left << setw(10) << "Order ID" << "| " << setw(20) << "iPhone ID" << "| " << setw(20) << "Model" << "| " << setw(10) << "Storage" << "| " << right << setw(14) << "Harga" << "| " << setw(10) << "jumlah" << " |" << endl;
    cout << "|-" << string(9, '-') << "-|-" << string(19, '-') << "-|-" << string(19, '-') << "-|-" << string(9, '-') << "-|-" << string(13, '-') << "-|-" << string(10, '-') << "-|" << endl;

    while (!orderQueue.empty()) {
        Order order = orderQueue.front();
        orderQueue.pop();

        // Temukan informasi iPhone yang sesuai
        iPhone* iPhoneTemp = iPhoneHead;
        while (iPhoneTemp != nullptr && iPhoneTemp->id != order.iPhoneId) {
            iPhoneTemp = iPhoneTemp->next;
        }

        if (iPhoneTemp != nullptr) {
            cout << "| " << left << setw(10) << order.orderId << "| " << setw(20) << order.iPhoneId << "| " << setw(20) << iPhoneTemp->model << "| " << setw(7) << iPhoneTemp->storage << "GB | Rp. " << right << setw(10) << fixed << setprecision(0) << iPhoneTemp->price << "| " << setw(10) << order.quantity << " |" << endl;

        }
        else {
            cout << "| " << left << setw(10) << order.orderId << "| " << setw(20) << order.iPhoneId << "| " << setw(20) << "Tidak ditemukan" << "| " << setw(10) << "N/A" << "| " << right << setw(10) << "N/A" << "| " << setw(10) << "N/A" << " |" << endl;

        }
    }
    cout << "<-" << string(94, '-') << "->" << endl;
}

void displayAvailableiPhones(iPhone* head) {
    bool available = false;
    iPhone* temp = head;

    cout << left << setw(5) << "ID" << setw(20) << "Model" << setw(15) << "Penyimpanan" << setw(10) << "Harga" << setw(5) << "Stok" << endl;
    cout << "------------------------------------------------------" << endl;

    while (temp != nullptr) {
        if (temp->stock > 0) {
            cout << left << setw(5) << temp->id << setw(20) << temp->model << setw(15) << temp->storage << setw(10) << temp->price << setw(5) << temp->stock << endl;
            available = true;
        }
        temp = temp->next;
    }

    if (!available) {
        cout << "Tidak ada iPhone yang tersedia." << endl;
    }
}

void cancelOrder(queue<Order>& orders, int orderId, iPhone* head) {
    if (orders.empty()) {
        cout << "Tidak ada pesanan yang dapat dibatalkan." << endl;
        return;
    }

    queue<Order> tempQueue;
    bool found = false;

    while (!orders.empty()) {
        Order currentOrder = orders.front();
        orders.pop();

        if (currentOrder.orderId == orderId) {
            found = true;
            // Kembalikan stok ke iPhone yang sesuai
            iPhone* temp = head;
            while (temp != nullptr) {
                if (temp->id == currentOrder.iPhoneId) {
                    temp->stock += currentOrder.quantity;
                    break;
                }
                temp = temp->next;
            }
            cout << "Pesanan dengan ID " << orderId << " telah dibatalkan." << endl;
        }
        else {
            tempQueue.push(currentOrder);
        }
    }

    orders = tempQueue;

    if (!found) {
        cout << "Pesanan dengan ID " << orderId << " tidak ditemukan." << endl;
    }
}

int main() {
    iPhone* iPhoneHead = nullptr;
    iPhone* head = nullptr;
    queue<Order> orderQueue;
    int choice, id, orderId, iPhoneId, quantity, stock, storage;
    string model;
    float price;

    cout << "<===================================>" << endl;
    cout << "||              iMikom             ||" << endl;
    cout << "<===================================>" << endl;
    cout << " " << endl;

    do {
        cout << "<===================================>" << endl;
        cout << "|| 1. Tambah daftar iPhone         ||" << endl;
        cout << "|| 2. Tampilkan daftar iPhone      ||" << endl;
        cout << "|| 3. Perbarui daftar iPhone       ||" << endl;
        cout << "|| 4. Hapus daftar iPhone          ||" << endl;
        cout << "|| 5. Cari iPhone berdasarkan ID   ||" << endl;
        cout << "|| 6. Buat Pesanan                 ||" << endl;
        cout << "|| 7. Tampilkan daftar Pesanan     ||" << endl;
        cout << "|| 8. Proses Pesanan               ||" << endl;
        cout << "|| 9. Batalkan Pesanan             ||" << endl;
        cout << "|| 10.Keluar                       ||" << endl;
        cout << "<===================================>" << endl;

        while (true) {
            cout << "Masukkan pilihan anda: ";
            if (cin >> choice && choice > 0) {
                break;
            }
            else {
                cout << "Input salah. Mohon masukkan angka untuk pilihan menu." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }


        switch (choice) {
        case 1:
            while (true) {
                cout << "Enter iPhone ID: ";
                if (cin >> id && id > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk iPhone ID." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            cin.ignore();

            while (true) {
                cout << "Masukkan model iPhone: ";
                getline(cin, model);
                if (!model.empty()) {
                    break;
                }
                else {
                    cout << "Input kosong. Mohon masukkan nama model." << endl;
                }
            }

            while (true) {
                cout << "Masukkan penyimpanan iPhone (GB): ";
                if (cin >> storage && storage > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk penyimpanan iPhone." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }


            while (true) {
                cout << "Masukkan harga iPhone: Rp. ";
                if (cin >> price && price > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk harga iPhone." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }

            while (true) {
                cout << "Masukkan stock iPhone: ";
                if (cin >> stock && stock >= 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk stock iPhone." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }

            addiPhone(iPhoneHead, id, model, price, stock, storage);
            break;
        case 2:
            displayiPhones(iPhoneHead);
            break;
        case 3:
            while (true) {
                cout << "Masukkan iPhone ID untuk diperbarui: ";
                if (cin >> id && id > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk iPhone ID." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            updateiPhone(iPhoneHead, id);
            break;

        case 4:
            while (true) {
                cout << "Masukkan iPhone ID untuk hapus: ";
                if (cin >> id && id > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk iPhone ID." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            deleteiPhone(iPhoneHead, id);
            break;
        case 5:
            while (true) {
                cout << "Masukkan iPhone ID yang ingin di cari: ";
                if (cin >> id && id > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk iPhone ID" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            searchiPhone(iPhoneHead, id);
            break;
        case 6:
            while (true) {
                displayAvailableiPhones(head);
                cout << "Masukkan ID pembeli: ";
                if (cin >> orderId && orderId > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk ID Pembeli" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }

            while (true) {
                cout << "Masukkan iPhone ID: ";
                if (cin >> iPhoneId && iPhoneId > 0) {
                    break;


                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk iPhone ID" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }

            while (true) {
                cout << "Masukkan jumlah: ";
                if (cin >> quantity && quantity > 0) {
                    break;
                }
                else {
                    cout << "Input salah. Mohon masukkan angka untuk jumlah." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            addOrder(orderQueue, iPhoneHead, orderId, iPhoneId, quantity);
            break;

        case 7:
            displayOrders(orderQueue, iPhoneHead);

            break;
        case 8:
            processOrder(orderQueue, iPhoneHead);

            break;
        case 9:
            cout << "Masukkan ID Pesanan yang akan dibatalkan: ";
            cin >> orderId;
            cancelOrder(orderQueue, orderId, iPhoneHead);
            break;
        case 10:
            cout << "Keluar program." << endl;

            break;
        default:
            cout << "Pilihan salah. Silahkan coba lagi." << endl;
        }
    } while (choice != 10);

    // Bersihkan memori untuk iPhone
    while (iPhoneHead != nullptr) {
        iPhone* temp = iPhoneHead;
        iPhoneHead = iPhoneHead->next;
        delete temp;
    }

    return 0;
}