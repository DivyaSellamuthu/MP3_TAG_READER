/*
    NAME        : Divya S
    DATE        : 23-03-26
    TITLE       : MP3 Tag Reader
    DESCRIPTION : A console-based application to view and edit MP3 metadata using command-line arguments. 
              ->  It includes strong input validation to ensure correct commands, proper tag usage, and verifies that only MP3 files are processed. 
              ->  The application allows users to modify details like artist, title, album, language, and genre.
              ->  It provides helpful error messages and a built-in help feature for easy usage.
*/

#include"main.h"    //User defined which includes all the necessary fun prototype ,MACROS and header files


int main(int argc,char *argv[]) //collecting inputs through argument vector
{
    if(argc==3 && (strcmp(argv[1],"-v")==0) && (strstr(argv[2],".mp3")!=0)){
        view(argc,argv);    //calls to view fun 
    }
    else if(argc==5 && (strcmp(argv[1],"-e")==0) && ((strcmp(argv[2],"-t")==0)||(strcmp(argv[2],"-a")==0)||(strcmp(argv[2],"-A")==0)||(strcmp(argv[2],"-y")==0)||(strcmp(argv[2],"-m")==0)||(strcmp(argv[2],"-c")==0)) && (strstr(argv[4],".mp3")!=0) ){
        edit(argc,argv);    //calls edit fun
    }
    else{
        validate_arg(argc,argv);    //calls validate fun
    }
    
}