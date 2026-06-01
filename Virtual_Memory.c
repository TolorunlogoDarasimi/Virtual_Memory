#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


void memory_error_msg(){
    printf("Can't lend! More than available memory\n");
}

int main()
{
    size_t total_memory = 0;
    size_t to_rent = 0;
    int choice;
    bool not_finished = true;

    printf("Admin: Enter the available memory in bytes: ");
    if(scanf("%zu", &total_memory) != 1){
        printf("Invalid input\n");
        return 1;
    }

    void *memory = malloc(total_memory);
    if(memory == NULL && total_memory > 0){
        printf("Memory allocation failed\n");
        return 1;
    }

    while(not_finished){
        printf("Enter the amount of memory to borrow: ");
        if(scanf("%zu", &to_rent) != 1){
            printf("Invalid input\n");
            break;
        }
        printf("Enter the data type\n");
        printf("1. integer\n");
        printf("2. for character\n");
        printf("3. for double\n");
        printf("4. for long\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if(to_rent > total_memory){
            memory_error_msg();
        }else{
            if(choice == 1){
                to_rent *= sizeof(int);
            }else if(choice == 2){
                to_rent *= sizeof(char);
            }else if(choice == 3){
                to_rent *= sizeof(double);
            }else if(choice == 4){
                to_rent *= sizeof(long);
            }else{
                printf("Invalid choice!\n");
                continue;
            }
            if(to_rent >  total_memory){
                memory_error_msg();
            }else{
                total_memory -= to_rent;
            }

            printf("Borrowed memory: %zu\n", to_rent);
            printf("Available memory: %.zu\n", total_memory);

            if(memory == 0){
                not_finished = false;
                return 1; //...........
            }
        }
    }
    free(memory);


    return 0;
}
