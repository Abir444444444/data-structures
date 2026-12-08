#include "header.h"

/*
 * Function : convert_str_to_list
 * Description :
 * Converts operand string into DLL.
 * Example:
 * "1234" => sign=1 1<->2<->3<->4
 * "-567" => sign=-1 and 5<->6<->7
 */
void convert_str_to_list(char *str,Dll **head,Dll **tail, int *sign){
int i = 0;
    *sign = 1;
    if(str[0] == '-'){
        *sign = -1;
        i = 1;
    }
while(str[i]!='\0'){ 
    insert_last(head,tail,str[i] - 48);
    i++;
}
}

/*
 * Function : insert_last
 * Description :
 * Inserts node at end of DLL.
 */
int insert_last(Dll **head, Dll **tail, int data){
Dll *new = malloc(sizeof(Dll));
if(new == NULL)
    return FAILURE;
    new-> prev = NULL;
    new -> next = NULL;
    new -> data = data;
if(*head == NULL){
*head = new;
*tail = new;
return SUCCESS;
}
Dll *temp = *head;
while(temp -> next != NULL){
    temp = temp -> next;
}
    temp -> next = new;
    new -> prev =  temp;
    *tail = new;
    return SUCCESS;
}

/*
 * Function : insert_first
 * Description :
 * Inserts node at beginning of DLL.
 */
int insert_first(Dll **head, Dll **tail, int data){
Dll *new = malloc(sizeof(Dll));
if(new == NULL)
    return FAILURE;
    new-> prev = NULL;
    new -> next = NULL;
    new -> data = data;
if(*head == NULL){
    *head = new;
    *tail = new;
    return SUCCESS;
}
    new -> next = *head;
    (*head) -> prev = new;
    *head =new;
    return SUCCESS ;
}

/*
 * Function : add
 * Description :
 * Performs addition of two numbers
 * represented as DLLs.
 */
void add( Dll **head1,Dll **tail1, Dll **head2,Dll **tail2,Dll **res_h,Dll **res_t){
    int carry = 0 , sum;
   
 while(*tail1 != NULL || *tail2 !=NULL || carry){
       sum = carry;
    if(*tail1 != NULL){
        sum += (*tail1 ) -> data;
        *tail1 = (*tail1 ) -> prev;
    }
    if(*tail2 != NULL){
        sum += (*tail2) -> data;
        *tail2 = (*tail2) -> prev;
    }
    carry = sum / 10;
    insert_first(res_h, res_t, sum % 10);
    
}
  remove_leading_zeros(res_h);
}

/* Handle signed addition */
int Addition( Dll **head1,Dll **tail1, Dll **head2,Dll **tail2,int sign1, int sign2, Dll **res_h,Dll **res_t){
    // Same sign -> direct addition 
    if(sign1 == sign2){
        add(head1,tail1,head2, tail2,res_h, res_t);
        return sign1;
    }

    // Different signs -> perform subtraction 
    //  Return sign of larger operand 
    if(compare(*head1, *head2) >= 0){
        sub(head1, tail1,head2, tail2,res_h, res_t);
        return sign1;
    }
    else{
        sub(head2, tail2,head1, tail1,res_h, res_t);
        return sign2;
    }
}

/*
 * Function : sub
 * Description :
 * Performs subtraction assuming
 * first operand >= second operand.
 */
void sub(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,Dll **res_h, Dll **res_t){
Dll *temp1 = *tail1;
Dll *temp2 = *tail2;

int borrow = 0;
int diff;

while (temp1){
    diff = temp1->data - borrow;
    if (temp2){
        diff -= temp2->data;
        temp2 = temp2->prev;
    }
    if (diff < 0){
        diff += 10;
        borrow = 1;
    }
    else
        borrow = 0;
    insert_first(res_h, res_t, diff);
    temp1 = temp1->prev;
}

remove_leading_zeros(res_h);
}

int Subtraction(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,int sign1, int sign2, Dll **res_h, Dll **res_t){
    sign2 = -sign2;

    return Addition(head1, tail1,head2, tail2,sign1,sign2,res_h, res_t);
}

/* Copy source list to destination list */
void copy_list(Dll **dest_h, Dll **des_t, Dll **src_h, Dll **src_t){
    Dll *temp = *src_t;
    while(temp  != NULL){
        insert_first(dest_h,des_t,temp  -> data);
        temp  = temp  -> prev;
    }
}

/* Free all nodes in the list */
void delete_list(Dll **head,Dll **tail){
    Dll *temp;
     /* Delete nodes one by one */
    while(*head != NULL){
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
    return ;

}

/*
 * Function : mul
 * Description :
 * Performs multiplication using
 * schoolbook multiplication method.
 */
void mul(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,Dll **res_h, Dll **res_t)
{
    int shift = 0;
    // Process each digit of multiplier
    while (*tail2 != NULL){
        int carry = 0;
        Dll *temp1_h = NULL;
        Dll *temp1_t = NULL;

        Dll *t1 = *tail1;
        while (t1 != NULL){
            // Multiply multiplicand with current digit
            int prod = t1->data * (*tail2)->data + carry;
            // Store partial product
            insert_first(&temp1_h, &temp1_t, prod % 10);
            carry = prod / 10;
            t1 = t1->prev;
        }
        while(carry){
            insert_first(&temp1_h, &temp1_t, carry % 10);
            carry /= 10;
        }
        /* append zeros according to position */
        for (int i = 0; i < shift; i++){
            insert_last(&temp1_h, &temp1_t, 0);
        }

        if (*res_h == NULL){
            copy_list(res_h, res_t, &temp1_h, &temp1_t);
        }
        else{
            Dll *temp2_h = NULL;
            Dll *temp2_t = NULL;
            // Add partial product to result
            add(res_h, res_t,&temp1_h, &temp1_t,&temp2_h, &temp2_t);
            delete_list(res_h, res_t);
            copy_list(res_h, res_t,&temp2_h, &temp2_t);
            delete_list(&temp2_h, &temp2_t);
        }
        delete_list(&temp1_h, &temp1_t);
        shift++;
        *tail2 = (*tail2)->prev;
    }
}

/* Handle signed multiplication */
int Multiplication(Dll **head1,Dll **tail1, Dll **head2,Dll **tail2,int sign1,int sign2, Dll **res_h,Dll **res_t){
    //Perform multiplication 
    mul(head1,tail1, head2,tail2, res_h,res_t);

    // Same sign => positive result 
     if(sign1 == sign2)
        return 1;
    // Different sign => negative result
    return -1;
}

/*
 * Function : compare
 * Description :
 * Compares two DLL numbers.
 *
 * Return:
 * 1  => num1 > num2
 * 0  => num1 == num2
 * -1 => num1 < num2
 */
int compare(Dll *head1,Dll *head2){
    /* Compare lengths first 
     * If lengths equal,
     * compare digit by digit 
     */
    if(head1 == NULL && head2 == NULL)
    return 0;
   if(head1 == NULL)
    return -1;
   if(head2 == NULL)
    return 1;
    int len1=0,len2=0;
    Dll *temp1 = head1, *temp2 = head2;
    while(temp1 != NULL){
        len1++;
        temp1 = temp1 -> next;
    }
    while(temp2 != NULL){
        len2++;
        temp2 = temp2 -> next;
    }
    if(len1 > len2)
        return 1;
    if(len2 > len1)
        return -1;
    temp1 = head1;
    temp2 = head2;
    while(temp1 && temp2){
        if(temp1 -> data > temp2 -> data)
            return 1;
        else if(temp1 -> data < temp2 -> data)
            return -1;
        temp1 = temp1 -> next;
        temp2 = temp2 -> next;
    }
    return 0;
}

/*
 * Function : remove_leading_zeros
 * Description :
 * Removes unnecessary leading zeros.
 * Example:
 * 000123 => 123
 */
void remove_leading_zeros(Dll **head){
    if (*head == NULL)
        return;
    while ((*head)->data == 0 && (*head)->next != NULL){
        Dll *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

/* Multiply a number by a single digit */
void multiply_by_digit(Dll **head, Dll **tail,int digit,Dll **res_h, Dll **res_t){
    int carry = 0;
    int prod;
    Dll *temp = *tail;
    //  Traverse from LSD to MSD
    while(temp){
        prod = temp->data * digit + carry;
        insert_first(res_h, res_t, prod % 10);
        carry = prod / 10;
        temp = temp->prev;
    }

    // Insert remaining carry
    while(carry){
        insert_first(res_h, res_t, carry % 10);
        carry /= 10;
    }
}

/*
 * Function : divi
 * Description :
 * Performs long division and stores
 * quotient in result list.
 */
void divi(Dll **head1,Dll **tail1, Dll **head2,Dll **tail2, Dll **res_h,Dll **res_t){
    Dll *curr_h = NULL, *curr_t = NULL;
    int digit ;
    while(*head1){
    //  Build current dividend digit by digit 
    insert_last(&curr_h,&curr_t,(*head1)->data);
    *head1 = (*head1)->next;
    remove_leading_zeros(&curr_h);
    int qdigit = 0;
    //  Find quotient digit (0-9)
    for(int digit=9 ; digit>=0 ; digit--){
        Dll *prod_h=NULL,*prod_t=NULL;
        multiply_by_digit(head2,tail2,digit,&prod_h,&prod_t);
        if(compare(prod_h,curr_h)<=0){
            qdigit = digit;
            Dll *sub_h=NULL,*sub_t=NULL;
            // Subtract divisor * quotient digit 
            sub(&curr_h,&curr_t,&prod_h,&prod_t,&sub_h,&sub_t);
            delete_list(&curr_h,&curr_t);
            copy_list(&curr_h,&curr_t,&sub_h,&sub_t);
            delete_list(&sub_h,&sub_t);
            delete_list(&prod_h,&prod_t);
            break;
        }
        delete_list(&prod_h,&prod_t);
    }
    // append quotient digit
    insert_last(res_h,res_t,qdigit);
}
remove_leading_zeros(res_h);
}

/* Handle signed division */
int Division(Dll **head1,Dll **tail1, Dll **head2,Dll **tail2,int sign1,int sign2, Dll **res_h,Dll **res_t){
    // Check divide by zero
    if ((*head2)->data == 0 && (*head2)->next == NULL){
    printf("Division by zero not possible\n");
    return FAILURE;
    }
    //  Perform long division 
    divi(head1,tail1, head2,tail2, res_h,res_t);
    // Determine result sign 
    if(sign1 == sign2)
        return 1;
    return -1;
}



