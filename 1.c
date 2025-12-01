#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100
#define MAX_HISTORY 1000

typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status; // 1 = còn sử dụng, 0 = hết hạn / khóa
} Product;

// ===== Transaction struct + history =====
typedef struct {
    char productId[10];
    char productName[50];
    char type[10]; // "NHAP" hoặc "XUAT"
    int qty;
    int beforeQty;
    int afterQty;
} Transaction;

Transaction history[MAX_HISTORY];
int historyCount = 0;

//  MẢNG LƯU SẢN PHẨM //
Product products[MAX_PRODUCTS];
int productCount = 0;

// ----- NGUYÊN MẪU HÀM -----
int findProductIndex(char id[]);
void printProduct(Product p);
void waitEnter();
void addNewProduct();
void updateProduct();
void lockProduct();
void findMaterial();
void listProducts();
void sortProducts();
void loadSampleData();
void inOutTransaction();
void addHistory(const char id[], const char name[], const char type[], int qty, int beforeQty, int afterQty);
void showHistory();

// ===== Implementation =====

int findProductIndex(char id[]) {
    for(int i = 0; i < productCount; i++){
        if(strcmp(products[i].productId, id) == 0)
            return i;
    }
    return -1;
}

void printProduct(Product p) {
    printf("%-10s | %-20s | %-10s | %5d | %s\n",
           p.productId, p.name, p.unit, p.qty,
           p.status == 1 ? "Con su dung" : "Het han");
}

void waitEnter() {
    printf("\nNhan Enter de tiep tuc...");
    while(getchar() != '\n');
}

// Dữ liệu mẫu
void loadSampleData() {
    Product p1 = {"SP001", "Gao Jasmine", "Kg", 50, 1};
    Product p2 = {"SP002", "Duong Cat", "Kg", 80, 1};
    Product p3 = {"SP003", "Sua Vinamilk", "Hop", 20, 1};
    Product p4 = {"SP004", "Nuoc Ngot", "Chai", 200, 1};
    Product p5 = {"SP005", "Mi Goi", "Goi", 100, 1};

    products[0] = p1;
    products[1] = p2;
    products[2] = p3;
    products[3] = p4;
    products[4] = p5;

    productCount = 5;
}

// Thêm lịch sử
void addHistory(const char id[], const char name[], const char type[], int qty, int beforeQty, int afterQty) {
    if(historyCount >= MAX_HISTORY) return;
    strcpy(history[historyCount].productId, id);
    strcpy(history[historyCount].productName, name);
    strcpy(history[historyCount].type, type);
    history[historyCount].qty = qty;
    history[historyCount].beforeQty = beforeQty;
    history[historyCount].afterQty = afterQty;
    historyCount++;
}

// THÊM MỚI
void addNewProduct() {
    if(productCount >= MAX_PRODUCTS){
        printf("\n>>> Danh sach hang hoa da day, them moi that bai!\n");
        waitEnter();
        return;
    }

    Product newProduct;
    char tempId[10];

    printf("\n======= Them mat hang moi =======\n");

    do {
        printf("Nhap ma hang hoa: ");
        if(fgets(tempId, sizeof(tempId), stdin) == NULL) continue;
        tempId[strcspn(tempId, "\n")] = 0;

        if(strlen(tempId) == 0){
            printf("Loi! productId khong duoc de trong!\n");
            continue;
        }
        if(findProductIndex(tempId) != -1){
            printf("Loi! productId bi trung!\n");
            continue;
        }
        break;
    } while(1);
    strcpy(newProduct.productId, tempId);

    do {
        printf("Nhap ten hang hoa: ");
        if(fgets(newProduct.name, sizeof(newProduct.name), stdin) == NULL) continue;
        newProduct.name[strcspn(newProduct.name, "\n")] = 0;

        if(strlen(newProduct.name) == 0){
            printf("Loi! ten hang khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);

    do {
        char buf[20];
        printf("Nhap so luong ton kho: ");
        if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
        buf[strcspn(buf, "\n")] = 0;
        newProduct.qty = atoi(buf);
        if(newProduct.qty < 0){
            printf("Loi! so luong >=0\n");
            continue;
        }
        break;
    } while(1);

    do {
        printf("Nhap don vi hang hoa: ");
        if(fgets(newProduct.unit, sizeof(newProduct.unit), stdin) == NULL) continue;
        newProduct.unit[strcspn(newProduct.unit, "\n")] = 0;

        if(strlen(newProduct.unit) == 0){
            printf("Loi! don vi khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);

    newProduct.status = 1;
    products[productCount++] = newProduct;

    printf("\n>>> Them moi hang hoa thanh cong!\n");
    waitEnter();
}

// CẬP NHẬT SẢN PHẨM
// CẬP NHẬT SẢN PHẨM – BẢN ĐÃ CHỈNH SỬA
void updateProduct() {
    char id[10];
    printf("\nNhap ma hang hoa can cap nhat: ");
    if(fgets(id, sizeof(id), stdin) == NULL) return;
    id[strcspn(id, "\n")] = 0;

    // Kiểm tra mã hợp lệ
    while(strlen(id) == 0){
        printf("Loi! Ma hang khong duoc de trong!\nNhap lai: ");
        if(fgets(id, sizeof(id), stdin) == NULL) continue;
        id[strcspn(id, "\n")] = 0;
    }

    int index = findProductIndex(id);
    while(index == -1){
        printf("Loi! Ma hang '%s' khong ton tai!\n", id);
        printf("Nhap lai ma hang: ");
        if(fgets(id, sizeof(id), stdin) == NULL) continue;
        id[strcspn(id, "\n")] = 0;

        if(strlen(id) == 0){
            printf("Loi! Khong duoc de trong!\n");
            continue;
        }
        index = findProductIndex(id);
    }

    Product *p = &products[index];

    printf("\n===== THONG TIN HIEN TAI =====\n");
    printProduct(*p);

    printf("\n===== CAP NHAT THONG TIN =====\n");

    // --- cập nhật tên ---
    while(1){
        printf("Nhap ten moi (khong bo trong): ");
        if(fgets(p->name, sizeof(p->name), stdin) == NULL) continue;
        p->name[strcspn(p->name, "\n")] = 0;

        if(strlen(p->name) == 0){
            printf("Loi! Ten hang khong duoc de trong!\n");
            continue;
        }
        break;
    }

    // --- cập nhật số lượng ---
    while(1){
        char buf[20];
        printf("Nhap so luong moi: ");
        if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
        buf[strcspn(buf, "\n")] = 0;

        if(strlen(buf) == 0){
            printf("Loi! So luong khong duoc de trong!\n");
            continue;
        }

        int isNum = 1;
        for(int i=0; i<strlen(buf); i++){
            if(buf[i] < '0' || buf[i] > '9'){
                isNum = 0; break;
            }
        }

        if(!isNum){
            printf("Loi! So luong phai la so nguyen >= 0!\n");
            continue;
        }

        p->qty = atoi(buf);
        if(p->qty < 0){
            printf("Loi! So luong phai >= 0!\n");
            continue;
        }

        break;
    }

    // --- cập nhật đơn vị ---
    while(1){
        printf("Nhap don vi moi: ");
        if(fgets(p->unit, sizeof(p->unit), stdin) == NULL) continue;
        p->unit[strcspn(p->unit, "\n")] = 0;

        if(strlen(p->unit) == 0){
            printf("Loi! Don vi khong duoc de trong!\n");
            continue;
        }
        break;
    }

    printf("\n>>> Cap nhat thong tin mat hang '%s' thanh cong!\n", id);
    waitEnter();
}

// QUẢN LÝ TRẠNG THÁI (Khóa / Xóa)
void lockProduct() {
    char buf[10];
    int choice;

    while(1){
        printf("\n======= QUAN LY TRANG THAI =======\n");
        printf("1. Khoa mat hang (status = 0)\n");
        printf("2. Xoa mat hang khoi danh sach\n");
        printf("0. Quay lai menu\n");
        printf("Lua chon: ");

        if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
        buf[strcspn(buf, "\n")] = 0;

        if(strlen(buf) == 0){
            printf("Loi! Lua chon khong duoc de trong!\n");
            continue;
        }

        int isNum = 1;
        for(int i=0;i<strlen(buf);i++){
            if(buf[i] < '0' || buf[i] > '9'){
                isNum = 0;
                break;
            }
        }

        if(!isNum){
            printf("Loi! Vui long nhap so 0-2!\n");
            continue;
        }

        choice = atoi(buf);

        if(choice < 0 || choice > 2){
            printf("Chi duoc chon trong 0 - 2!\n");
            continue;
        }

        break;
    }

    if(choice == 0) return;

    char id[10];
    int index;

    while(1){
        printf("Nhap ma hang: ");
        if(fgets(id, sizeof(id), stdin) == NULL) continue;
        id[strcspn(id, "\n")] = 0;

        if(strlen(id) == 0){
            printf("Loi! Ma hang khong duoc de trong!\n");
            continue;
        }

        index = findProductIndex(id);
        if(index == -1){
            printf("Loi! Mat hang '%s' khong ton tai!\n", id);
            continue;
        }

        break;
    }

    if(choice == 1){
        products[index].status = 0;
        printf(">>> Mat hang '%s' da bi khoa!\n", id);
        waitEnter();
        return;
    }

    if(choice == 2){
        for(int i = index; i < productCount - 1; i++){
            products[i] = products[i + 1];
        }
        productCount--;
        printf(">>> Da xoa mat hang '%s' khoi danh sach!\n", id);
        waitEnter();
        return;
    }
}

// TRA CỨU
void findMaterial() {
    int choice;
    char key[50];
    int found = 0;
    printf("\n1. Tim theo productId\n2. Tim theo ten\nLua chon: ");
    while(1){
        char buf[10];
        if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
        buf[strcspn(buf, "\n")] = 0;

        if(strlen(buf) == 0){
            printf("Lua chon khong duoc de trong! Nhap lai: ");
            continue;
        }
        choice = atoi(buf);
        if(choice != 1 && choice != 2){
            printf("Chi duoc chon 1 hoac 2! Nhap lai: ");
            continue;
        }
        break;
    }

    if(choice == 1){
        while(1){
            printf("Nhap productId can tim: ");
            if(fgets(key, sizeof(key), stdin) == NULL) continue;
            key[strcspn(key, "\n")] = 0;

            if(strlen(key) == 0){
                printf("productId khong duoc de trong!\n");
                continue;
            }
            break;
        }

        printf("\nKet qua tim kiem:\n");
        printf("%-10s | %-20s | %-10s | %5s | %s\n",
               "ID", "Ten", "Don vi", "SL", "Trang thai");

        for(int i = 0; i < productCount; i++){
            if(strcmp(products[i].productId, key) == 0){
                printProduct(products[i]);
                found = 1;
            }
        }
    } else {
        while(1){
            printf("Nhap ten hang can tim: ");
            if(fgets(key, sizeof(key), stdin) == NULL) continue;
            key[strcspn(key, "\n")] = 0;

            if(strlen(key) == 0){
                printf("Ten hang khong duoc de trong!\n");
                continue;
            }
            break;
        }

        printf("\nKet qua tim kiem:\n");
        printf("%-10s | %-20s | %-10s | %5s | %s\n",
               "ID", "Ten", "Don vi", "SL", "Trang thai");

        for(int i = 0; i < productCount; i++){
            if(strstr(products[i].name, key) != NULL){
                printProduct(products[i]);
                found = 1;
            }
        }
    }

    if(!found)
        printf(">>> Khong tim thay thong tin nao!\n");

    waitEnter();
}

// HIỂN THỊ DANH SÁCH
void listProducts() {
    if(productCount == 0){
        printf("\nDanh sach hang hoa rong!\n");
        waitEnter();
        return;
    }

    int pageSize = 3;
    int totalPages = (productCount + pageSize - 1) / pageSize;
    int currentPage = 0;
    char buf[20];

    while(1) {
        system("cls");
        printf("\n=========================== DANH SACH HANG HOA ============================\n");
        printf("+------------+----------------------+------------+--------+----------------+\n");
        printf("| Ma hang    | Ten hang             | Don vi     |  SL    | Trang thai     |\n");
        printf("+------------+----------------------+------------+--------+----------------+\n");

        int start = currentPage * pageSize;
        int end = start + pageSize;
        if(end > productCount) end = productCount;

        for(int i = start; i < end; i++){
            Product p = products[i];
            printf("| %-10s | %-20s | %-10s | %6d | %-14s |\n",
                   p.productId, p.name, p.unit, p.qty,
                   p.status == 1 ? "Con su dung" : "Het han");
        }

        printf("+------------+----------------------+------------+--------+----------------+\n");
        printf("Trang %d/%d\n", currentPage + 1, totalPages);
        printf("[N] Next  |  [P] Previous  |  [Q] Quay lai menu\n");

        while(1) {
            printf("Lua chon: ");
            if(fgets(buf, sizeof(buf), stdin) == NULL) continue;

            buf[strcspn(buf, "\n")] = 0; // xóa newline

            if(strlen(buf) == 0) {
                printf("Loi! Lua chon khong duoc de trong!\n");
                continue;
            }

            char c = buf[0];

            if(c=='N' || c=='n') {
                if(currentPage < totalPages - 1)
                    currentPage++;
                break;
            }
            else if(c=='P' || c=='p') {
                if(currentPage > 0)
                    currentPage--;
                break;
            }
            else if(c=='Q' || c=='q') {
                return;  // quay lại menu
            }
            else {
                printf("Loi! Chi duoc nhap N, P hoac Q!\n");
            }
        }
    }
}

// SAP XẾP DANH SÁCH
void sortProducts() {
    int choice;
    char buf[10];
    while(1){
        printf("Chon kieu sap xep: 1. Ten (A->Z)  2. So luong (Tang dan)\nLua chon: ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) buf[0] = '\0';
        buf[strcspn(buf, "\n")] = 0;

        if(strlen(buf) == 0){
            printf("Lua chon khong duoc de trong!\n");
            continue;
        }

        choice = atoi(buf);
        if(choice != 1 && choice != 2){
            printf("Chi duoc chon 1 hoac 2!\n");
            continue;
        }
        break;
    }
    if(choice == 1){
        for(int i = 0; i < productCount - 1; i++){
            for(int j = i + 1; j < productCount; j++){
                if(strcmp(products[i].name, products[j].name) > 0){
                    Product temp = products[i];
                    products[i] = products[j];
                    products[j] = temp;
                }
            }
        }
        printf("\n>>> Da sap xep danh sach theo TEN (A -> Z)\n");
    }
    else if(choice == 2){
        for(int i = 0; i < productCount - 1; i++){
            for(int j = i + 1; j < productCount; j++){
                if(products[i].qty > products[j].qty){
                    Product temp = products[i];
                    products[i] = products[j];
                    products[j] = temp;
                }
            }
        }
        printf("\n>>> Da sap xep danh sach theo SO LUONG (tang dan)\n");
    }
    waitEnter();
}

// Xuat nhap hang hoa (ghi history)
void inOutTransaction() {
    char buf[20];
    char id[10];
    int index;
    int qty;
    int choice;

    printf("========== GIAO DICH XUAT / NHAP HANG HOA ==========\n");

    // Chon kieu giao dich
    while(1) {
        printf("Chon loai giao dich:\n");
        printf("1. Nhap hang\n");
        printf("2. Xuat hang\n");
        printf("Lua chon: ");
        if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
        buf[strcspn(buf, "\n")] = 0;

        if(strlen(buf) == 0) {
            printf("Loi! lua chon khong duoc de trong!\n");
            continue;
        }

        int isNumber = 1;
        for(int i = 0; i < (int)strlen(buf); i++) {
            if(buf[i] < '0' || buf[i] > '9') {
                isNumber = 0;
                break;
            }
        }

        if(!isNumber){
            printf("Loi! lua chon phai la so 1 hoac 2!\n");
            continue;
        }

        choice = atoi(buf);
        if(choice != 1 && choice != 2) {
            printf("Chi duoc chon 1 hoac 2!\n");
            continue;
        }

        break;
    }

    // Nhap ma hang
    while(1) {
        printf("Nhap ma hang hoa: ");
        if(fgets(id, sizeof(id), stdin) == NULL) continue;
        id[strcspn(id, "\n")] = 0;

        if (strlen(id) == 0){
            printf("Loi! Ma hang hoa khong duoc de trong!\n");
            continue;
        }

        index = findProductIndex(id);
        if (index == -1) {
            printf("Loi! Ma hang '%s' khong co trong danh sach!\n", id);
            continue;
        }

        // KIEM TRA HANG BI KHOA
        if(products[index].status == 0){
            printf(">>> LOI! Mat hang '%s' dang BI KHOA, KHONG THE giao dich!\n", id);
            waitEnter();
            return;
        }

        break;
    }

    // So luong
    while(1) {
        printf("Nhap so luong: ");
        if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
        buf[strcspn(buf, "\n")] = 0;

        if(strlen(buf) == 0){
            printf("Loi! so luong khong duoc de trong!\n");
            continue;
        }
        int isNumber = 1;
        for(int i = 0; i < (int)strlen(buf); i++){
            if(buf[i] < '0' || buf[i] > '9') {
                isNumber = 0;
                break;
            }
        }
        if(!isNumber){
            printf("Loi! so luong phai la so nguyen duong!\n");
            continue;
        }
        qty = atoi(buf);
        if(qty <= 0){
            printf("Loi! so luong phai > 0!\n");
            continue;
        }
        break;
    }

    Product *p = &products[index];

    // NHAP HANG
    if(choice == 1) {
        int before = p->qty;
        p->qty += qty;
        addHistory(id, p->name, "NHAP", qty, before, p->qty);

        printf(">>> Nhap hang hoa '%s' thanh cong!\n", id);
        printf("So luong moi trong kho: %d\n", p->qty);
        waitEnter();
        return;
    }

    // XUAT HANG
    if(choice == 2){
        if(qty > p->qty){
            printf(">>> Loi! So luong xuat vuot qua so luong hien co!\n");
            printf("Giao dich that bai. So luong kho khong thay doi!\n");
            waitEnter();
            return;
        }
        int before = p->qty;
        p->qty -= qty;
        addHistory(id, p->name, "XUAT", qty, before, p->qty);

        printf(">>> Xuat hang hoa '%s' thanh cong!\n", id);
        printf("So luong moi trong kho: %d\n", p->qty);
        waitEnter();
        return;
    }
}

// Show history
// Show history - CHỈNH SỬA THEO LOGIC TÌM KIẾM BẰNG productId
void showHistory() {
    char productId[10];
    int totalTrans = 0; // Biến đếm số lượng giao dịch tìm thấy
    int found = 0;      // Cờ báo tìm thấy giao dịch

    system("cls");
    printf("========== LICH SU GIAO DICH THEO MA HANG HOA ==========\n");

    if(historyCount == 0){
        printf("Chua co giao dich nao duoc ghi nhan!\n");
        waitEnter();
        return;
    }

    // 1. Nhập input và Validation (Mã hàng hoá không trống)
    while(1){
        printf("Nhap ma hang hoa (productId) can xem lich su: ");
        if(fgets(productId, sizeof(productId), stdin) == NULL) continue;
        productId[strcspn(productId, "\n")] = 0;

        if(strlen(productId) == 0){
            printf("Loi! Ma hang hoa khong duoc de trong!\n");
            continue;
        }
        break;
    }

    // Bắt đầu hiển thị tiêu đề
    printf("\nKet qua tim kiem lich su cho vat tu: %s\n", productId);
    printf("--------------------------------------------------------------------------\n");
    printf("%-10s | %-20s | %-6s | %-6s | %-6s | %-6s\n",
           "MaHang", "TenHang", "Loai", "SL", "Truoc", "Sau");
    printf("--------------------------------------------------------------------------\n");

    // 2. Vòng lặp tìm kiếm và hiển thị (Logic xử lý)
    for(int i = 0; i < historyCount; i++){
        Transaction h = history[i];

        // Nếu matId (h.productId) == productId (input)
        if(strcmp(h.productId, productId) == 0){
            // Hiển thị thông tin nhập/xuất
            printf("%-10s | %-20s | %-6s | %-6d | %-6d | %-6d\n",
                   h.productId, h.productName, h.type, h.qty, h.beforeQty, h.afterQty);
            
            // Tăng biến đếm
            totalTrans++;
            found = 1; // Đặt cờ báo đã tìm thấy
        }
    }
    printf("--------------------------------------------------------------------------\n");

    // 3. Kiểm tra kết quả và đưa ra Output
    if(found) {
        // Case 1: Có giao dịch
        printf(">>> Vat tu '%s' co %d giao dich nhap/xuat.\n", productId, totalTrans);
    } else {
        // Case 2: Không có giao dịch
        printf(">>> Thong bao: Vat tu '%s' chua co giao dich nhap/xuat.\n", productId);
    }

    waitEnter();
}

// MAIN
int main() {
    loadSampleData(); // nạp dữ liệu mẫu

    char buf[10];
    int choice;

    do {
        system("cls");
        printf("========================================\n");
        printf("|  GROCERY STORE MANAGEMENT SYSTEM     |\n");
        printf("========================================\n");
        printf("|1. Them mat hang moi                  |\n");
        printf("|2. Cap nhat thong tin                 |\n");
        printf("|3. Quan ly trang thai                 |\n");
        printf("|4. Tra cuu                            |\n");
        printf("|5. Danh sach                          |\n");
        printf("|6. Sap xep danh sach hang hoa         |\n");
        printf("|7. Giao dich xuat/nhap                |\n");
        printf("|8. Lich su giao dich                  |\n");
        printf("|0. Thoat                              |\n");
        printf("========================================\n");

        while(1){
            printf("Lua chon: ");
            if(fgets(buf, sizeof(buf), stdin) == NULL) continue;
            buf[strcspn(buf, "\n")] = 0;
            if(strlen(buf) == 0) 
			continue;
            choice = atoi(buf);
            break;
        }

        switch(choice){
            case 1: addNewProduct(); break;
            case 2: updateProduct(); break;
            case 3: lockProduct(); break;
            case 4: findMaterial(); break;
            case 5: listProducts(); break;
            case 6: sortProducts(); break;
            case 7: inOutTransaction(); break;
            case 8: showHistory(); break;
            case 0: printf("Thoat chuong trinh...\n"); break;
            default: printf("Lua chon khong hop le!\n"); waitEnter();
        }
    } while(choice != 0);

    return 0;
}
