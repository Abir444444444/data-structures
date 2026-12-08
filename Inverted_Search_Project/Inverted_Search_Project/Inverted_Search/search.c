#include "inverted_Search.h"

/*
* Function : search() 
* Description : 
* Searches for a given word in the corresponding hash index. 
* If the word is found, all file details are displayed. 
*/
int search(Wlist *head, char *word){
    // Check whether the selected hash index is empty
    if(head == NULL){
      printf("List is empty\n");
      return FAILURE;
    }
    // Traverse the Word Linked List
    while(head != NULL){
      // Compare the search word with the current word
        if(strcmp(head -> word , word) == 0){
           printf("\n=============================================================\n");
           printf("                 SEARCH RESULT\n");
           printf("=============================================================\n");
           printf("Word\t: %s\n", head->word);
           printf("Found in Files : %d\n", head->file_count);
           printf("-------------------------------------------------------------\n");
           printf("%-20s %-15s\n", "File Name", "Word Count");
           printf("-------------------------------------------------------------\n");
        // Traverse the Link Table
        Ltable *Thead = head -> Tlink;
        while(Thead){
          printf("%-20s %-15d\n",Thead ->file_name , Thead -> word_count);
          Thead = Thead -> table_link;
        }
        printf("=============================================================\n");
         return SUCCESS;
    }
    // Traverse the Link Table
    head = head -> link;
    }
    // Word not found
     return FAILURE;
  }