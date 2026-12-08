/* Description : 
* This header file contains: 
* • Standard library inclusions. 
* • Macro definitions. 
* • Structure declarations. 
* • Function prototypes. 
* The project implements an Inverted Search Database using: 
* File Linked List 
* Word Linked List 
* Link Table
*/
#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

/* Header Files */ 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>
#include <errno.h>

/* Macro Definitions */ 

// Function return values
#define FAILURE   -1
#define SUCCESS    0
// Maximum sizes
#define FNAME_SIZE 15
#define WORD_SIZE 15
// File validation status
#define FILE_EMPTY -2
#define FILE_NOTAVAILABLE -3
#define REPEATATION -4

/* Type Definition */

typedef char data_t;
// File Linked List
typedef struct file_node
{
	data_t file_name[FNAME_SIZE];
	struct file_node *link;

}Flist;

// Link Table
/*
* Stores: 
* File name 
* Number of occurrences of a word in a particular file.
*/
typedef struct linkTable_node
{
	int word_count;
	data_t file_name[FNAME_SIZE];
	struct linkTable_node *table_link;
}Ltable;

// Word Linked List
/*
Stores: 
* Words 
* Number of files containing the word 
* Pointer to Link Table
*/
typedef struct word_node
{
	int file_count;
	data_t word[WORD_SIZE];
	Ltable *Tlink;
	struct word_node *link;

}Wlist;

/* Function Prototypes */

/* File Validation */

// Validate command line files and create file list
void file_validation_n_file_list(Flist **f_head, char *argv[]);
// Check whether a file exists and contains data
int isFileEmpty(char *filename);
// Create the File Linked List
int to_create_list_of_files(Flist **f_head, char *name);

/* Database Creation */

// Create the database
void create_database(Flist *f_head, Wlist *head[]);
// Read contents of a file
void read_datafile(Flist *file, Wlist *head[], char *filename);
// Insert a new word into the Word Linked List
int insert_at_last(Wlist **head, data_t *data);
// Update linktable
int update_link_table(Wlist **head);
// Update word count
int update_word_count(Wlist ** head, char * file_name);

/* Display */

// Display the database
void display_database( Wlist *head[]);
// Display Words,files
int print_word_count(Wlist *head);

/* Search */

// Search for a word
int search( Wlist *head, char *word);

/* Save Database */

//Save the database into a text file
int save_database( Wlist *head[]);

/* Write database contents into the output file */ 
void write_databasefile(Wlist *head, FILE *databasefile);

/* Update Database */

// Update the database using a new file
int update_database( Wlist *head[], Flist **f_head);

#endif
