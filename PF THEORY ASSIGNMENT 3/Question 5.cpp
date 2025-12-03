#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **lines = NULL;
int count = 0;
int capacity = 2;

void expand() {
    capacity *= 2;
    lines = (char**) realloc(lines, capacity * sizeof(char*));
}

void insertLine(int index, char *text) {
    if (count == capacity) expand();

    for (int i = count; i > index; i--) {
        lines[i] = lines[i - 1];
    }

    lines[index] = (char*) malloc(strlen(text) + 1);
    strcpy(lines[index], text);

    count++;
}

void deleteLine(int index) {
    free(lines[index]);

    for (int i = index; i < count - 1; i++) {
        lines[i] = lines[i + 1];
    }

    count--;
}

void printAllLines() {
    printf("\n----- All Lines -----\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i, lines[i]);
    }
}

void shrinkToFit() {
    lines = (char**) realloc(lines, count * sizeof(char*));
    capacity = count;
}

void saveToFile(char *fname) {
    FILE *fp = fopen(fname, "w");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);
    printf("File saved successfully.\n");
}

void loadFromFile(char *fname) {
    FILE *fp = fopen(fname, "r");
    if (!fp) {
        printf("File not found.\n");
        return;
    }

    char temp[500];
    count = 0;
    capacity = 2;
    lines = (char**) malloc(capacity * sizeof(char*));

    while (fgets(temp, sizeof(temp), fp)) {
        temp[strcspn(temp, "\n")] = 0;

        if (count == capacity) expand();

        lines[count] = (char*) malloc(strlen(temp) + 1);
        strcpy(lines[count], temp);
        count++;
    }

    fclose(fp);
    printf("File loaded successfully.\n");
}

void freeAll() {
    for (int i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
}

int main() {
    lines = (char**) malloc(capacity * sizeof(char*));
    int choice;

    while (1) {
        printf("\nText Editor Menu:\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Show All Lines\n");
        printf("4. Shrink Memory\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            char text[500];
            int index;

            printf("Enter position to insert: ");
            scanf("%d", &index);
            getchar();

            printf("Enter text: ");
            fgets(text, sizeof(text), stdin);
            text[strcspn(text, "\n")] = 0;

            insertLine(index, text);
        }

        else if (choice == 2) {
            int index;
            printf("Enter index to delete: ");
            scanf("%d", &index);

            if (index >= 0 && index < count)
                deleteLine(index);
            else
                printf("Invalid index.\n");
        }

        else if (choice == 3) {
            printAllLines();
        }

        else if (choice == 4) {
            shrinkToFit();
            printf("Memory shrunk.\n");
        }

        else if (choice == 5) {
            char name[100];
            printf("Enter file name to save: ");
            scanf("%s", name);
            saveToFile(name);
        }

        else if (choice == 6) {
            char name[100];
            printf("Enter file name to load: ");
            scanf("%s", name);
            loadFromFile(name);
        }

        else if (choice == 7) {
            freeAll();
            printf("Closing editor.\n");
            break;
        }

        else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

