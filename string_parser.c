/*
 * string_parser.c
 *
 *  Created on: Nov 25, 2020
 *      Author: gguan, Monil
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "string_parser.h"

#define _GUN_SOURCE

int count_token(char* buf, const char* delim)
{
	int token_count = 0;
	char* saveptr;
	char *token = strtok_r(buf,delim,&saveptr);
	if (buf == NULL || delim == NULL) {
		return token_count;
	}
	while(token != NULL){
		token = strtok_r(NULL,delim,&saveptr);
		token_count++;
	}
	return token_count;
}

	//TODO：
	/*
	*	#1.	Check for NULL string
	*	#2.	iterate through string counting tokens
	*		Cases to watchout for
	*			a.	string start with delimeter
	*			b. 	string end with delimeter
	*			c.	account NULL for the last token
	*	#3. return the number of token (note not number of delimeter)
	*/



command_line str_filler (char* buf, const char* delim)
{


	command_line cmd_line;
	cmd_line.num_token = 0;
	cmd_line.command_list = NULL;
	if (buf == NULL || delim == NULL){
		return cmd_line;
	}
	size_t length = strlen(buf);
	if (length != 0 && buf[length-1] == '\n'){
		buf[length-1] = '\0';
}
	char* tmp =strdup(buf);
	cmd_line.num_token = count_token(tmp, delim);
	if (cmd_line.num_token == 0){
		free(tmp);
		return cmd_line;
	}
	free(tmp);
	cmd_line.command_list = (char**)malloc(sizeof(char*)*(cmd_line.num_token+1));
	if (cmd_line.command_list == NULL){
		cmd_line.num_token = 0;
		free(cmd_line.command_list);
		return cmd_line;
	}
	int i = 0;
	char* saveptr;
	char* buf_copy = strdup(buf);
	char* token = strtok_r(buf_copy,delim,&saveptr);
	while(token != NULL){
		cmd_line.command_list[i] = (char*)malloc(strlen(token)+1);
		if (cmd_line.command_list[i] == NULL){
			perror("failed");
			free_command_line(&cmd_line);
			cmd_line.num_token = 0;
			cmd_line.command_list = NULL;
		}
		strcpy(cmd_line.command_list[i], token);
		token = strtok_r(NULL, delim, &saveptr);
		i++;
	}
	cmd_line.command_list[i] = NULL;
	free(buf_copy);
	return cmd_line;
	

	//TODO：
	/*
	*	#1.	create command_line variable to be filled and returned
	*	#2.	count the number of tokens with count_token function, set num_token. 
    *           one can use strtok_r to remove the \n at the end of the line.
	*	#3. malloc memory for token array inside command_line variable
	*			based on the number of tokens.
	*	#4.	use function strtok_r to find out the tokens 
    *   #5. malloc each index of the array with the length of tokens,
	*			fill command_list array with tokens, and fill last spot with NULL.
	*	#6. return the variable.
	
	*/
}





void free_command_line(command_line* command)
{
	if (command == NULL || command->command_list == NULL){
		return;
	}
	for (int i = 0; i < command->num_token;i++){
		free(command->command_list[i]);
	}
	free(command->command_list);
	command->command_list = NULL;
	command->num_token = 0;
/*
	
	*/
	//TODO：
	/*
	*	#1.	free the array base num_token
	
	*/
}






