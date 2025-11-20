#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void inputStudents(struct Student students[], int *n) {
    printf("Nhap so luong hoc sinh: ");
    scanf("%d", n);

    for (int i = 0; i < *n; i++) {
        printf("\n--- Hoc sinh thu %d ---\n", i + 1);
        printf("Nhap ten: ");
        fflush(stdin);
        fgets(students[i].name, 50, stdin);

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap diem: ");
        scanf("%f", &students[i].grade);

        fflush(stdin);
    }
}


void displayStudents(struct Student students[], int n) {
    if (n == 0) {
        printf("\nChua co du lieu hoc sinh!\n");
        return;
    }

    printf("\n===== DANH SACH HOC SINH =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nHoc sinh %d:\n", i + 1);
        printf("Ten: %s", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("Diem: %.2f\n", students[i].grade);
    }
}


void avgGrade(struct Student students[], int n) {
    if (n == 0) {
        printf("\nChua co du lieu de tinh diem trung binh!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += students[i].grade;
    }

    printf("\nDiem trung binh cua tat ca hoc sinh = %.2f\n", sum / n);
}

int main() {
    struct Student students[100];
    int n = 0;
    int choice;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh\n");
        printf("4. Thoat\n");
        printf("Moi chon: ");
        scanf("%d", &choice);
        fflush(stdin);

        switch (choice) {
            case 1:
                inputStudents(students, &n);
                break;
            case 2:
                displayStudents(students, n);
                break;
            case 3:
                avgGrade(students, n);
                break;
            case 4:
                printf("\nThoat chuong trinh.\n");
                break;
            default:
                printf("\nLua chon khong hop le!\n");
        }

    } while (choice != 4);

    return 0;
}

