#include "inverted_Search.h"

/*
Function : update_database() 
* Description : 
* Validates the user-specified file 
* and updates the existing 
* database by processing the contents of the file. 
*/
int update_database(Wlist *head[], Flist **f_head){
    
    char file_name[FNAME_SIZE];
    // Read filename from the user
    printf("Enter the filename to update the database:\n");
    scanf("%s", file_name);

    // Validate the input file
    int status = isFileEmpty(file_name);
        if(status == FILE_NOTAVAILABLE){
          printf("\nFile %s is not available\n",file_name);
          printf("Hence, it is not added to the database.\n");
          return FAILURE;
        }
        else if(status == FILE_EMPTY){
            printf("\nFile %s is empty \n",file_name);
            printf("Hence, it is not added to the database.\n");
            return FAILURE;
        }
        // Insert the file into the file linked list
            int res = to_create_list_of_files(f_head, file_name);
            if(res == SUCCESS){
                printf("\nSuccessfully inserted %s file into file linked list.\n",file_name);
            }
            else if(res == REPEATATION){
                printf("\nFile %s already exists in the file linked list.\n",file_name);
                return FAILURE;
            }
            else{
                printf("\nUnexpected error\n");
                return FAILURE;
            }
    // Locate the newly inserted file node and update the database
    while(*f_head)
    {
        if(!(strcmp((*f_head)->file_name, file_name))){
            create_database(*f_head, head);
            return SUCCESS;
        }
        *f_head = (*f_head)->link;
    }

}