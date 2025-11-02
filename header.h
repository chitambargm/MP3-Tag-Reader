#include<stdio.h>
#include<string.h>

struct song
{
    char tag[5];
    int size;
    char flag[3];
    char data[600];
};


void convert(int *size);
void read_tag(struct song *S,FILE *fptr);
void read_size(struct song *S,FILE *fptr);
void read_data(struct song *S,FILE*fptr);
void view(char *file_name,struct song *S);
void edit(char *file_name,char *ch,char *str,struct song *S);
void help (char *ch);
int validation_edit(int argc,char *argv[]);
int validation_view(int argc,char *argv[]);
int validation_help(int argc,char *argv[]);