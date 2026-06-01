#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


void memory_error_msg(){
    printf("Can't lend! More than available memory\n");
}

int main()
{
    size_t total_memory = 0;
    size_t rented_memory = 0;
    size_t memory_left = 0;
    size_t to_rent = 0;
    int choice;
    bool not_finished = true;


    printf("Admin: Enter the available memory in bytes: ");
    if(scanf("%zu", &total_memory) != 1){
        printf("Invalid input\n");
        return 1;
    }
    if(total_memory < 1){
        printf("Invalid input! \n");
    }

    void *memory = malloc(total_memory * sizeof(char));
    if(memory == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }
    memory_left = total_memory;
    while(not_finished){

        printf("Enter the data type to be borrowed\n");
        printf("1. integer\n");
        printf("2. for character\n");
        printf("3. for double\n");
        printf("4. for long\n");
        printf("5. to quit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if(choice == 5){
            return 1;
        }

        printf("Enter the amount of memory to borrow: ");
        if(scanf("%zu", &to_rent) != 1){
            printf("Invalid input\n");
            break;
        }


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
            return 1;
        }

        if(to_rent > memory_left ){
            memory_error_msg();
            continue;
        }else{
            memory_left -= to_rent;
            rented_memory += to_rent;
        }


        void* memory_pointer = memory + rented_memory;
        printf("Memory Pointer: %p\n", memory_pointer);
        printf("Borrowed memory: %zu\n", to_rent);
        printf("Available memory: %.zu\n", memory_left);


        if(!memory_left){
            not_finished = false;
        }

    }
    free(memory);


    return 0;
}
