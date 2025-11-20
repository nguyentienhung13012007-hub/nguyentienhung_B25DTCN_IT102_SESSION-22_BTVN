#include <stdio.h>
#include <string.h>

struct NgaySinh {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct NgaySinh ngaySinh;
    char diaChi[100];
    char dienThoai[15];
};


void nhap1SV(struct SinhVien *sv) {
    fflush(stdin);
    printf("Nhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    fflush(stdin);

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}


void nhapDanhSach(struct SinhVien ds[], int *n) {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", n);
    fflush(stdin);
    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhap sinh vien thu %d ---\n", i + 1);
        nhap1SV(&ds[i]);
    }
}


void hienThi(struct SinhVien ds[], int n) {
    printf("\n===== DANH SACH SINH VIEN =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        printf("Ma SV: %s\n", ds[i].maSV);
        printf("Ho ten: %s\n", ds[i].hoTen);
        printf("Ngay sinh: %02d/%02d/%04d\n", 
            ds[i].ngaySinh.ngay, 
            ds[i].ngaySinh.thang, 
            ds[i].ngaySinh.nam);
        printf("Dia chi: %s\n", ds[i].diaChi);
        printf("Dien thoai: %s\n", ds[i].dienThoai);
    }
}

void themSinhVien(struct SinhVien ds[], int *n) {
    printf("\n--- Them sinh vien moi ---\n");
    nhap1SV(&ds[*n]);
    (*n)++;
}

int timTheoMa(struct SinhVien ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            return i;
        }
    }
    return -1;
}


void xoaSinhVien(struct SinhVien ds[], int *n) {
    char ma[20];
    printf("Nhap ma sinh vien can xoa: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*n)--;

    printf("Da xoa thanh cong.\n");
}

void capNhatSinhVien(struct SinhVien ds[], int n) {
    char ma[20];
    printf("Nhap ma sinh vien can cap nhat: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("\n--- Nhap thong tin moi ---\n");
    nhap1SV(&ds[pos]);
    printf("Cap nhat thanh cong!\n");
}

void sapXepTheoTen(struct SinhVien ds[], int n) {
    struct SinhVien temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}


int main() {
    struct SinhVien ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien\n");
        printf("6. Sap xep theo ho ten (A-Z)\n");
        printf("7. Tim sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        fflush(stdin);

        switch (choice) {
            case 1: nhapDanhSach(ds, &n); break;
            case 2: hienThi(ds, n); break;
            case 3: themSinhVien(ds, &n); break;
            case 4: xoaSinhVien(ds, &n); break;
            case 5: capNhatSinhVien(ds, n); break;
            case 6: sapXepTheoTen(ds, n); break;
            case 7: {
                char ma[20];
                printf("Nhap ma sinh vien: ");
                fgets(ma, sizeof(ma), stdin);
                ma[strcspn(ma, "\n")] = '\0';

                int vt = timTheoMa(ds, n, ma);
                if (vt == -1) printf("Khong tim thay!\n");
                else {
                    printf("\nThong tin sinh vien:\n");
                    printf("Ma SV: %s\n", ds[vt].maSV);
                    printf("Ho ten: %s\n", ds[vt].hoTen);
                    printf("Ngay sinh: %02d/%02d/%04d\n",
                           ds[vt].ngaySinh.ngay,
                           ds[vt].ngaySinh.thang,
                           ds[vt].ngaySinh.nam);
                    printf("Dia chi: %s\n", ds[vt].diaChi);
                    printf("Dien thoai: %s\n", ds[vt].dienThoai);
                }
                break;
            }
            case 8:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 8);

    return 0;
}

