#include"main.h"

/* edit
 * Input: argument count and argument vector
 * Output: Prints success message in the console
 * Description: will edit the meta data of the ID3 according to the user input
 */

 void edit(int argc,char *argv[]){

    FILE *fptr=fopen(argv[4],"rb");     /*opening the file*/
    if(fptr==NULL){ //checks whether the file opened or not! if not opened ,prints error message
        printf(RED"Error in opening the file\n"RESET);
        exit(1);
    }
    else{
        FILE *fp=fopen("dup_file.mp3","wb");    //creating a duplicate file to store the edites content

        char buff[10];
        char str[5];
        fread(buff,10,1,fptr);  //reading header data from the input file
        fwrite(buff,10,1,fp);   //writing the header data in the created file
        /*Checking the argument passed by the user and selecting the valid tag*/
        if(strcmp(argv[2],"-t")==0){
            strcpy(str,"TIT2");
        }
        else if(strcmp(argv[2],"-a")==0){
            strcpy(str,"TPE1");
        }
        else if(strcmp(argv[2],"-A")==0){
            strcpy(str,"TALB");
        }
        else if(strcmp(argv[2],"-y")==0){
            strcpy(str,"TYER");
        }
        else if(strcmp(argv[2],"-m")==0){
            strcpy(str,"TCON");
        }
        else if(strcmp(argv[2],"-c")==0){
            strcpy(str,"COMM");
        }
        else{   /*prints error message if selected tag is invalid*/
            printf("\n------------------------------------------------\n");
            printf(RED"INVALID EDITING OPTION\n"RESET);
            printf("Please select\n-t -> to edit song tile\n-a -> to edit artist name\n-A -> to edit album name\n-y -> to edit year\n-m -> to edit content\n-c -> to edit comment\n");
            printf("\n------------------------------------------------\n");
        }

        for(int i=0;i<6;i++){   
            char title_buff[5]; 
            fread(title_buff,4,1,fptr); //reading the selected tag from input file
            title_buff[4]='\0';

            if(strcmp(title_buff,str)==0){  //if the tag in the input file and the selected tag matches,execute the if block
                fwrite(title_buff,4,1,fp);  //writing the selected tag to the created file

                int size_buff;  
                fread(&size_buff,sizeof(int),1,fptr);   //reading the size of the selected tag content from the input file
                is_swapping(&size_buff);    //converting from big endian to little endian as mp3 stores in the big endian format
                int new_size=strlen(argv[3]);   //reading the size of the input content
                int big_endian=new_size;    
                new_size++;
                /*converting it from little endian to big endian to store in the MP3 */
                big_endian=((new_size & 0xff)<<24)|((new_size&0x0000ff00)<<8)|((new_size&0x00ff0000)>>8)|((new_size & 0xff000000)>>24);
                fwrite(&big_endian,sizeof(int),1,fp);   //writng the size to the created file
                new_size--;

                char flag_buf[3];
                fread(flag_buf,3,1,fptr);   //reading the flag and NULL character from the input file
                fwrite(flag_buf,3,1,fp);    //writng the flag and NULL character to the created file

                fwrite(argv[3],1,new_size,fp);  //writing the editable content to the created file 
                size_buff=size_buff-1;

                fseek(fptr,size_buff,SEEK_CUR); //moving the file pointer in the input file

                    
                /*to print the success message*/
                if(strcmp(str,"TIT2")==0)
                printf(GREEN"Successfuly TITLE Edited\n"RESET);

                if(strcmp(str,"TPE1")==0)
                printf(GREEN"Successfuly ARTIST NAME Edited\n"RESET);

                if(strcmp(str,"TALB")==0)
                printf(GREEN"Successfuly ALBUM NAME Edited\n"RESET);

                if(strcmp(str,"TYER")==0)
                printf(GREEN"Successfuly RELEASE YEAR Edited\n"RESET);

                if(strcmp(str,"TCON")==0)
                printf(GREEN"Successfuly SONG NAME Edited\n"RESET);

                if(strcmp(str,"COMM")==0)
                printf(GREEN"Successfuly COMMENT Edited\n"RESET);

                char ch;    /*copying the remaining data to the created file from the input file*/
                while (fread(&ch,1,1,fptr)>0)
                {
                    fwrite(&ch,1,1,fp);
                }
                
                break;

            }
            else{   //if tag doesnt match,else blocks gets executed

                fwrite(title_buff,4,1,fp);  //writng the tag from the input file to the created file
                    
                int size_buff;
                fread(&size_buff,sizeof(int),1,fptr);   //reading size from the input file
                fwrite(&size_buff,sizeof(int),1,fp);    //writing size to the created file

                char flag_buf[3];   
                fread(flag_buf,3,1,fptr);   //reading the flag and '\0' from the input file
                fwrite(flag_buf,3,1,fp);    //writing the flag and '\0' to the created file

                is_swapping(&size_buff);    //converting big endian to little endian
    
                /*writing the content from the input file to created file*/
                int i;
                char ch;
                for(i=0;i<size_buff-1;i++){
                    fread(&ch,1,1,fptr);
                    fwrite(&ch,1,1,fp);
                }
            }
        }
        remove ("original.mp3");    //removing the original using built-in function
        rename("dup_file.mp3","original.mp3");  //renaming the created file with the input file name using built-in function
    }
}