#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "pish.h"

static char pish_history_path[1024] = {'\0'};

/*
 * Set history file path to ~/.pish_history.
 */
static void set_history_path()
{
    const char *home = getpwuid(getuid())->pw_dir;
    strncpy(pish_history_path, home, 1024);
    strcat(pish_history_path, "/.pish_history");
}

void add_history(const struct pish_arg *arg)
{
    // set history path if needed
    if (!(*pish_history_path)) {
        set_history_path();
    }

    FILE *file = fopen(pish_history_path, "a");
    if (file == NULL) {
        return;
    }
    for (int i = 0; i < arg->argc; i++) {
        fprintf(file, "%s", arg->argv[i]);
        if (i < arg->argc - 1) { //do not put space at last one
            fprintf(file, " ");
        }
    }
    fprintf(file, "\n"); 
    
    
    fclose(file);



    /* 
     * TODO:
     * - open (and create if needed) history file at pish_history_path.
     * - write out the command stored in `arg`; argv values are separated
     *   by a space.
     */
}

void print_history()
{
    // set history path if needed
    if (!(*pish_history_path)) {
        set_history_path();
    }

    /* TODO: read history file and print with index */

    FILE * file = fopen( pish_history_path , "r");
    if (file==NULL){
        return; 
    }

    
    //ssize_t getline(char **lineptr, size_t *n, FILE *stream);
    char *lineptr = NULL; 
    size_t n = 0;

    int idx = 1;

    while(getline(&lineptr, &n, file )!=-1){
        printf("%d %s", idx, lineptr);
        idx++;
    }

    free(lineptr); fclose(file);
}

