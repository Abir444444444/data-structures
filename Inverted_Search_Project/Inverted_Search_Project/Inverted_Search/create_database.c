#include "inverted_Search.h"
/*
* Global variable to store the current filename being processed. 
* This filename is used while creating the link table
*/
char *filename;

/* Function : create_database() 
* Description : 
* Reads each file present in the file linked list and creates 
* the inverted index database.
*/
void create_database(Flist *f_head, Wlist *head[]){
    while(f_head){
        //Read one file and update the database
        read_datafile(f_head, head, f_head->file_name);
        //Move to the next file
        f_head = f_head->link;
    }
}

/* 
* Function : read_datafile() 
* Description : 
* Opens a file, reads every word, converts it to lowercase, 
* checks whether the word already exists in the database and 
* updates the database accordingly.
*/
void read_datafile(Flist *f_head, Wlist *head[], char *file_name){

    //Open the file in read mode
    FILE *fptr = fopen(file_name, "r");
    char word[WORD_SIZE];
    int flag;

    //Store current filename for link table creation
    filename = file_name;
    //Read every word until End Of File
    while(fscanf(fptr, "%s", word) != EOF){
        flag =1;
        //Convert the complete word into lowercase
        for(int i=0 ; word[i] !='\0';i++){
            word[i] = tolower(word[i]);
        }
        //find the index of the word
        int index = word[0] % 97;
        //check the range of the word
        if(index < 0 || index > 25){
            //Non-alphabetic words are stored in index 26
            index = 26;
        }
        if(head[index] != NULL){
            Wlist *temp = head[index];
            //Search whether the word already exists
            while(temp){
                //Word already exists
                if(!strcmp(temp->word, word)){
                    if(update_word_count(&temp, file_name) == FAILURE)
                         return;
                    flag = 0;
                    break;
                }
                temp = temp -> link;
            }
        }
        // Insert a new word if it is not duplicate
        if(flag == 1)
            insert_at_last(&head[index], word);
    }
    fclose(fptr);
}

/*
* Function : update_word_count() 
* Description : 
* Updates the word count if the same word exists in the same file. 
* Otherwise, creates a new link table node for the new file 
* and increments the file count.
*/
int update_word_count(Wlist **head, char *filename){
   
    Ltable *Thead = (*head) -> Tlink;
    //Traverse the complete link table
    while(Thead -> table_link != NULL){
        //Same file found
        if(!strcmp(Thead -> file_name , filename)){
            Thead -> word_count++;
            return 1;
        }
        //Last node reached
        if (Thead -> table_link == NULL)
            break;
        Thead = Thead -> table_link;
    }

    // Word found in a different file
    (*head) -> file_count++;
    // Create a new link table node
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
        return FAILURE;
    strcpy(new->file_name, filename);
    new -> word_count = 1;
    new -> table_link = NULL;
    // Attach the new node at the end
    
    Thead -> table_link = new;
    return SUCCESS;
}