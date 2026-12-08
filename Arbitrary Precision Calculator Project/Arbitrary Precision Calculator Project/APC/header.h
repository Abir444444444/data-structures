#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Return status macros */
#define SUCCESS 0
#define FAILURE -1

/* Doubly Linked List node */
typedef struct Dll
{
    int data;           //Stores single digit 
    struct Dll *prev;   // Previous node 
    struct Dll *next;   // Next node 

} Dll;

/* Validation */
int check_valid_argument(char *str);

/* List operations */
int insert_first(Dll **head, Dll **tail, int data);
int insert_last(Dll **head, Dll **tail, int data);
void delete_list(Dll **head, Dll **tail);
void copy_list(Dll **dest_h, Dll **dest_t,Dll **src_h, Dll **src_t);
void print_list(Dll *head,int result_sign);


/* Conversion */
void convert_str_to_list(char *str,Dll **head,Dll **tail, int *sign);

/* Compare two numbers */
int compare(Dll *head1, Dll *head2);

/* Arithmetic helpers */
void add(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,Dll **res_h, Dll **res_t);
void sub(Dll **head1, Dll **tail1, Dll **head2, Dll **tail2,Dll **res_h, Dll **res_t);
void mul(Dll **head1, Dll **tail1, Dll **head2, Dll **tail2,Dll **res_h, Dll **res_t);
void divi(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,Dll **res_h, Dll **res_t);

/* Remove leading zeros */
void remove_leading_zeros(Dll **head);

/* Multiply number by single digit */
void multiply_by_digit(Dll **head, Dll **tail,int digit,Dll **res_h, Dll **res_t);

/* Arithmetic operations */

int Addition(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,int sign1, int sign2,Dll **res_h, Dll **res_t);
int Subtraction(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,int sign1, int sign2,Dll **res_h, Dll **res_t);
int Multiplication(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,int sign1, int sign2,Dll **res_h, Dll **res_t);
int Division(Dll **head1, Dll **tail1,Dll **head2, Dll **tail2,int sign1, int sign2,Dll **res_h, Dll **res_t);

#endif