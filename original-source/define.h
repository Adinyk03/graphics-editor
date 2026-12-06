//*** GRAPHICS EDITOR HEADER FILE (book p.10) ***
#include <conio.h>
#include <string.h>
#include <math.h>
#include <iostream.h>
#include "graphics.h"
#include "dos.h"
#include "process.h"
#include "alloc.h"
#include "stdlib.h"
#include "stdio.h"
#include "fcntl.h"

//macro definitions for various keys
#define ESC 27
#define ENTER 13
#define DW_ARW 80
#define LT_ARW 75
#define RT_ARW 77
#define UP_ARW 72
#define HOME 71
#define END 79
#define TAB 9
#define CTRL_HOME 119
#define CTRL_END 117

//various menu definitions (book p.11)
char *menupad[]={"file","Edit","draw","Line style","eXit"};
char *drawpad[]={"Line","Box","Circle","Ellips","Arc","Freehand","Text"};
char *editpad[]={"Wipe","Erase","Move","Copy","Paint"};
char *filepad[]={"Save","Load","New","Print"};
