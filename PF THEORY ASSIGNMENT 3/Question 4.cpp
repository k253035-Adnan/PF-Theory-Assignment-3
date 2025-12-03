#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int pop;
    int used;
};

int findBook(struct Book b[], int n, int x) {
    int i;
    for (i = 0; i < n; i++) {
        if (b[i].id == x) return i;
    }
    return -1;
}

int findLeastUsed(struct Book b[], int n) {
    int i, k = 0;
    for (i = 1; i < n; i++) {
        if (b[i].used < b[k].used) {
            k = i;
        }
    }
    return k;
}

int main() {
    int cap, Q;
    
    printf("Enter shelf capacity and number of operations: ");
    scanf("%d %d", &cap, &Q);

    struct Book shelf[200];
    int count = 0;
    int time = 1;

    while (Q--) {

        char op[10];
        printf("\nEnter operation (ADD x y / ACCESS x): ");
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            int x, y;
            printf("Enter Book ID and Popularity: ");
            scanf("%d %d", &x, &y);

            int idx = findBook(shelf, count, x);

            if (idx != -1) {
                shelf[idx].pop = y;
                shelf[idx].used = time++;
            }
            else {
                if (count == cap) {
                    int old = findLeastUsed(shelf, count);
                    for (int i = old; i < count - 1; i++) {
                        shelf[i] = shelf[i + 1];
                    }
                    count--;
                }

                shelf[count].id = x;
                shelf[count].pop = y;
                shelf[count].used = time++;
                count++;
            }

            printf("Book added or updated successfully.\n");
        }

        else if (strcmp(op, "ACCESS") == 0) {
            int x;
            printf("Enter Book ID to access: ");
            scanf("%d", &x);

            int idx = findBook(shelf, count, x);

            if (idx == -1) {
                printf("-1\n");
            } else {
                printf("%d\n", shelf[idx].pop);
                shelf[idx].used = time++;
            }
        }

        else {
            printf("Invalid command. Use ADD or ACCESS.\n");
        }
    }

    return 0;
}

