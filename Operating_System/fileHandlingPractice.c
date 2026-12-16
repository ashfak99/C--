#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>

void file_error()
{
    printf("file can't be open.");
    exit(0);
}

int main(int argc, char const *argv[])
{
    freopen("input.txt","r",stdin);
    //freopen("output.txt","w",stdout);
    int file_descriptor_1, pipe_file_Descriptor_, bytes_read, pipe_descriptor[2];
    char buffer[1024], *c,*d;

    file_descriptor_1=_pipe(pipe_descriptor,256, O_BINARY);
    if(file_descriptor_1==-1)
        file_error();
    
    file_descriptor_1=open("output.txt",O_WRONLY | O_CREAT, 00777);
    if (file_descriptor_1==-1)
         file_error();
    
    //bytes_read = read(file_descriptor_1,buffer,sizeof(buffer));
    c=d=(char*)malloc(sizeof(char));
    scanf("%c",c);
    while (*c!='#')
    {
        // write(1,buffer,bytes_read);
        // bytes_read=read(file_descriptor_1,buffer,sizeof(buffer));
        write(pipe_descriptor[0],c,sizeof(c));
        read(pipe_descriptor[1],d,1);
        write(file_descriptor_1,d,1);
        scanf("%c",c);
    }
    close(file_descriptor_1);
    close(pipe_file_Descriptor_);
    printf("File Write successfully!");
    return 0;
}