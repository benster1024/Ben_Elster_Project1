#include <stdio.h>
#include <string.h>
#include "string_parser.c"
#include "command.c"

void file_command(command_line cmd_line, FILE* output, char *arg1, char *arg2){
    if (cmd_line.num_token == 0 || cmd_line.command_list[0] == NULL) {
        return;
    }
    if (strcmp(cmd_line.command_list[0],"pwd") == 0){
        char* dir = showCurrentDir();
        fprintf(output, "%s\n", dir);
        free(dir);
    }
    else if (strcmp(cmd_line.command_list[0],"ls") == 0){

        char* fileList = listDir();
        fprintf(output, "%s\n", fileList);
        free(fileList);

    }
    else if (strcmp(cmd_line.command_list[0],"mkdir") == 0){
        int success = makeDir(arg1);
        if (success == -1){
            fprintf(output, "%s\n", "Directory Already Exists");
        }

    }
    else if (strcmp(cmd_line.command_list[0],"cd") == 0){
        if(arg1 == NULL){
            perror("file not found");
            exit(EXIT_FAILURE);
        }
        changeDir(arg1);
    }
    else if (strcmp(cmd_line.command_list[0],"cp") == 0){
        copyFile(arg1, arg2);
    }
    else if (strcmp(cmd_line.command_list[0],"mv") == 0){
        moveFile(arg1, arg2);
    }
    else if (strcmp(cmd_line.command_list[0],"cat") == 0){
        char* content = displayFile(arg1);
        fprintf(output, "%s\n", content);
        free(content);

    }
    else if (strcmp(cmd_line.command_list[0],"rm") == 0){
        deleteFile(arg1);
    }
    else{
        fprintf(output,"Error! Unrecognized command: %s\n", cmd_line.command_list[0]);
    }
}
void interactive_command(command_line cmd_line, char *arg1, char *arg2){
    if (cmd_line.num_token == 0 || cmd_line.command_list[0] == NULL) {
        return;
    }
    if (strcmp(cmd_line.command_list[0],"pwd") == 0){
        if (arg1 != NULL || arg2 != NULL ){
            write(1,"Error\n",6);
            return;
        }

        char* dir = showCurrentDir();
        write(1, dir, strlen(dir)*sizeof(char));
        write(1,"\n", 1);
        free(dir);
    }
    else if (strcmp(cmd_line.command_list[0],"ls") == 0){
        if (arg1 != NULL || arg2 != NULL ){
            write(1,"Error\n",6);
            return;
        }

        char* fileList = listDir();
        write(1,fileList,strlen(fileList)*sizeof(char));
        write(1,"\n",1);
        
        free(fileList);
    }
    else if (strcmp(cmd_line.command_list[0],"mkdir") == 0){
        if (arg2 != NULL ){
            write(1,"Error\n",6);
            return;
        }

        printf("mkdir\n");
        makeDir(arg1);

    }
    else if (strcmp(cmd_line.command_list[0],"cd") == 0){
        if(arg1 == NULL){
            perror("file not found");
            exit(EXIT_FAILURE);
        }
        if (arg2 != NULL ){
            write(1,"Error\n",6);
            return;
        }

        changeDir(arg1);
    }
    else if (strcmp(cmd_line.command_list[0],"cp") == 0){
        copyFile(arg1, arg2);
    }
    else if (strcmp(cmd_line.command_list[0],"mv") == 0){
        moveFile(arg1, arg2);
    }
    else if (strcmp(cmd_line.command_list[0],"cat") == 0){
        if (arg2 != NULL ){
            write(1,"Error\n",6);
            return;
        }
        char* content = displayFile(arg1);
        write(1, content, strlen(content)*sizeof(char));
        free(content);
    }
    else if (strcmp(cmd_line.command_list[0],"rm") == 0){
        if (arg2 != NULL ){
            write(1,"Error\n",6);
            return;
        }
        deleteFile(arg1);
    }
    else{
        fprintf(stderr,"Error! Unrecognized command: %s\n", cmd_line.command_list[0]);
    }
}
    
void file_mode(char* filename){
    FILE* file = fopen(filename, "r");
    FILE* output = fopen("output.txt", "w");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    char* path = NULL;
    size_t len = 0;
    if (file == NULL){
        perror("Error");
        exit(EXIT_FAILURE);
    }
    while(getline(&path, &len, file) != -1){
        command_line cmd_line = str_filler(path, ";");
        for (int i = 0; i < cmd_line.num_token; i++){
            if (cmd_line.command_list[i] == NULL){
                continue;
            }
            char* arg1 = NULL;
            char* arg2 = NULL;
            command_line parser = str_filler(cmd_line.command_list[i], " ");
            if (parser.num_token > 1){
                arg1 = parser.command_list[1];
            }
            if (parser.num_token > 2){
                arg2 = parser.command_list[2];
            }
            file_command(parser, output, arg1, arg2);
            free_command_line(&parser);
        }
        free_command_line(&cmd_line);

    }
    fclose(file);
    fclose(output);
    free(path);
    
}
void interactive_mode()
{
    char* input = NULL;
    size_t len = 0;
    int read; 

    while (1){
        input = NULL;
        write(1, ">>> ", 4);
        read = getline(&input, &len, stdin);

        if(strcmp(input, "exit\n") == 0){
            free(input);
            break;
        }

        command_line cmd = str_filler(input, ";");
        
        for(int i = 0; i < cmd.num_token; i++){
            char* arg1 = NULL;
            char* arg2 = NULL;
            char* single_command = cmd.command_list[i];
            command_line args = str_filler(single_command, " ");
            if (args.num_token > 1){
                arg1 = args.command_list[1];
                }
            if (args.num_token > 2){
                arg2 = args.command_list[2];
            }
            if (args.num_token == 0){
                free_command_line(&args);
                continue;
            }
            interactive_command(args, arg1, arg2);
            free_command_line(&args);

        }
    free_command_line(&cmd);

    free(input);
        
    }
}


int main(int argc, char*argv[]){
    if (argc == 3){
        if (strcmp(argv[1], "-f") == 0){
            file_mode(argv[2]);
        }
        else {
            perror("Error! -f not called");
        }
    }
    else if(argc == 1){
        interactive_mode();
    }
    else{
        perror("Error");
        fprintf(stderr, "Error- to many args");
    }
}
