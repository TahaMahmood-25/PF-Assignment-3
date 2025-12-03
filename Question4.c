#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int popularity;
} book;

int main () {
    int capacity, Qty;
    printf("Enter capacity\n");
    scanf("%d", &capacity);

    printf("Enter quantity \n");
    scanf("%d", &Qty);

    book *shelf = malloc(capacity * sizeof(book));
    int size = 0;

    for (int i = 0; i < Qty; i++) {
        char command[10];
        scanf("%s", command);

        if (command[0] == 'A' && command[1] == 'D') {
            int id, pop;
            scanf("%d %d", &id, &pop);

            int found = 0;
            for (int j = 0; j < size; j++) {
                if (shelf[j].id == id) {
                    shelf[j].popularity = pop;
                    found = j;
                    break;
                }
            }

            if (found == 0) {
                if (size < capacity) {
                    shelf[size].id = id;
                    shelf[size].popularity = pop;
                    size++;
                }
                else {
                    for (int i = 1; i < size; i++) {
                        shelf[i-1] = shelf[i];
                    }
                    shelf[size-1].id = id;
                    shelf[size-1].popularity = pop;
                }
            }
        }
        else if (command[0] == 'A' && command[1] == 'C') {
            int id;
            scanf("%d", &id);

            int found = 0;
            for (int i = 0; i < size; i++) {
                if (shelf[i].id == id) {
                    printf("%d\n", shelf[i].popularity);
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                printf("-1\n");
            }
        }
    }

}