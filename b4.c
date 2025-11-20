#include <stdio.h>
#include <string.h>

struct Ngay {
    int ngay, thang, nam;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Ngay ngayDat;
    double tongTien;
    char trangThai[20]; 
};


void nhap1DonHang(struct DonHang *dh) {
    fflush(stdin);
    printf("Nhap ma don hang: ");
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Nhap ngay dat hang (dd mm yyyy): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);

    printf("Nhap tong tien: ");
    scanf("%lf", &dh->tongTien);
    fflush(stdin);

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void nhapDanhSach(struct DonHang ds[], int *n) {
    printf("Nhap so luong don hang: ");
    scanf("%d", n);
    fflush(stdin);
    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhap don hang thu %d ---\n", i + 1);
        nhap1DonHang(&ds[i]);
    }
}


void hienThi(struct DonHang ds[], int n) {
    printf("\n===== DANH SACH DON HANG =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nDon hang %d:\n", i + 1);
        printf("Ma DH: %s\n", ds[i].maDH);
        printf("Ten KH: %s\n", ds[i].tenKH);
        printf("Ngay dat: %02d/%02d/%d\n",
               ds[i].ngayDat.ngay,
               ds[i].ngayDat.thang,
               ds[i].ngayDat.nam);
        printf("Tong tien: %.2lf\n", ds[i].tongTien);
        printf("Trang thai: %s\n", ds[i].trangThai);
    }
}


int timTheoMa(struct DonHang ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            return i;
        }
    }
    return -1;
}

void capNhatTrangThai(struct DonHang ds[], int n) {
    char ma[20];
    printf("Nhap ma don hang can cap nhat: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
    fgets(ds[pos].trangThai, sizeof(ds[pos].trangThai), stdin);
    ds[pos].trangThai[strcspn(ds[pos].trangThai, "\n")] = '\0';

    printf("Cap nhat thanh cong!\n");
}


void xoaDonHang(struct DonHang ds[], int *n) {
    char ma[20];
    printf("Nhap ma don hang can xoa: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*n)--;

    printf("Xoa thanh cong!\n");
}

void sapXepTheoTongTien(struct DonHang ds[], int n) {
    struct DonHang temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].tongTien > ds[j].tongTien) {
                temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void timKiemDonHang(struct DonHang ds[], int n) {
    char ma[20];
    printf("Nhap ma don hang can tim: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang!\n");
    } else {
        printf("\n===== THONG TIN DON HANG =====\n");
        printf("Ma DH: %s\n", ds[pos].maDH);
        printf("Ten KH: %s\n", ds[pos].tenKH);
        printf("Ngay dat: %02d/%02d/%d\n",
               ds[pos].ngayDat.ngay,
               ds[pos].ngayDat.thang,
               ds[pos].ngayDat.nam);
        printf("Tong tien: %.2lf\n", ds[pos].tongTien);
        printf("Trang thai: %s\n", ds[pos].trangThai);
    }
}


int main() {
    struct DonHang ds[100];
    int n = 0;
    int chon;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap danh sach don hang\n");
        printf("2. Hien thi tat ca don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &chon);
        fflush(stdin);

        switch (chon) {
            case 1: nhapDanhSach(ds, &n); break;
            case 2: hienThi(ds, n); break;
            case 3: capNhatTrangThai(ds, n); break;
            case 4: xoaDonHang(ds, &n); break;
            case 5: sapXepTheoTongTien(ds, n); break;
            case 6: timKiemDonHang(ds, n); break;
            case 7: printf("Thoat chuong trinh...\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (chon != 7);

    return 0;
}

