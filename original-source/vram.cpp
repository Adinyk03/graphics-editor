//*** GRAPHICS EDITOR PROGRAM 2 (book p.73-74) ***
#include <iostream.h>
#include <stdio.h>
#include <graphics.h>
#include <conio.h>
#include <io.h>
#include <process.h>
#include <string.h>
const int MAX = 0x7FFF;

int save_videoram(char file_name[])
{
  char far *video = (char far *)0xA0000000;
  FILE *in;
  if ((in = fopen(file_name, "w")) == NULL)
  {
    cout<<"Cannot open inputfile.\n";
    return 1;
  }
  for(int i=0;i<MAX;i++)
    fputc(video[i], in);
  fclose(in);
  return 0;
}

int restore_videoram(char file_name[])
{
  char far *video = (char far *)0xA0000000;
  FILE *out;
  if ((out = fopen(file_name, "r")) == NULL)
  {
    cout<<"Cannot open outputfile.\n";
    return 1;
  }
  char ch;
  for(int i=0;i<MAX;i++)
  {
    ch = fgetc(out);
    video[i]= ch;
  }
  fclose(out);
  return 0;
}
