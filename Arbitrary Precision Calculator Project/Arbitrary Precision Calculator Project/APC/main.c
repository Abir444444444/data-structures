#include "header.h"
int main(int argc, char **argv) {
Dll *head1=NULL,*head2=NULL,*tail1=NULL,*tail2=NULL,*res_h=NULL,*res_t=NULL;
int sign1, sign2;
int result_sign = 1;
/* Check for valid command line arguments
 * Example:
 * ./a.out 12345 + 6789
 */
if (argc != 4) { 
    printf("Invalid argument");
    return FAILURE; 
}

/* Validate operands */ 
if (check_valid_argument(argv[1]) == FAILURE){
     printf("Invalid first operand\n");  
     return FAILURE; 
    } 

if (check_valid_argument(argv[3]) == FAILURE) {
     printf("Invalid second operand\n"); 
     return FAILURE; 
    }

/* Convert input strings into DLL representation
 * and determine operand signs.
 */
convert_str_to_list(argv[1], &head1, &tail1,&sign1); 
convert_str_to_list(argv[3], &head2, &tail2,&sign2);

/* Select arithmetic operation */
switch(argv[2][0]){
   case '+':
      result_sign = Addition( &head1,&tail1, &head2,&tail2,sign1,sign2, &res_h,&res_t);
      break;
  case '-':
    result_sign = Subtraction( &head1,&tail1, &head2,&tail2,sign1,sign2, &res_h,&res_t);
     
      break;
    case '*':
     result_sign = Multiplication( &head1,&tail1, &head2,&tail2,sign1,sign2, &res_h,&res_t);
     
      break;

    case '/':
    result_sign = Division( &head1,&tail1, &head2,&tail2,sign1,sign2, &res_h,&res_t);
      break;

    default: 
    printf("Invalid operator\n"); 
    return FAILURE;
}

/* Display final result */
printf("Result : "); 
print_list(res_h,result_sign);
printf("\n");

/* Release dynamically allocated memory */
delete_list(&head1, &tail1); 
delete_list(&head2, &tail2); 
delete_list(&res_h, &res_t); 
return SUCCESS; 
}

void print_list(Dll *head,int result_sign){
    if (head == NULL || (head->data == 0 && head->next == NULL)){
    printf("0");
    return;
    }
    if(result_sign == -1)
        printf("-");
      
    while (head != NULL){
        printf("%d", head->data);
        head = head->next;
    }
}


int check_valid_argument(char *str){
    int i = 0;
    if(str[0] == '-'){
        if(str[1] == '\0')
            return FAILURE;
        i = 1;
    }

    while(str[i] != '\0'){
        if(!isdigit(str[i]))
            return FAILURE;
        i++;
    }

    return SUCCESS;
}




