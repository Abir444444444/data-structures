#include "inverted_Search.h"

/* 
* Function : save_database()  
* Description : 
* Prompts the user for an output filename, 
* validates the extension, creates the file
* and writes the complete database into it.
*/

int save_database(Wlist *head[]){
    char file_name[FNAME_SIZE];
    // Read output filename from the user
    printf("Enter the filename:\n");
    scanf("%s",file_name);
    // Validate the file extension
    char *ext = strstr(file_name,".txt");
    if (ext == NULL || strcmp(ext, ".txt") != 0){
        printf("Please enter a .txt file\n");
        return FAILURE;
    }
    // Open the file in write mode
    FILE *fptr = fopen(file_name,"w");
    if (fptr == NULL){
        printf("Unable to open file\n");
        return FAILURE;
    }
    // Traverse all hash table indices
    for(int i = 0; i < 27; i++){
        if(head[i] != NULL){
            write_databasefile(head[i], fptr);
        }
    }
    // Close the output file
    fclose(fptr);
    return SUCCESS; 
}
/*
Function : write_databasefile() * 
* Description : 
* Writes every word present in the Word Linked List along with 
* the corresponding file names,file counts
* and word counts into the output database file. 
*/
void write_databasefile(Wlist *head, FILE *datafile){
    // Traverse the complete Word Linked List
    while (head != NULL){
        fprintf(datafile,"# [%d] : [%s] : [%d]",tolower(head->word[0]) % 97, head->word, head->file_count);

        Ltable *temp = head->Tlink;

        // Traverse the Link Table
        while (temp != NULL){
            fprintf(datafile," : %s : [%d]",temp->file_name , temp->word_count);
            fprintf(datafile, "\n");
            temp = temp->table_link;
        }
        fprintf(datafile, "\n");
        // Move to the next Word node
        head = head->link;
    }
}
    
