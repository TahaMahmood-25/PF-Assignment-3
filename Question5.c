#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errors.h>

int main () {
    char **line = NULL;
    int size = 0;
    int capacity = 2;
    
    line = malloc(capacity * sizeof(char*));

    while (1) {
        printf("Enter 1 to Add line\n");
        printf("Enter 2 to Insert line\n");
        printf("Enter 3 to Delete line\n");
        printf("Enter 4 to Print line\n");
        printf("Enter 5 to Exit line\n");
        printf("Enter 6 to Save to file line\n");
        printf("Enter 7 to Load from file line\n");
        printf("Enter 8 to Shrink-to-fit line\n");
        printf("Enter 9 to Exit line\n");

        int choice;
        scanf("%d", &choice);
        getchar();
        
        if (choice == 1) {
            if (size == capacity) {
                capacity = capacity * 2;
                line = realloc(line, capacity * sizeof(char*));
            }

            char temp[500];
            printf("Enter line\n");
            fgets(temp, 500, stdin);
            temp[strcspn(temp, "\n")] = '\0';

            line[size] = malloc(strlen(temp) + 1);

            strcpy(line[size], temp);
            size++;
        }
        else if (choice == 2) {
            int position;
            printf("Enter line number \n");
            scanf("%d", &position);
            getchar();

            if (size == capacity) {
                capacity = capacity *2;
                line = realloc(line, capacity * sizeof(char*));
            }
            
            if (position < 1) {
                position = 1;
            }
            if (position > size +1) {
                position=size +1;
            }

            for (int i = size; i >= position; i--) {
                line[i] = line[i-1];
            }

            char temp[500];
            printf("Enter line\n");
            fgets(temp, 500, stdin);
            temp[strcspn(temp, "\n")] = '\0';
            
            line[position -1 ] = malloc(strlen(temp) + 1);
            strcpy(line[position-1], temp);

            size++;
        }

        else if(choice == 3) {
            int position;
            printf("tELL THe line number to delte\n");
            scanf("%d", &position);

            getchar();

            if (position >= 1 && position <= size) {
                free(line[position -1]);

                for (int i = position - 1; i < size - 1; i++){
                    line[i] = line[i+1];
                    }
                size--;
            }
        }
        else if( choice == 4) {
            for (int i = 0; i < size; i++) {
                printf("%d %s\n", i+1,line[i]);
            }
        }

        else if (choice == 5) {
            char fname[500];
            printf("Enter filename to search\n");
            if (!fgets(fname, sizeof(fname), stdin)) {
                fname[0] = '\0';
            }
            fname[strcspn(fname, "\n")] = '\0';

            FILE *f = fopen(fname, "w");
            if (!f) { perror("fopen"); continue; }
            for (int i = 0; i < size; i++) {
                fprintf(f, "%s\n", line[i]);
        }
            fclose(f);
            printf("Saved %d lines to %s\n", size, fname);
        }

        else if (choice == 6) {
            char fname[512];
            printf("Enter filename to load from: ");
            if (!fgets(fname, sizeof(fname), stdin)) fname[0] = '\0';
            fname[strcspn(fname, "\n")] = '\0';

            FILE *f = fopen(fname, "r");
            if (!f) { perror("fopen"); continue; }

            for (int i = 0; i < size; i++) free(line[i]);
            size = 0;

            char buf[2000];
            while (fgets(buf, sizeof(buf), f)) {
                buf[strcspn(buf, "\n")] = '\0';
                if (size == capacity) {
                    capacity *= 2;
                    char **tmp = realloc(line, capacity * sizeof(char*));
                    if (!tmp) { perror("realloc"); fclose(f); break; }
                    line = tmp;
                }
                line[size] = malloc(strlen(buf) + 1);
                if (!line[size]) { perror("malloc"); fclose(f); break; }
                strcpy(line[size], buf);
                size++;
            }
            fclose(f);
            printf("Loaded %d lines from %s\n", size, fname);
        }
        else if (choice == 7) {
            if (size == 0) {
                free(line);
                capacity = 1;
                line = malloc(capacity * sizeof(char*));
                if (!line) { perror("malloc"); break; }
            } else {
                char **tmp = realloc(line, size * sizeof(char*));
                if (!tmp && size > 0) { perror("realloc"); break; }
                line = tmp;
                capacity = size;
            }
            printf("Shrink-to-fit done. Capacity = %d, Size = %d\n", capacity, size);
        }
        else if (choice == 8) {
            break;
        }
        }
        
    
    for (int i = 0; i < size; i++) {
        free(line[i]);
    }
    free(line);
    return 0;
}