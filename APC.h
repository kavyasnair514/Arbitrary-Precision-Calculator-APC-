#ifndef APC
#define APC
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define SUCCESS 1
#define FAILURE 0

typedef struct node{
     int data;
     struct node *prev;
     struct node *next;
}Dlist;

int validate_args(char *argv[]);
void create_div_list(Dlist **,Dlist **,Dlist **,Dlist**,char *,char *);
void create_list(Dlist **,Dlist **,Dlist **,Dlist**,char *,char *);
void add(Dlist *,Dlist *,Dlist *,Dlist *,char);
Dlist * sub(Dlist *,Dlist *,Dlist *,Dlist *,char,char *argv[]);
void mul(Dlist *,Dlist *,Dlist *,Dlist *,char);
void division(Dlist *,Dlist *,Dlist *,Dlist *,char,char *argv[]);
void print_list(Dlist *);
void print_result(Dlist *,char);
void free_list(Dlist *);
int compare_lists(Dlist *, Dlist *);
Dlist *copy_list(Dlist *);
#endif