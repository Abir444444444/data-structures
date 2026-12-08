#include "inverted_Search.h"

/*Function : display_database() 
* Description : * Traverses all 27 hash table indices and displays every word 
* stored in the database along with its corresponding file information.
* head[] - Array of pointers to the word linked lists.
*/
void display_database(Wlist *head[]){
    printf("=================================================================================\n");
    printf("| %-5s | %-20s | %-10s | %-20s | %-10s |\n",
           "Index", "Word", "File Count", "File Name", "Word Count");
    printf("=================================================================================\n");
    //Traverse all hash table indices 
    for(int i = 0 ; i < 27 ; i++){
        //check head is empty or not
        if(head[i] != NULL){
            print_word_count(head[i]);
        }
    }
}

/*
* Function : print_word_count()
* Description : 
* Displays every word present in a particular hash index. 
* If a word occurs in multiple files, the word information is printed only once 
*and the remaining file details are displayed in the subsequent rows. 
*/
int print_word_count(Wlist *head){

    //Traverse the link table of the current word
    while(head != NULL){
        Ltable *Thead = head -> Tlink;
        int display = 1;
        while(Thead != NULL){
            if(display){
                printf("| %-5d | %-20s | %-10d | %-20s | %-10d |\n", tolower(head->word[0])%97, head->word, 
                head->file_count, Thead->file_name, Thead->word_count);
                display = 0;
            }
              
            else{
            printf("| %-5s | %-20s | %-10s | %-20s | %-10d |\n", "", "", "", Thead->file_name, Thead->word_count);
            }
            Thead = Thead -> table_link;

        }
        printf("---------------------------------------------------------------------------------\n");
        // Move to the next word node
        head = head -> link;
    }
    return SUCCESS;
    
}