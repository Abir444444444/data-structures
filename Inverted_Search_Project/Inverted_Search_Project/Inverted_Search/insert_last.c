#include "inverted_Search.h"

extern char *filename;
/*
* Function : insert_at_last() 
* Description : 
* Inserts a new word node at the end of the corresponding Word Linked List. 
* Each newly inserted word initially belongs to one file, 
* therefore: 
* File Count = 1
* Link Table is created with Word Count = 1
*/
int insert_at_last(Wlist **head, data_t *data){
    // Allocate memory for a new Word node
    Wlist *new = malloc(sizeof(Wlist));
    // validation
    if (new == NULL){
        return FAILURE;
    }
    // Initialize the Word node
    new -> file_count = 1;
    strcpy(new -> word ,data);
    new -> Tlink = NULL;
    new -> link = NULL;

    // Create the first Link Table node
    if (update_link_table(&new) == FAILURE) { 
        free(new); 
        return FAILURE; 
    }
    // Insert as the first node if the list is empty
    if (*head == NULL){
        *head = new;
        return SUCCESS;
    }
    // Traverse to the last node
    Wlist *temp = *head;
    while(temp -> link != NULL){
        temp = temp -> link;
    }
    // Insert the new node at the end
    temp -> link = new;
    return SUCCESS;

}
/*
* Function : update_link_table() 
* Description : 
* Creates the first Link Table node corresponding to a newly inserted word. 
* Initially, File Name = Current file 
*  Word Count = 1 
*/
int update_link_table(Wlist **head){
    // Allocate memory for the Link Table node
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL){
        return FAILURE;
    }
    // Initialize the Link Table node
    new->word_count = 1;
    strcpy(new->file_name, filename);
    new->table_link = NULL;
    // Connect the Word node to its Link Table
    (*head) -> Tlink = new;
    return SUCCESS;
}