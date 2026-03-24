#include"main.h"

/* view
 * Input: argument count and argument vector
 * Output: Prints success message in the console
 * Description: will print the meta data of the mp3 file given by the user
 */

void view(int argc,char *argv[]){   /*opening the file*/
    FILE *fptr=fopen(argv[2],"r");  //checks whether the file opened or not! if not opened ,prints error message
    if(fptr==NULL){
        printf(RED"Unable to open the file\n"RESET);
        exit(1);
    }
    else{
        char buff[MAX_BUFF];
        fread(buff,3,1,fptr);   //reading the signature of the MP3 file
        buff[3]='\0';
        if(strcmp(buff,"ID3")==0){  //checks with the signature if the user entered the MP3 file

            printf("\n-------------------------------------------------\n");     
            printf(GREEN"      MP3 Tag Reader and Editor for ID3V2"RESET);
            printf("\n-------------------------------------------------");     
            fseek(fptr,7,SEEK_CUR);     //skips header 

            char tag[5];
            fread(tag,4,1,fptr);    //reads the TIT2 tag
            tag[4]='\0';
            printf(BLUE"\nTITLE       "RESET);
            printf(":");

            int size;   
            fread(&size,sizeof(int),1,fptr);    //reads the size of the content present in the TIT2 tag
            is_swapping(&size); //convert big endian to little endian

            fseek(fptr,2,SEEK_CUR); //skips the flag 

            char content_buff[size+1];  
            fread(content_buff,size,1,fptr);    //reads the content of TIT2 TAG
            content_buff[size]='\0';
            printf(YELLOW"    %s"RESET,content_buff+1);

            char head_id[5];    
            fread(head_id,4,1,fptr);    //reads the TPE1 Tag
            head_id[4]='\0';
            printf(BLUE"\nARTIST      "RESET);
            printf(":");

            int framecontent_size;  
            fread(&framecontent_size,sizeof(int),1,fptr);   //reads the size of the content in TPE1 Tag
            is_swapping(&framecontent_size);    //convert big endian to little endian

            fseek(fptr,2,SEEK_CUR);     //skips flag

            char frame_content[framecontent_size+1];    
            fread(frame_content,framecontent_size,1,fptr);  //reads the content present in TPE1 Tag
            frame_content[framecontent_size]='\0';
            printf(YELLOW"    %s\n"RESET,frame_content+1);

            char album_id[5];
            fread(album_id,4,1,fptr);   //reads the TALB Tag
            album_id[4]='\0';
            printf(BLUE"ALBUM       "RESET);
            printf(":");

            int album_size;     
            fread(&album_size,sizeof(int),1,fptr);      //reads size of the content present in the TALB Tag
            is_swapping(&album_size);    //convert big endian to little endian


            fseek(fptr,2,SEEK_CUR);     //skips the flag

            char album_content[album_size+1];
            fread(album_content,album_size,1,fptr);     //reads the content present in the TALB Tag
            album_content[album_size]='\0';
            printf(YELLOW"    %s"RESET,album_content+1);

            char year_id[5];
            fread(year_id,4,1,fptr);    //reads the TYER tag
            year_id[4]='\0';
            printf(BLUE"\nYEAR        "RESET);
            printf(":");

            int year_size;
            fread(&year_size,sizeof(int),1,fptr);   //reads the size of the content in TYER tag
            is_swapping(&year_size);    //convert big endian to little endian


            fseek(fptr,2,SEEK_CUR); //skips the flag

            char year_content[year_size+1];
            fread(year_content,year_size,1,fptr);      //reads the content in the TYER tag
            year_content[year_size]='\0';
            printf(YELLOW"    %s"RESET,year_content+1);

            char content_id[5];     
            fread(content_id,4,1,fptr);     //reads the TCON Tag
            content_id[4]='\0';
            printf(BLUE"\nMUSIC       "RESET);
            printf(":");


            int content_size;
            fread(&content_size,sizeof(int),1,fptr);     //reads the size of the content present in te TCON tag
            is_swapping(&content_size);    //convert big endian to little endian


            fseek(fptr,2,SEEK_CUR);     //skips flag

            char content[content_size+1];
            fread(content,content_size,1,fptr);     //read the content of the TCON tag
            content[content_size]='\0';
            printf(YELLOW"    %s"RESET,content+1);

            char lang_id[5];
            fread(lang_id,4,1,fptr);    //reads the COMM tag
            lang_id[4]='\0';
            printf(BLUE"\nCOMMENT     "RESET);
            printf(":");

            int lang_size;
            fread(&lang_size,sizeof(int),1,fptr);   //reads the size of the content present in the COMM tag
            is_swapping(&lang_size);    //convert big endian to little endian


            fseek(fptr,2,SEEK_CUR);

            char lang_content[lang_size+1];
            fread(lang_content,lang_size,1,fptr);   //reads the content present in the COMM tag
            lang_content[lang_size]='\0';
            printf(YELLOW"    %s"RESET,lang_content+1);

            printf("\n-------------------------------------------------\n");     



        }
        else{
            printf(RED"INVALID FILE: PASS THE MP3 FILE"RESET);  //print if input file is not MP3
        }
    }
}

/*HELPING FUNCTION*/
/* is_swapping
 * Input: integer
 * Description: converts big endian to little endian by swapping method
 */

void is_swapping(int *p){
    char *pt=(char *)p;
    char temp1 = pt[0];
            pt[0]=pt[3];
            pt[3]=temp1;

            temp1=pt[1];
            pt[1]=pt[2];
            pt[2]=temp1;

}