#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <io.h>


int get_exe_index_from_path(char* path)
{
    int last_index = -1;
    
    for (size_t i = 0; path[i] != '\0' ; ++i)
    {
        if (path[i] == '\\' || path[i] == '/')
        {
            last_index = i;
        }
    }

    return last_index + 1;
    
    // if (last_index < 0)
    // {
    //     return path;
    // }
    // else {
    //     return &path[last_index + 1];
    // }
}

int write_alias(char* path, size_t path_size, char* alias_name, char* exe_path)
{
    char* real_path = malloc(path_size + 1);
    strncpy(real_path, path, path_size);

    char* file_path = malloc(path_size + strlen(alias_name) + 6); // +6: "\\.bat\0"

    strcpy(file_path, real_path);
    free(real_path);
    strcat(file_path, "\\");
    strcat(file_path, alias_name);
    strcat(file_path, ".bat");

    if (_access(file_path, 0) == 0)
    {
        printf("%s already exist\n", file_path);
        free(file_path);
        return 0;
    }
    
    FILE *fptr;
    fptr = fopen(file_path, "w");
    printf("%s", file_path);
    free(file_path);

    if(fptr == NULL){
        printf("Error happend when opening the file %s.bat !", exe_path);
        return 0;          
    }
    
    fprintf(fptr, "@echo off\n\"%s\" %%*", exe_path);
    
    fclose(fptr);

    return 1;
}

int main(int argc, char** argv)
{
    // gcc -std=c23 -Wall -Wextra -Werror "src/defalias.c" -o defalias.exe
    int index = get_exe_index_from_path(argv[0]);
    char* exe = &argv[0][index];
    if (argc != 3) {
        if (argc == 2) {
            if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "?") == 0 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "-?") == 0) {
                printf("%s <alias-name> <path-to-exe>", exe);
                return 0;
            }
        }
        else {
            printf("Usage:\n");
            printf("%s <alias-name> <path-to-exe>", exe);
            
            printf("Type \"%s --help\" to get help\n", exe);
            return 1;
        }
    }

    // write file
    if (!write_alias(argv[0], index, argv[1], argv[2])) {
        return 1;
    }
    
    return 0;
}