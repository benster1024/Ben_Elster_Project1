#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/limits.h>
#include <sys/stat.h>


char* showCurrentDir(){
    char* buf = malloc(4096);
    
    if (getcwd(buf, 4096) == NULL){
        perror("No file found\n");
        free(buf);
        return NULL;
    }
    else{
        //add these to main
        //write(1, buf, sizeof(char) * 1024);
        //write(1,"\n",1);
        return buf;
    }
}
char* listDir(){
   char* cwd = showCurrentDir();
   char* output = malloc(sizeof(char)*PATH_MAX);
   output[0] = '\0';
   DIR *dir = opendir(cwd);
   struct dirent *entry;
   while((entry = readdir(dir)) != NULL){
        strcat(output, entry->d_name);
        strcat(output, " ");
    }

   
   closedir(dir);
   free(cwd);
   return output;


}
void deleteFile(char *filename){
    /*remove returns either 1, a successful delete, or -1, fail*/
    remove(filename);

}
char* displayFile(char *filename){
    char* pwd = showCurrentDir();
    strcat(pwd, "/");
    strcat(pwd,filename);
    struct stat st;
    int result = stat(pwd, &st);
    if (result == -1){
        exit(EXIT_FAILURE);
    }
    char* buf = malloc(st.st_size *sizeof(char));
    int fd = open(filename, O_RDONLY);
    ssize_t fd_read;
    fd_read = read(fd, buf, st.st_size);
    close(fd);
    buf[fd_read] = '\0';
    free(pwd);
    return buf;

}
void changeDir(char* dirName){
    chdir(dirName);
}
void copyFile(char *sourcePath, char *destinationPath){
    int fd_source = open(sourcePath, O_RDONLY, 0777);
    char buf[PATH_MAX];
    int fd_dest =  open(destinationPath, O_CREAT | O_WRONLY | O_RDONLY, 0777);
    if (fd_dest >= 0){
    size_t bytes_read = read(fd_source, buf, sizeof(buf));
    size_t bytes_written = write(fd_dest ,buf, bytes_read);
    close(fd_source);
    close(fd_dest);
    }
    else{
        char *filename = strrchr(sourcePath, '/');
        if (filename){
            filename++; 
        }
        else{
            filename = sourcePath;
        }
        strcpy(buf, destinationPath);
        strcat(buf, "/");
        strcat(buf, filename);
        fd_dest = open(buf, O_CREAT | O_WRONLY | O_RDONLY, 0777);
        size_t bytes_read = read(fd_source, buf, sizeof(buf));
        size_t bytes_written = write(fd_dest ,buf, bytes_read);
        close(fd_dest);
        close(fd_source);

    }

}
void moveFile(char *sourcePath, char *destinationPath){
    int fd_source;
    fd_source = open(sourcePath, O_RDONLY, 0777);
    if(fd_source >= 0){
    char buf[PATH_MAX];
    int fd_dest;
    fd_dest = open(destinationPath, O_CREAT | O_WRONLY | O_RDONLY, 0777);
    if (fd_dest >= 0){
        ssize_t bytes_read = read(fd_source, buf, sizeof(buf));
        ssize_t bytes_written = write(fd_dest ,buf, bytes_read);
        close(fd_dest);
        close(fd_source);
        remove(sourcePath);
    }
    else{
        char *filename = strrchr(sourcePath, '/');
        if (filename)
        filename++; 
        else
        filename = sourcePath;
        strcpy(buf, destinationPath);
        strcat(buf, "/");
        strcat(buf, filename);
        fd_dest = open(buf, O_CREAT | O_WRONLY | O_RDONLY, 0777);
        ssize_t bytes_read = read(fd_source, buf, sizeof(buf));
        ssize_t bytes_written = write(fd_dest ,buf, bytes_read);
        close(fd_dest);
        remove(sourcePath);
    
    }
    }else{
        perror("file not found");
    }
    close(fd_source);

}
int makeDir(char *dirName){
    int success = mkdir(dirName, 0777);
    return success;

}
