#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[100];
    char batch[20];
    char type[20];
    char reg[20];
    char dob[20];
    char interest[20];
};

struct Student arr[200];
int count = 0;

void loadDatabase() {
    FILE *fp = fopen("members.dat", "rb");
    if (!fp) return;

    count = fread(arr, sizeof(struct Student), 200, fp);
    fclose(fp);
}

void saveDatabase() {
    FILE *fp = fopen("members.dat", "wb");
    fwrite(arr, sizeof(struct Student), count, fp);
    fclose(fp);
}

int exists(int id) {
    for (int i = 0; i < count; i++)
        if (arr[i].id == id) return 1;
    return 0;
}

void addStudent() {
    struct Student s;

    printf("Enter ID: ");
    scanf("%d", &s.id);

    if (exists(s.id)) {
        printf("ID already exists.\n");
        return;
    }

    printf("Enter Name: ");
    scanf("%s", s.name);

    printf("Enter Batch: ");
    scanf("%s", s.batch);

    printf("Enter Membership Type: ");
    scanf("%s", s.type);

    printf("Enter Registration Date: ");
    scanf("%s", s.reg);

    printf("Enter Date of Birth: ");
    scanf("%s", s.dob);

    printf("Enter Interest: ");
    scanf("%s", s.interest);

    arr[count++] = s;
    saveDatabase();

    printf("Student added.\n");
}

void updateStudent() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (arr[i].id == id) {
            printf("Enter new batch: ");
            scanf("%s", arr[i].batch);

            printf("Enter new membership type: ");
            scanf("%s", arr[i].type);

            saveDatabase();
            printf("Updated.\n");
            return;
        }
    }
    printf("Student not found.\n");
}

void deleteStudent() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    int pos = -1;
    for (int i = 0; i < count; i++)
        if (arr[i].id == id) pos = i;

    if (pos == -1) {
        printf("Student not found.\n");
        return;
    }

    for (int i = pos; i < count - 1; i++)
        arr[i] = arr[i + 1];

    count--;
    saveDatabase();

    printf("Deleted.\n");
}

void displayAll() {
    printf("\nAll Students:\n");
    for (int i = 0; i < count; i++) {
        printf("%d %s %s %s %s %s %s\n",
               arr[i].id, arr[i].name, arr[i].batch, arr[i].type,
               arr[i].reg, arr[i].dob, arr[i].interest);
    }
}

void batchReport() {
    char b[20];
    printf("Enter batch to list: ");
    scanf("%s", b);

    printf("\nBatch %s Students:\n", b);

    for (int i = 0; i < count; i++) {
        if (strcmp(arr[i].batch, b) == 0) {
            printf("%d %s %s\n",
                   arr[i].id, arr[i].name, arr[i].type);
        }
    }
}


int main() {
    loadDatabase();

    int choice;
    while (1) {
        printf("\nMenu:\n");
        printf("1. Add Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Batch-wise Report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) addStudent();
        else if (choice == 2) updateStudent();
        else if (choice == 3) deleteStudent();
        else if (choice == 4) displayAll();
        else if (choice == 5) batchReport();
        else if (choice == 6) {
            printf("Saving and exiting...\n");
            saveDatabase();
            break;
        }
        else printf("Invalid choice.\n");
    }

    return 0;
}

