/********************************************************************** 
* File Name : main.c 
* Author : Abir 
* Project : Inverted Search 
* Description : 
* This file contains the main driver function of the Inverted Search project. 
* It performs the following operations: 
* 1. Validates command line arguments. 
* 2. Creates a linked list of valid input files. 
* 3. Displays a menu to the user. 
* 4. Performs operations such as: 
* - Create Database 
* - Display Database 
* - Search Database 
* - Update Database 
* - Save Database 
* - Exit 
* *********************************************************************/
#include "inverted_Search.h"

int main(int argc, char *argv[]){
   //  Clear the terminal screen 
    system("clear");
   // Command Line Validation
    if(argc < 2){
        printf("Enter valid no. of arguments\n");
        printf("inverted.exe file1.txt, file2.txt,......\n");
        return 0;
    }

    Flist *f_head = NULL;
    Wlist *head[27] = {NULL};
   //Validate input files and create file linked list
    file_validation_n_file_list(&f_head,argv);
    if(f_head == NULL){
        printf("No file have been added to the file linked list\n");
        printf("Hence the process get terminated\n");
        return 1;
    }
   //Main Menu
    int choice;
    int db_created = 0;

while (1){
    printf("\n========== INVERTED SEARCH ==========\n");
    printf("=========================================================\n");
    printf("1. Create Database\n");
    printf("2. Display Database\n");
    printf("3. Search Database\n");
    printf("4. Update Database\n");
    printf("5. Save Database\n");
    printf("6. Exit\n");
    printf("=========================================================\n");
    printf("Enter your choice: ");

    if(scanf("%d", &choice) != 1){
        printf("Invalid input!\n");
        while (getchar() != '\n');
        continue;
    }

   switch (choice){
      case 1:
         if(!db_created){
            create_database(f_head, head);
            printf("\n=============================================================\n");
            printf("Database created Successfully.");
            printf("\n=============================================================\n");
            db_created = 1;
         }
         else{
            printf("\n=============================================================\n");
            printf("Database already created.");
            printf("\n=============================================================\n");
         }
            break;
      case 2:
         if(db_created)
            display_database(head);
         else{
            printf("\n=============================================================\n");
            printf("Create the database first.\n");
            printf("=============================================================\n");
         }
            break;
      case 3:{
         if(!db_created){
            printf("\n=============================================================\n");
            printf("Create the database first.");
            printf("\n=============================================================\n");
            break;
         }

         char word[WORD_SIZE];
         printf("Enter word to search: ");
         scanf("%s", word);
         for(int i = 0; word[i] != '\0'; i++)
             word[i] = tolower(word[i]);
         int index = isalpha(word[0]) ? word[0] - 'a' : 26;
         if(search(head[index], word)== FAILURE){
            printf("\n=============================================================\n");
            printf("Search word %s is not found.\n", word);
            printf("\n=============================================================\n");
         }
         break;
      }

      case 4:
         if(update_database(head, &f_head)== SUCCESS){
            printf("\nDatabase updated successfully.\n");
         }
         break;

      case 5:
         if(!db_created){
            printf("\n=============================================================\n");
            printf("Create the database first.");
            printf("\n=============================================================\n");
            break;
         }

         if(save_database(head) == SUCCESS){
            printf("\n=============================================================\n");
            printf("Database saved successfully.\n");
            printf("=============================================================\n");
         }
         else{
            printf("\n=============================================================\n");
            printf("Failed to save the database.\n");
            printf("=============================================================\n");
         }
            break;
        case 6:
            printf("\nExiting...\n");
            exit(0);

        default:
            printf("\n=============================================================\n");
            printf("Invalid choice! Please enter a valid option.");
            printf("\n=============================================================\n");
    }
}

}
