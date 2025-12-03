#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    char batch[32];
    char membership[8];
    char regDate[11];
    char dob[11];
    char interest;
} Student;

int main() {
    Student *students = NULL;
    int count = 0;
    int capacity = 0;   
    const char *filname= "members.dat";
    
    FILE  *f = fopen(filname, "rb");
    if (f) {
        Student temp;
        while (fread(&temp, sizeof(Student), 1, f) == 1) {
            if (count == capacity) {
                if (capacity == 0) {
                    capacity = 8;
                }
                else {
                    capacity = capacity * 2;
                }
                students = realloc(students, capacity * sizeof(Student));
            }
            students[count] = temp;
            count++;
        }
        fclose(f);
    }
    while (1) {
        int choice;
        printf("Press 1 to Add Student\n");
        printf("Press 2 to Update Student\n");
        printf("Press 3 to Delete Student\n");
        printf("Press 4 to View all\n");
        printf("Press 5 to get batch report\n");
        printf("Press 6 to exit \n");
        scanf("%d", &choice);
        getchar();
        
        if (choice == 1) {
            if (count == capacity) {
                if (capacity == 0) {
                    capacity= 8;
                }
                else {
                    capacity = capacity * 2;
                }
                students = realloc(students, capacity * sizeof(Student));
            }
            Student s;
            printf("Enter ID\n");
            scanf("%d", &s.id);
            getchar();

            printf("Enter name \n");
            fgets(s.name, 100, stdin);
            s.name[strcspn(s.name,"\n")] = 0;

            printf("Enter Batch\n");
            fgets(s.batch, 32, stdin);
            s.batch[strcspn(s.batch,"\n")] = 0;

            printf("Enter Membership\n");
            fgets(s.membership, 32, stdin);
            s.membership[strcspn(s.membership,"\n")] = 0;

            printf("Enter Registration Date \n");
            fgets(s.regDate, 32, stdin);
            s.regDate[strcspn(s.regDate,"\n")] = 0;
            
            printf("Enter Date of birth\n");
            fgets(s.dob, 32, stdin);
            s.dob[strcspn(s.dob,"\n")] = 0;

            printf("Enter Interest \n");
            scanf("%c", &s.interest);
            getchar(); 


            students[count] = s;
            count++;

            f = fopen(filname, "wb");
            fwrite(students, sizeof(Student), count, f);
            fclose(f);
        }
        else if (choice == 2) {
            int id;
            printf("Enter ID to update\n");
            scanf("%d", &id);
            getchar();

            for (int i = 0; i < count; i++) {
                if (students[i].id == id){
                    printf("New batch: \n");
                    fgets(students[i].batch, 32, stdin);
                    students[i].batch[strcspn(students[i].batch,"\n")]=0;
                    printf("New Membership: ");
                    fgets(students[i].membership,8,stdin);
                    students[i].membership[strcspn(students[i].membership,"\n")]=0;
                    break;
                } 
            }
            f = fopen(filname, "wb");
                fwrite(students, sizeof(Student), count, f);
                fclose(f);
        }
        else if (choice == 3)  {
            int id;
            printf("Enter ID To delete \n ");
            scanf("%d", &id);
            getchar();

            int j = 0;
            for (int i = 0; i < count; i++) {
                if (students[i].id != id) {
                    students[j] = students[i];
                    j++;
                }
            }
            count = j;
            f = fopen(filname, "wb");
            fwrite(students, sizeof(Student), count, f);
            fclose(f);
        }
        else if (choice == 4) {
            for (int i = 0; i < count; i++) {
                printf("%d | %s | %s | %s | %s | %s | %c", students[i].id, students[i].name, students[i].batch, students[i].membership, students[i].regDate, students[i].dob, students[i].interest);
            }
        } 
        else if (choice == 5) {
            char batch[32], interest[8];
            printf("Batch: "); fgets(batch,32,stdin); batch[strcspn(batch,"\n")]=0;
            printf("Interest: "); fgets(interest,8,stdin); interest[strcspn(interest,"\n")]=0;
            for (int i = 0; i < count; i++) {
                if (strcmp(students[i].batch,batch)==0 && strcmp(students[i].interest,interest)==0) {
                    printf("%d | %s | %s | %s\n", students[i].id, students[i].name, students[i].membership, students[i].regDate);
                }
            }
        }

        else if (choice == 6) {
            break;
        }
        }
        free (students);
        return 0;
    }
