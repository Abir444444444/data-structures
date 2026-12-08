#include "inverted_Search.h"
/*
Function : file_validation_n_file_list() 
* Description : 
* Validates all command line input files 
* and creates a linked list containing only valid files. 
* Validation performed: 
* File existence
* Empty file check 
* Duplicate file check
*/
void file_validation_n_file_list(Flist **f_head, char *argv[]){
    
    int i = 1, status; 
    while(argv[i] != NULL){
        // Check whether the file exists and is non-empty
        status = isFileEmpty(argv[i]);
        if(status == FILE_NOTAVAILABLE){
          printf("File %s is not available\n",argv[i]);
          printf("Hence file is not added to the database\n");
          i++;
          continue;
        }
        else if(status == FILE_EMPTY){
            printf("File %s is empty or not having any contents\n",argv[i]);
            printf("Hence file is not added to the database\n");
            i++;
            continue;
        }
        // Insert the valid file into the linked list
        int res = to_create_list_of_files(f_head, argv[i]);
            if(res == SUCCESS){
                printf("Successfully inserted %s file into file linked list\n",argv[i]);
            }
            else if(res == REPEATATION){
                printf("File %s already exists in list so not added to the list\n",argv[i]);
            }
            else{
                printf("Unexpected error\n");
                return;
            }
            i++;

        }

    }


/*Function : isFileEmpty() 
* Description : 
* Checks whether a file exists and whether it contains content. 
*/

int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename,"r");
    if(fptr == NULL){
        if(errno == ENOENT){
            return FILE_NOTAVAILABLE;
        }
    }
    // Move file pointer to the end of the file
    fseek(fptr,0,SEEK_END);
    if( ftell(fptr) == 0){
        return FILE_EMPTY;
    }
    fclose(fptr);
    return SUCCESS;
}

/*
Function : to_create_list_of_files() * 
* Description : 
* Creates the file linked list by inserting valid filenames. 
* Duplicate filenames are not allowed. 
*/
int to_create_list_of_files(Flist **f_head, char *name)
{
    // Check whether the file is already present
    Flist *temp =*f_head;
     if(*f_head != NULL){
        while(temp != NULL){
            if(!strcmp(temp -> file_name,name))
                return REPEATATION;
            temp = temp -> link;
        }
    }
    // Allocate memory for a new file node
    Flist *new = malloc(sizeof(Flist));
    if(new == NULL){
        return FAILURE;
    }
    // Initialize the node
    strcpy(new -> file_name , name);
    new -> link = NULL;
    // Insert as the first node
    if(*f_head == NULL){
        *f_head = new;
        return SUCCESS;
    }
    // Traverse to the last node
    temp = *f_head;
    while(temp -> link != NULL){
            temp = temp -> link;
    }
    // Link the new node
    temp -> link = new;
    return SUCCESS;
}
