/*Contains all function prototype ,MACROS and header files*/

#ifndef MAIN_H
#define MAIN_H

/*INBUILT HEADER FIILES*/
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>

/*BUFFER SIZE*/
#define MAX_BUFF 4

/*MACROS FOR MAKING THE COLOURFULL GRID*/
#define RED   "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

/*Error checking function*/
void validate_arg(int argc,char *argv[]);

/*View function*/
void view(int argc,char *argv[]);

/*Edit function*/
void edit(int argc,char *argv[]);

/*Convert big endian to little endian function*/
void is_swapping(int *);

#endif