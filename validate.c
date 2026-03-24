#include"main.h"

/* validate_arg
 * Input: argument count and argument vector
 * Output: prints error message in console 
 * Description: Checks whether user user enters the correct input or not
              * if not,will print the error message and comes out of the program
 */

void validate_arg(int argc,char *argv[]){
    
    if(argc==1){
        printf("\n-----------------------------------------------------------------------------------\n");
        printf("USAGE :\nTo view please pass like   : "BLUE"./a.out -v mp3filename\n"RESET"To edit please pass like   : "BLUE"./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n"RESET"To get help pass like      : "BLUE"./a.out --help\n"RESET);
        printf("-----------------------------------------------------------------------------------\n\n");
    }

    else{

        if(argc==2 && (strcmp(argv[1],"--help")==0)){
            printf("\n------------------------------------------------\n");
            printf("1. -v -> to view mp3 file contents\n2. -e -> to edit file contents\n         2.1. -t -> to edit song tile\n         2.2. -a -> to edit artist name\n         2.1. -A -> to edit album name\n         2.1. -y -> to edit year\n         2.1. -m -> to edit content\n         2.1. -c -> to edit comment");
            printf("\n------------------------------------------------\n");
        }

        else if(argc==2 && (strcmp(argv[1],"-e")==0)){
            printf("\n---------------------------------------------------------------\n");
            printf("\nPlease pass tag arguments which u want to edit\n\neg: ./a.out  -e  -t/-a/-A/-y/-m/-c  changing_text  mp3_filename\n");
            printf("\n---------------------------------------------------------------\n");
        }

        else if(argc==2 && (strcmp(argv[1],"-v")==0)){
            printf(RED"INVALID ARGUMENTS""\n"RESET);
            printf("Please pass the filename!\n");
        }

        else if(argc==3 && (strcmp(argv[1],"-v")==0) && (strstr(argv[2],".mp3")==0)){
            printf(RED"INVALID EXTENSION\nPlease pass the filename with the right extension!"RESET);
        }

        else if(argc==5 && (strcmp(argv[1],"-e")==0) &&((strcmp(argv[2],"-t")==0)||(strcmp(argv[2],"-a")==0)||(strcmp(argv[2],"-A")==0)||(strcmp(argv[2],"-y")==0)||(strcmp(argv[2],"-m")==0)||(strcmp(argv[2],"-c")==0)) && (strstr(argv[4],".mp3")==0)){
            printf(RED"INVALID EXTENSION\n"RESET);
            printf("Please pass the filename with the right extension!");
        }

        else{

            printf(RED"INVALID ARGUMENTS\n\n"RESET);
            printf(YELLOW"DESCRITPTION"RESET);
            printf("\n------------------------------------------------\n");
            printf("1. -v -> to view mp3 file contents\n2. -e -> to edit file contents\n         2.1. -t -> to edit song tile\n         2.2. -a -> to edit artist name\n         2.1. -A -> to edit album name\n         2.1. -y -> to edit year\n         2.1. -m -> to edit content\n         2.1. -c -> to edit comment");
            printf("\n------------------------------------------------\n");
            printf(YELLOW"USAGE :"RESET);
            printf("\n-----------------------------------------------------------------------------------\n");
            printf("\nTo view please pass like   : "BLUE"./a.out -v mp3filename\n"RESET"To edit please pass like   : "BLUE"./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n"RESET"To get help pass like      : "BLUE"./a.out --help\n"RESET);
            printf("\n-----------------------------------------------------------------------------------\n");
        
        }
    }
}