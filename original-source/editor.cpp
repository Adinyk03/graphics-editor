//*** GRAPHICS EDITOR PROGRAM 1 (book p.12-72) ***
// NOTE: transcribed from photos of the book. Banner comments shortened;
// "[" in the book's erase loops is a block char (219) mangled in print -> "\xDB".
#include "define.h"
int xmax,ymax,positionx,positiony;
char string[10][20];
int scan,ascii,x=50,y=50,tn,fcolor;

//Prototypes
void start();
void mainscreen(void);
int displaymenu(char **menu, int count);
void reversevedio(int x, int y, char *item, int rev);
void draw(); void edit(); void file(); void linestyle();
int displaylinemenu();
void reversevedio(int cy,int rev,int item);
void wipe(); void erase(); void move(); void copy(); void paint();
void drawline(); void drawbox(); void drawellipse(); void drawcircle(void); void drawarc();
void freehand(); void text();
void getkey(); int movecursor(); void drawcursor(int color);
void DisplayCursorePositon(void); int testkeys();
void cleartext(); void message1(char *msg); void message2(char *msg); void clear_mes(void);
void save(void); void load(void); void newfile(); void print();
int getstring(char *str,int option=0);
int add_file(char name[]); int load_file(); int displayfile();
void save_screen (void); void restore_screen(void);
void *q,*r;
int save_videoram(char file_name[]);   // in vram.cpp
int restore_videoram(char file_name[]);// in vram.cpp

//*** FUNCTION : MAIN ***
int main(void)
{
  int gdriver = EGA, gmode = EGAHI, errorcode;
  // read result of detectgraph call
  errorcode = graphresult();
  if (errorcode != grOk)
  {
    cout<<"Graphics error:" <<grapherrormsg(errorcode)<<"\n";
    cout<<"Press any key to halt:";
    getch();
    exit(1);
  }
  initgraph(&gdriver, &gmode, "c:\\cpp\\bgi");
  unsigned int area,cursorarea;
  //allocate memory in RAM for saving screen contents
  area=imagesize(0,0,200,200);
  r=malloc(area);
  //memory for the area of screen on which the cursor is to be placed
  cursorarea=imagesize(0,0,7,7);
  q=malloc(cursorarea);
  if(r==NULL||q==NULL)
  {
    cout<<"Insufficient memory! Press any key...";
    fflush(stdin);
    getch();
    closegraph();
    restorecrtmode();
    exit(1);
  }
  start();
  clearviewport();
  mainscreen();
  getch();
  return 0;
}

//*** FUNCTION : START ***
void start()
{
  xmax= getmaxx();
  ymax = getmaxy();
  char p[2][20]={"proj1.dra","proj2.dra"};
  for(int i=0;i<2;i++)
  {
    restore_videoram(p[i]);
    setviewport(0,0,xmax,30,1);
    clearviewport();
    setviewport(0,0,xmax,ymax,1);
    setviewport(0,ymax-48,xmax,ymax,1);
    clearviewport();
    setviewport(xmax/2-21,39,xmax/2+60,50,1);
    clearviewport();
    setviewport(0,0,xmax,ymax,1);
    getch();
  }
}

//*** FUNCTION : MAINSCREEN ***
void mainscreen(void)
{
  int choice,ichoice;
  positionx=10;
  positiony=10;
  rectangle(0,0,xmax,30);
  rectangle(0,32,xmax,ymax-50);
  rectangle(0,ymax-48,xmax,ymax);
  choice=displaymenu(menupad,5);
  switch(choice)
  {
    case 0: file();
            break;
    case 1: edit();
            break;
    case 2: draw();
            break;
    case 3: linestyle();
            break;
    case 4: closegraph(); //shut down graphic system
            restorecrtmode(); //restore original video mode
            exit(0);
    case ESC: mainscreen();
  } //end of switch
} // end of mainscreen

//*** FUNCTION : DISPLAYMENU ***
int displaymenu(char **submenu, int count)
{
  int item;
  settextstyle(DEFAULT_FONT,HORIZ_DIR,0);
  int space=(xmax-10)/count;
  int sp =0,positionx=10;
  int tn=textwidth(" ");
  for(item=0;item<count;item++)
  {
    outtextxy(positionx+sp,positiony,submenu[item]);
    sp+=space;
  } //end of for
  reversevedio(positionx,positiony,submenu[0],1);
  item=0;
  positionx=10;
  for(;;)
  {
    getkey();
    if(ascii==0)
    {
      reversevedio(positionx,positiony,submenu[item],0);
      switch(scan)
      {
        case RT_ARW : if(item>=0 && item<count-1)
                      {
                        item++;
                        positionx+=space;
                      } //end of if
                      else
                      {
                        item=0;
                        positionx=10;
                      } //end of else
                      break;
        case LT_ARW : if(item<count && item>0)
                      {
                        item--;           // book prints "item—"
                        positionx-=space;
                      } //end of if
                      else
                      {
                        item=count-1;
                        positionx=xmax-space-tn;
                      } //end of else
                      break;
      } //end of switch
      reversevedio(positionx,positiony,submenu[item],1);
    } //end of if
    if(ascii==ENTER)
      return(item);
    else
    if(ascii==ESC)
      return(ESC);
  } //end of infinite loop
} //end of displaymenu

//*** FUNCTION : REVERSEVIDEO ***
void reversevedio(int x,int y,char *item,int rev)
{
  int len=strlen(item);
  tn=textwidth(" ");
  int n=0;
  fcolor=getcolor();
  if(! rev)
  setcolor(getbkcolor());
  for(int i=0;i<len;i++)
  {
    outtextxy(x+n,y,"\xDB");
    n+=tn;
  } //end of for
  if(rev)
  setcolor(getbkcolor());
  else
  setcolor(fcolor);
  outtextxy(x,y,item);
  setcolor(fcolor);
} //end of function

//*** FUNCTION : DRAW ***
void draw()
{
  cleartext();
  int choice=displaymenu(drawpad,7);
  switch(choice)
  {
    case 0: drawline();     break;
    case 1: drawbox();      break;
    case 2: drawcircle();   break;
    case 3: drawellipse();  break;
    case 4: drawarc();      break;
    case 5: freehand();     break;
    case 6: text();         break;
    case ESC: cleartext();
              mainscreen();
              break;
  } //end of switch
} //end of function

//*** FUNCTION : EDIT ***
void edit()
{
  cleartext();
  int choice=displaymenu(editpad,5);
  switch(choice)
  {
    case 0: wipe();   break;
    case 1: erase();  break;
    case 2: move();   break;
    case 3: copy();   break;
    case 4: paint();  break;
    case ESC: cleartext();
              mainscreen();
              break;
  }//end of switch
} //end of function

//*** FUNCTION : FILE ***
void file()
{
  cleartext();
  int choice=displaymenu(filepad,4);
  switch (choice)
  {
    case 0: save();     break;
    case 1: load();     break;
    case 2: newfile();  break;
    case 3: print();    break;
    case ESC: cleartext();
              mainscreen();
              break;
  } //end of switch
} //end of function file

//*** FUNCTION : LINESTYLE ***
void linestyle()
{
  int lchoice;
  struct linesettingstype linfo;
  //get the current line setting
  getlinesettings(&linfo);
  save_screen();//to save the screen contents
  message2("LINESTYLE:Esc to exit");
  //to display line style menu
  lchoice=displaylinemenu();
  //if ESC key is pressed return to main menu
  if(lchoice==ESC)
  {
    setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
    clear_mes();
    clearviewport();
    setviewport(0,0,xmax,ymax,1);
    restore_screen();
    cleartext();
    mainscreen();
  }//end of if
  if(lchoice>=0 && lchoice<4)
  {
    setlinestyle( lchoice,0,NORM_WIDTH);
    clearviewport();
    setviewport(0,0,xmax,ymax,1);
    restore_screen();
    cleartext();
    mainscreen();
  }//end of if
}//end of function

//*** FUNCTION : DISPLAYLINEMENU ***
int displaylinemenu()
{
  int item;
  setviewport(380,40,600,140,1);
  setlinestyle(SOLID_LINE,0,NORM_WIDTH);
  rectangle(0,0,100,80);
  int space=((120-40-10)/4);
  int ix=10,iy=10,ex=80,ey=iy;
  for(item=0;item<4;item++)
  {
    moveto(ix,iy);
    setlinestyle(item,0,NORM_WIDTH);
    lineto(ex,ey);
    ey=ey+space;
    iy=ey;
  }//end of for loop
  iy=10;
  reversevedio(iy,1,0);
  item=0;
  iy=ey=10;
  for(;;)
  {
    setviewport(0,0,xmax,ymax,1);
    message1("Use arrow keys to select linestyle, Enter to confirm.");
    setviewport(380,40,600,140,1);
    getkey();
    if(ascii==0)
    {
      reversevedio(iy,0,item);
      switch(scan)
      {
        case DW_ARW: if(item>=0 && item<3)
                     {
                       item++;
                       iy+=space;
                     }
                     else
                     {
                       item=0;
                       iy=10;
                     }
                     break;
        case UP_ARW: if(item<4 && item>0)
                     {
                       item--;          // book prints "item—"
                       iy-=space;
                     }
                     else
                     {
                       item=3;
                       iy=space*3+10;
                     }
                     break;
      }//end of switch
      reversevedio(iy,1,item);
    }//end of if
    if(ascii==ENTER)
      return(item);
    else if(ascii==ESC)
      return(ESC);
  } //end of infinite loop
} //end of displayline function

//*** FUNCTION : REVERSEVEDIO (linestyle menu) ***
void reversevedio(int cy,int rev,int item)
{
  if(! rev)
  setcolor(getbkcolor());
  for(int i=9;i<82;i++)
  outtextxy(i,cy-5,"\xDB");
  if(rev)
  setcolor(getbkcolor());
  else
  setcolor(fcolor);
  setlinestyle(item,0,NORM_WIDTH);
  line(10,cy,80,cy);
  setcolor(fcolor);
} //end of reversevedio

//*** FUNCTION : WIPE ***
void wipe()
{
  char ch;
  message2("WIPE:Esc to exit");
  message1(" Are you sure(y/n)?");
  fflush(stdin);
  ch=getch();
  //if ESC key is pressed,return to Edit menu
  if(ch==ESC)
  {
    clear_mes();
    edit();
  }
  //clear the viewport
  if(ch=='y'||ch=='Y')
  {
    setviewport(4,36,xmax-6,ymax-55,1);
    clearviewport();
    setviewport(0,0,xmax,ymax,1);
  }
  clear_mes();
  edit();
}//end of function

//*** FUNCTION : ERASE ***
void erase()
{
  int echoice,x1,y1,x2,y2;
  struct linesettingstype linfo;
  message2("ERASE: Esc to exit");
  message1("Select the first corner");
  //save current screen contents
  save_screen();
  //allow movement of cursor and selection of starting corner
  echoice=movecursor();
  if(echoice==ESC)
  {
    clear_mes();
    cleartext();
    edit();
  }
  //save co_ordinates of the starting corner
  x1=x;
  y1=y;
  //get the curent line settings
  getlinesettings(&linfo);
  //set the settings to the default values
  setlinestyle(SOLID_LINE,0,NORM_WIDTH);
  message1("Use arrow keys to draw rectangle ,Enter to confirm");
  //allow interactive drawing of box
  while(2)
  {
    //store the image of screen where box is to be drawn
    getimage(x1,y1,x,y,r);
    //draw box
    rectangle(x1,y1,x,y);
    //receive key
    getkey();
    //erase box
    setcolor(getbkcolor());
    rectangle(x1,y1,x,y);
    setcolor(fcolor);
    //assign to x2 the smaller of x1 and x, and to y2 that of y1 and y
    x2=x1<x?x1:x;
    y2=y1<y?y1:y;
    //restore the image on screen where box was drawn
    putimage(x2,y2,r,OR_PUT);
    //test the key that has been pressed
    echoice=testkeys();
    //if Esc key is pressed,abandon erasing operation
    if(echoice==ESC)
    {
      restore_screen();
      clear_mes();
      edit();
      break;
    }
    //if Enter key is pressed erase object
    if(echoice==ENTER)
    {
      putimage(x2,y2,r,XOR_PUT);
      save_screen();
      clear_mes();
      edit();
      break;
    }//end of if
  }//end of while(2)
  //restore the original linesettings
  setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
}

//*** FUNCTION : MOVE ***
void move()
{
  int mchoice,x1,y1,x2,y2;
  struct linesettingstype linfo;
  message2("MOVE:Esc to exit");
  message1("Select the first corner");
  save_screen();
  //allow movement of the cursor and selection of starting corner
  mchoice=movecursor();
  if(mchoice==ESC)
  {
    clear_mes();
    edit();
  }
  //save co ordinates of starting corner
  x1=x;
  y1=y;
  //get the current line settings
  getlinesettings(&linfo);
  //set the line settings to the default values
  setlinestyle(SOLID_LINE,0,NORM_WIDTH);
  message1("Use arrow keys to draw rectangle, Enter to confirm");
  while(2)
  {
    //store the image of screen where box is to be drawn
    getimage(x1,y1,x,y,r);
    //draw box
    rectangle(x1,y1,x,y);
    //receive key
    getkey();
    //erase box
    setcolor(getbkcolor());
    rectangle(x1,y1,x,y);
    setcolor(fcolor);
    //assign to x2 the smaller of x1 and x,to y2 that of y1 and y
    x2=x1<x?x1:x;
    y2=y1<y?y1:y;
    //restore the image on screen where box was drawn
    putimage(x2,y2,r,OR_PUT);
    //test the key that has been pressed
    mchoice=testkeys();
    //if esc key is pressed abondon the move
    if(mchoice==ESC)
    {
      //restore the original line settings
      setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
      clear_mes();
      edit();
    }
    //if enter key is pressed
    if(mchoice==ENTER)
    {
      //assign to x1 the greater of x1 and x,y1 to that of y1 and y
      x1=x1>x?x1:x;
      y1=y1>y?y1:y;
      //save coordinates of starting object to be moved
      x=x2;
      y=y2;
      message1("Use arrow keys to move to final position ,enter to confirm");
      //allow interactive movement of the object
      while(3)
      {
        //receive key
        getkey();
        //erase object
        putimage(x,y,r,XOR_PUT);
        //test the key that has been pressed
        mchoice=testkeys();
        //if the object being moved exceeds limits, readjust its position
        if(x>xmax-abs(x1-x2))
        x=xmax-abs(x1-x2);
        if(y>(ymax-50-abs(y1-y2)))
        y=ymax-50-abs(y1-y2);
        //if ESC key is pressed, abandon the movement
        if(mchoice==ESC)
        {
          //restore the original line settings
          setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
          clear_mes();
          edit();
        }
        //if Enter key is pressed make the object permanent
        if(mchoice==ENTER)
        {
          //restore the original line settings
          setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
          putimage(x,y,r,XOR_PUT);
          clear_mes();
          edit();
        }
        //draw object
        putimage(x,y,r,XOR_PUT);
      }//end of while(3)
    }//end of if
  }//end of while(2)
}//end of function

//*** FUNCTION : COPY ***
void copy(void)
{
  int cchoice,x1,x2,y1,y2,flag=1;
  struct linesettingstype linfo;
  message2("COPY:Esc to exit");
  message1("Select the first corner");
  save_screen();
  //allow movement of the cursor and selection of starting corner
  cchoice=movecursor();
  if(cchoice==ESC)
  {
    clear_mes();
    edit();
  }
  //save co ordinates of starting corner
  x1=x;
  y1=y;
  //get the current line settings
  getlinesettings(&linfo);
  //set the line settings to the default values
  setlinestyle(SOLID_LINE,0,NORM_WIDTH);
  message1("Use arrow keys to draw rectangle, Enter to confirm");
  while(2)
  {
    // store the image of screen where box is to be drawn
    getimage(x1,y1,x,y,r);
    //draw box
    rectangle(x1,y1,x,y);
    //receive key
    getkey();
    //erase box
    setcolor(getbkcolor());
    rectangle(x1,y1,x,y);
    setcolor(fcolor);
    //assign to x2 the smaller of x1 and x,to y2 that of y1 and y
    x2=x1<x?x1:x;
    y2=y1<y?y1:y;
    //restore the image on screen where box was drawn
    putimage(x2,y2,r,OR_PUT);
    //test the key that has been pressed
    cchoice=testkeys();
    //if esc key is pressed abondon the move
    if(cchoice==ESC)
    {
      //restore the original line settings
      setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
      clear_mes();
      edit();
    }
    //if enter key is pressed
    if(cchoice==ENTER)
    {
      //assign to x1 the greater of x1 and x,y1 to that of y1 and y
      x1=x1>x?x1:x;
      y1=y1>y?y1:y;
      //save coordinates of starting object to be moved
      x=x2;
      y=y2;
      message1("Use arrow keys to move to final position ,enter to confirm");
      //allow interactive movement of the object
      while(3)
      {
        getkey();
        if(flag!=1)
        //erase object
        putimage(x,y,r,XOR_PUT);
        flag=0;
        //test the image key that has been pressed
        cchoice=testkeys();
        //if the object being moved exceeds limits, readjust its position
        if(x>xmax-abs(x1-x2))
        x=xmax-abs(x1-x2);
        if (y>ymax-50-abs(y1-y2))
        y=ymax-50-abs(y1-y2);
        //if ESC key is pressed, abandon the movement
        if(cchoice==ESC)
        {
          //restore the original line settings
          setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
          clear_mes();
          edit();
        }
        //if Enter key is pressed make the object permanent
        if(cchoice==ENTER)
        {
          setlinestyle(linfo.linestyle,linfo.upattern,linfo.thickness);
          putimage(x,y,r,OR_PUT);
          clear_mes();
          edit();
        }
        //draw object
        putimage(x,y,r,XOR_PUT);
      }//end of while(3)
    }//end of if
  }//end of while(2)
}//end of function

//*** FUNCTION : PAINT ***
void paint()
{
  int pchoice,i=1;
  char ch;
  message2("PAINT: Esc to exit");
  message1("Place cursor within the boundary to be painted,enter to confirm");
  //save current screen contents
  save_screen();
  //allow movement of cursor and selection
  // of the area to be painted
  pchoice=movecursor();
  //if ESC key is pressed abandon the painting operation
  if(pchoice==ESC)
  {
    clear_mes();
    restore_screen();
    edit();
  }
  //if Enter key is pressed ,fill the selected area
  if(pchoice==ENTER)
  {
    setfillstyle(SOLID_FILL,fcolor);
    floodfill(x,y,fcolor);
  }
  message1("Want to change the fill pattern(Y/N) ?");
  fflush(stdin);
  ch=getch();
  if(ch==ESC)
  {
    restore_screen();
    clear_mes();
    edit();
  }
  //allow interactive changing of the fill style
  if(ch=='y'||ch=='Y')
  {
    while(1)
    {
      message1("Press any key to examine the fill style, Enter to confirm");
      fflush(stdin);
      ch=getch();
      if(ch==ENTER)
      break;
      //counter for different fill styles,maximum 12
      i++;
      if(i>11)
      i=0;
      //if ESC key is pressed , abandon the painting operation
      if(ch==ESC)
      {
        restore_screen();
        clear_mes();
        edit();
      }
      //setfillstyle as indicated by i
      setfillstyle(i,fcolor);
      //restore original image and fill bounded region
      restore_screen();
      floodfill(x,y,fcolor);
    }//end of while(1)
  }//end of if
  clear_mes();
  edit();
}//end of function

//*** FUNCTION : DRAWLINE ***
void drawline()
{
  int lchoice,x1,y1,x2,y2;
  message2("LINE: Esc to exit Ctrl+End to Pgdn");
  DisplayCursorePositon();
  while(1)
  {
    message1("select the starting point");
    //save current screen contents
    //getimage(0,32,xmax,ymax-50,p);
    save_screen();
    //allow movement of cursor and selection of starting point
    lchoice=movecursor();
    if(lchoice==ESC)
    {
      clear_mes();
      draw();
    } //end of if
    //save starting point coordinates
    x1=x;
    y1=y;
    message1("Use arrowkeys to draw, enter to confirm");
    //allow interractive drawing of line
    while(2)
    {
      //store the image of screen where line is to be drawn
      getimage(x1,y1,x,y,r);
      //draw line
      moveto(x1,y1);
      lineto(x,y);
      //receive key
      getkey();
      //erase line
      setcolor(getbkcolor());
      moveto(x1,y1);
      lineto(x,y);
      setcolor(fcolor);
      //assign to x2 the smaller of x1 and x,and to y2 that of y1 and y
      x2=x1<x?x1:x;
      y2=y1<y?y1:y;
      //restore the image on screen where line was drawn
      putimage(x2,y2,r,OR_PUT);
      //test the key that has been pressed
      lchoice=testkeys();
      //if Esc key is pressed,abandon line drawing
      if(lchoice==ESC)
      {
        clear_mes();
        draw();
      }//end of if
      //if Enter key is pressed make the line permanent
      if(lchoice==ENTER)
      {
        moveto(x1,y1);
        lineto(x,y);
        //line completed hence start with any line
        break;
      }//end of if
    }//end of while(2)
  }//end of while(1)
}//end of function drawline

//*** FUNCTION : DRAW BOX ***
void drawbox()
{
  int bchoice,x1,y1,x2,y2;
  message2("BOX:Esc to exit");
  while(1)
  {
    message1("select the first corner");
    //save the current screen contents
    save_screen();
    //allow movement of cursor and selection of starting corner
    bchoice=movecursor();
    if(bchoice==ESC)
    {
      clear_mes();
      draw();
    }
    //save coordinates of starting corner
    x1=x;
    y1=y;
    message1("Use arrow keys to select other corner,enter to confirm");
    //allow interactive drawing of box
    while(2)
    {
      //store the image of screen where box is to be drawn
      getimage(x1,y1,x,y,r);
      //draw box
      rectangle(x1,y1,x,y);
      //receive key
      getkey();
      //erase box
      setcolor(getbkcolor());
      rectangle(x1,y1,x,y);
      setcolor(fcolor);
      //assign to x2 the smaller of x1 and x and to y2 that of y1 and y
      x2=x1<x?x1:x;
      y2=y1<y?y1:y;
      //restore the image on screen where box was drawn
      putimage(x2,y2,r,OR_PUT);
      //test the key that has been pressed
      bchoice=testkeys();
      //if esc key is pressed ,abandon box drawing
      if(bchoice==ESC)
      {
        clear_mes();
        draw();
      }
      //if enter key is pressed make the box permanent
      if(bchoice==ENTER)
      {
        rectangle(x1,y1,x,y);
        //box completed hence start with a new box
        break;
      }//end of if
    }//end of while(2)
  }//end of while(1)
}//end of function drawbox

//*** FUNCTION : DRAWELLIPSE ***
void drawellipse()
{
  int echoice,xradius,yradius,x1,x2,y1,y2,xc,yc;
  message2("ELLIPSE :Esc to exit");
  while(1)
  {
    message1("Select the center of ellipse");
    //save current screen contents
    save_screen();
    //allow movement of cursorand selection of center of ellipse
    echoice=movecursor();
    if(echoice==ESC)
    {
      clear_mes();
      draw();
    }
    //save coordinates of center of ellipse
    xc=x;
    yc=y;
    message1("Press arrow keys to draw ellipse,Enter to confirm");
    //allow interactive drawing of ellipse
    while(2)
    {
      //calculate major and minor axis of the ellipse
      xradius=abs(x-xc);
      yradius=abs(y-yc);
      //calculate coordinates of the rectangle
      //in which the ellipse is to be inscribed
      x1=xc-xradius;
      x2=xc+xradius;
      y1=yc-yradius;
      y2=yc+yradius;
      //readjust x1,y1,x2,y2 if their values exceed the limits
      if(x1<4)
      x1=4;
      if(x2>xmax-5)
      x2=xmax-5;
      if(y1<36)
      y1=36;
      if(y2>ymax-54)
      y2=ymax-54;
      //store the image of the screen where ellipse to be drawn
      getimage(x1,y1,x2,y2,r);
      //drawellipse
      ellipse(xc,yc,0,360,xradius,yradius);
      //receive key
      getkey();
      // erase ellipse
      setcolor(getbkcolor());
      ellipse(xc,yc,0,360,xradius,yradius);
      setcolor(fcolor);
      //restore the image on screen where ellipse was drawn
      putimage(x1,y1,r,OR_PUT);
      //test the key that has been pressed
      echoice=testkeys();
      //if Esc pressed, abandon ellipse drawn
      if(echoice==ESC)
      {
        clear_mes();
        draw();
      }
      //if ENTER key is pressed, make ellipse permanent
      if(echoice==ENTER)
      {
        ellipse(xc,yc,0,360,xradius,yradius);
        //ellipse completed hence start with new ellipse
        break;
      }//end of if
    }//end of while(2)
  }//end of while(1)
}//end of function drawellipse

//*** FUNCTION : DRAWCIRCLE ***
void drawcircle(void)
{
  int cchoice,radius,xc,yc,x1,x2,y1,y2;
  message2("CIRCLE: Esc to exit");
  while(1)
  {
    message1("Select the centre of the Circle");
    //save the current screen contents
    save_screen();
    //allow movement of cursor and selection of the circle
    cchoice=movecursor();
    if(cchoice==ESC)
    {
      clear_mes();
      draw();
    }
    //saving the coordinates of the centre of the circle
    xc=x;
    yc=y;
    message1("use LT_ARW and RT_ARW keys to draw to circle, enter to confirm");
    while(2)
    {
      radius=abs(x-xc);
      //calculate the coordinates of rectangle in which the
      //circle is to be inscribed
      x1=xc-radius;
      x2=xc+radius;
      y1=yc-radius;
      y2=yc+radius;
      //readjust x1,x2,y1,y2 if their values exceed the limits
      if(x1<4)
      x1=4;
      if(x2>xmax-5)
      x2=xmax-5;
      if(y1<36)
      y1=36;
      if(y2>ymax-54)
      y2=ymax-54;
      //store the image of the screen where circle is to drawn
      getimage(x1,y1,x2,y2,r);
      //draw circle
      circle(xc,yc,radius);
      getkey();
      //erase circle
      setcolor(getbkcolor());
      circle(xc,yc,radius);
      setcolor(fcolor);
      //restore the image on screen where the circle was drawn
      putimage(x1,y1,r,OR_PUT);
      cchoice=testkeys();
      //if ESC key is pressed abandon the circle drawing
      if(cchoice==ESC)
      {
        clear_mes();
        draw();
      }
      //if enter key is pressed, make the circle permanent
      if(cchoice==ENTER)
      {
        circle(xc,yc,radius);
        //circle completed hence start with a new circle
        break;
      }//end of if
    }//end of while(2)
  }//end of while(1)
}//end of function drawcircle()

//*** FUNCTION : DRAWARC ***
void drawarc()
{
  int achoice,xc,yc,start, end,x1,y1,x2,y2;
  double st_angle,en_angle,radius,s,a,b;
  message2("ARC:Esc to exit");
  while(1)
  {
    message1("Select the center of arc");
    //save current screen contents
    save_screen();
    //allow movement of cursor and selection of center of arc
    achoice=movecursor();
    if(achoice==ESC)
    {
      clear_mes();
      draw();
    }
    //save coordinates of center of arc
    xc=x;
    yc=y;
    message1("Select the starting point of arc, enter to confirm");
    //test the key that has been pressed
    achoice=movecursor();
    //if ESC key is pressed, abandon arc drawing
    if(achoice==ESC)
    {
      clear_mes();
      draw();
    }
    //find the absolute difference between the x coordinates of the
    //center and starting point of arc
    a=abs(x-xc);
    //find the absolute difference between the y coordinates of the
    //center and starting point of arc
    b=2*abs(y-yc);//2 takes care of aspect ratio
    //calculate radius of the arc
    radius=sqrt(a*a + b*b);
    //calculate the starting angle
    st_angle=a*sin(b/radius);   // NOTE: likely meant asin(b/radius) -- kept as printed
    //convert from radians to degrees
    start=(st_angle * 180)/3.14;
    //if the starting point of the arc lies  in the second quadrant
    if((x<=xc) && (y<=yc))
    start=180-start; //take the complement of calculated angle
    else
    {
      //if the starting point of the arc lies in the third quadrant
      if((x<xc) && (y>yc))
      start=180+start;
      else
      {
        //if starting point of the arc lies in the fourth quadrant
        if((x>xc) && (y>yc))
        start=360-start;
      }//end of else
    }//end of else
    message1("Use arrow keys to draw arc, Enter to confirm");
    //calculate coordinates of rectangle in which the arc is
    // to be inscribed
    x1=xc-radius;
    x2=xc+radius;
    y1=yc-0.5 * radius;
    y2=yc+0.5 * radius;
    //readjust x1,x2,y1,y2 if their values exeeds the limits
    if(x1<4)
    x1=4;
    if(x2>xmax-5)
    x2=xmax-5;
    if(y1<36)
    y1=36;
    if(y2>ymax-54)
    y2=ymax-54;
    //allow interactive drawing of arc
    while(2)
    {
      //readjust x and y in instances where attempt is made to strech
      //the arc beyond its radius
      if(x<xc-radius)
      x=xc-radius;
      if(y<yc-radius)
      y=yc-radius;
      if(x>xc+radius)
      x=xc+radius;
      if(y>yc+radius)
      y=yc+radius;
      //calculate ending angle
      a=abs(x-xc);
      b=2*abs(y-yc);
      s=sqrt(a*a + b*b);
      en_angle=a*sin(b/s);
      end=(en_angle*180)/3.14;
      //readjust ending angle as per the quadrant in which the ending
      //point lies
      if((x<=xc) && (y<=yc))
      end=180-end;
      else
      if((x<=xc) && (y>yc))
      end=180+end;
      else
      if((x>xc) && (y>yc))
      end=360-end;
      //store the image of screen where arc is to be drawn
      getimage(x1,y1,x2,y2,r);
      //draw arc
      arc(xc,yc,start,end,radius);
      //receive key
      getkey();
      //erase arc
      setcolor(getbkcolor());
      arc(xc,yc,start,end,radius);
      setcolor(fcolor);
      //restore the image on screen where arc was drawn
      putimage(x1,y1,r,OR_PUT);
      //test the key that has been pressed
      achoice=testkeys();
      //if Esc pressed, abandon arc drawning
      if(achoice==ESC)
      {
        clear_mes();
        draw();
      }
      //if enter key is pressed,make arc permanent
      if(achoice==ENTER)
      {
        arc(xc,yc,start,end,radius);
        //arc completed,hence start with new arc
        break;
      }//end of if
    }//end of while(2)
  }//end of while(1)
}//end of function arc

//*** FUNCTION : FREEHAND ***
void freehand()
{
  int fchoice ;
  message2("FREEHAND:Esc to exit");
  while(1)
  {
    message1("Select starting point");
    //save screen contents
    save_screen();
    //allow movement of cursor and selection of the starting point
    fchoice= movecursor();
    if(fchoice==ESC)
    {
      clear_mes();
      draw();
    }
    message1("Use arrow keys to draw ,Enter to end");
    //allow interactive drawing
    while(2)
    {
      //draw pixel
      putpixel(x,y,fcolor);
      //receive key
      getkey();
      //test the key that has been pressed
      fchoice=testkeys();
      if(fchoice==ESC)
      {
        //restore original screen contents thereby erasing the
        //freehand drawing
        restore_screen();
        clear_mes();
        draw();
      }
      //if enter key is pressed make the freehand permanent
      if(fchoice==ENTER)
      {
        //freehand completed, hence start with a freehand drawing
        break;
      }//end of if
    }//end of while(2)
  }//end of while(1)
}//end of function

//*** FUNCTION : TEXT ***
void text()
{
  char ch,str[50],f=0,s=0,d=0;
  int tchoice;
  message2("TEXT:Esc to exit");
  while(1)
  {
    message1("Enter the text:");
    //receive the text entered
    tchoice=getstring(str);
    if(tchoice==ESC)
    {
      clear_mes();
      draw();
    }
    message1("Select position to place the  text ,Enter to confirm");
    save_screen();
    tchoice=movecursor();
    if(tchoice == ENTER)
    outtextxy(x,y, str);
    message1("want to change the font?(y/n):");
    fflush(stdin);
    ch=getch();
    if(ch==ESC)
    {
      restore_screen();
      clear_mes();
      draw();
    }
    //allow interactive changing of the font of the text
    if(ch=='y'||ch=='Y')
    {
      while(1)
      {
        message1("Press any key to examine the fonts, Enter to confirm");
        fflush(stdin);
        ch=getch();
        if(ch==ENTER)
        break;
        if(ch==ESC)
        {
          restore_screen();
          clear_mes();
          draw();
        }
        outtextxy(x,y,str);
        //counter for different font styles,maximum 5
        f++;
        if(f>4)
        f=0;
        //set the text style as indicated by f
        settextstyle(f,HORIZ_DIR,1);
        //output the text in the choosen style
        restore_screen();
        outtextxy(x,y,str);
        settextstyle(DEFAULT_FONT,HORIZ_DIR,0);
      }//end of while(1)
    }//end of if
    message1("Want to change the size of text?(y/n):");
    fflush(stdin);
    ch=getch();
    //if esc key is pressed return to draw menu
    if(ch==ESC)
    {
      restore_screen();
      draw();
    }
    //allow interactive changing of the size of the text
    if(ch=='y'||ch=='Y')
    {
      while(1)
      {
        message1("Press any key to examine the sizes,Enter to confirm");
        fflush(stdin);
        ch=getch();
        if(ch==ENTER)
        break;
        if(ch==ESC)
        {
          restore_screen();
          draw();
        }
        //counter for different character sizes,maximum 10
        s++;
        if(s>9)
        s=0;
        //set style as indicated by font size, as indicated by s
        settextstyle(f,HORIZ_DIR,s);
        restore_screen();
        outtextxy(x,y,str);
        settextstyle(DEFAULT_FONT,HORIZ_DIR,0);
      }//end of while(1)
    }//end of if
    message1("Want to change the direction(y/n):");
    fflush(stdin);
    ch=getch();
    if(ch==ESC)
    {
      clear_mes();
      restore_screen();
      draw();
    }
    if(ch=='y'||ch=='Y')
    {
      while(1)
      {
        message1("press any key to observe the directions,Enter to confirm");
        fflush(stdin);
        ch=getch();
        if(ch==ENTER)
        break;
        if(ch==ESC)
        {
          clear_mes();
          restore_screen();
          draw();
        }
        //counter for different text direction,maximum 2
        d++;
        if(d>1)
        d=0;
        //set selected style
        settextstyle(f,d,s);
        restore_screen();
        outtextxy(x,y,str);
        settextstyle(DEFAULT_FONT,HORIZ_DIR,0);
      }//end of while(1)
    }//end of if
  }//end of first while(1)
}//end of function text

//*** FUNCTION : GETKEY ***
void getkey()
{
  union REGS i,o;
  //wait till a key is pressed
  while(!kbhit())
  i.h.ah=0; //service number
  //issue interrupt
  int86(22,&i,&o);
  ascii=o.h.al;
  scan=o.h.ah;
} //end of getkey()

//*** FUNCTION : MOVECURSORE ***
movecursor()
{
  int choice;
  while(1)
  {
    //draw the cursor at current x,y,coordinates
    drawcursor(1);
    //receive key
    getkey();
    //erase the cursor from current x y coordinates
    drawcursor(0);
    //test the key that has been hit
    choice=testkeys();
    if(choice==ESC||choice==ENTER)
    return(choice);
  } //end of while(1)
} //end of movecursore

//*** FUNCTION : DRAWCURSOR ***
void drawcursor(int color)
{
  int xx,yy;
  //save image if cursor is to be drawn
  if(color==1)
  {
    getimage(x-3,y-3,x+3,y+3,q);
    color = fcolor;
  }
  //draw horizontal line of the cursor
  for(xx=x-3;xx<=x+3;xx++)
  putpixel(xx,y,color);
  //Draw vertical line of the cursor
  for(yy=y-3;yy<=y+3;yy++)
  putpixel(x,yy,color);
  //Restore image if the cursor has been erased
  if(color==0)
  putimage(x-3,y-3,q,OR_PUT);
} //end of drawcursor

//*** FUNCTION : DISPLAY CURSORE POSITION ***
void DisplayCursorePositon(void)
{
  char *string;
  setcolor(getbkcolor());
  outtextxy(xmax-110,ymax-40,"X:\xDB\xDB\xDB");
  outtextxy(xmax-60,ymax-40,"Y:\xDB\xDB\xDB");
  setcolor(fcolor);
  outtextxy(xmax-110,ymax-40,"X:" );
  outtextxy(xmax-60,ymax-40,"Y:");
  itoa(x-4, string, 10);
  outtextxy(xmax-90,ymax-40,string);
  itoa(y-36,string,10);
  outtextxy(xmax-40,ymax-40,string);
} //end of function

//*** FUNCTION : TESTKEYS ***
testkeys()
{
  //If cursor movement key is hit,update values of x,y
  if(ascii==0)
  {
    switch(scan)
    {
      case DW_ARW: y++;
                   break;
      case UP_ARW: y--;
                   break;
      case LT_ARW: x--;
                   break;
      case RT_ARW: x++;
                   break;
      case HOME:   x=4;
                   break;
      case END:    x=xmax-5;
                   break;
      case CTRL_HOME: x=4;
                      y=36;
                      break;
      case CTRL_END:  x=xmax-5;
                      y=ymax-54;
                      break;
    } //end of switch
  } //end of if
  else
  {
    if(ascii==ENTER)
    return(ENTER);
    if(ascii==ESC)
    {
      restore_screen();
      return(ESC);
    }//end of if
    if(ascii==TAB)
    x+=10;
  }//end of else
  //readjust x,y if their values exceed the limits
  if(x>xmax-5)
  x=xmax-5;
  if(x<4)
  x=4;
  if(y>ymax-54)
  y=ymax-54;
  if(y<36)
  y=36;
  DisplayCursorePositon();
  return(100);
}//end of function

//*** FUNCTION : CLEAR TEXT ***
void cleartext()
{
  setcolor(getbkcolor());
  //to erase the top line
  for(int i=10;i<xmax-10;i+=tn)
  outtextxy(i,10,"\xDB");
  setcolor(fcolor);
}

//*** FUNCTION : MESSAGE1 ***
void message1(char *msg)
{
  int space =10 ;
  setcolor(getbkcolor());
  for(int i = 0; i<55; i++)
  {
    outtextxy(space,ymax-40,"\xDB");
    space +=tn;
  }
  setcolor(fcolor);
  outtextxy(10,ymax-40,msg);
}

//*** FUNCTION : MESSAGE2 ***
void message2(char *msg)
{
  int space =10 ;
  setcolor(getbkcolor());
  for(int i = 0; i<55; i++)
  {
    outtextxy(space,ymax-10,"\xDB");
    space +=tn;
  }
  setcolor(fcolor);
  outtextxy(10,ymax-10,msg);
}

//*** FUNCTION : CLEAR_MES ***
void clear_mes()
{
  setviewport(2,ymax-46,xmax-120,ymax-2,1);
  clearviewport();
  setviewport(0,0,xmax,ymax,1);
} //end of clear_mes

//*** FUNCTION : SAVE ***
void save(void)
{
  //save content of the screen
  save_screen();
  //find the ending point of viewport
  int vex=((2*xmax/3)-xmax/3);
  int vey=ymax-200-100;
  //set viewport
  setviewport((xmax/3),100,(2*xmax/3),(ymax-200),1);
  clearviewport();
  //draw rectangle
  rectangle(0,0,vex-1,vey-1);
  outtextxy(10,2,"SAVE FILE AS: ");
  //to get the names of stored file
  char save[20];   // NOTE: shadows function name 'save' (legal in Turbo C++)
  //to type the file name
  int schoice=getstring(save,1);
  clearviewport();
  //set viewport to original size
  setviewport(0,0,xmax,ymax,1);
  restore_screen();
  //if ENTER key is pressed
  if(schoice==ENTER)
  {
    //To delete the previous file name
    setviewport(xmax/2-17,39,xmax/2+60,50,1);
    clearviewport();
    setviewport(0,0,xmax,ymax,1);
    outtextxy(xmax/2-20,40,save);
    cleartext();
    clear_mes();
    save_videoram(save);
    load_file();
    add_file(save);
  } //end of if
  cleartext();
  mainscreen();
}//end of function

//*** FUNCTION : LOAD ***
void load(void)
{
  //save content of the screen
  save_screen();
  //find the ending point of viewport
  int vex=(2*xmax/3-xmax/3);
  int vey=ymax-100-50;
  //set viewport
  setviewport((xmax/3),100,(2*xmax/3),(ymax-50),1);
  clearviewport();
  //draw rectangle
  rectangle(0,0,vex,vey);
  outtextxy(10,2,"LOAD FILE : ");
  //to get the names of stored file
  load_file();
  //display the file names
  int load= displayfile();
  clearviewport();
  //set viewport to original size
  setviewport(0,0,xmax,ymax,1);
  if(load==ESC)
  restore_screen();
  else
  {
    cleardevice();
    restore_videoram(string[load]);
  }
  cleartext();
  clear_mes();
  mainscreen();
}//end of function

//*** FUNCTION : NEW ***
void newfile()
{
  clearviewport();
  mainscreen();
}

//*** FUNCTION : PRINT ***
void print()
{
  char ch;
  union REGS i,o;
  message1("Esc to exit");
  message2("Set up the printer and press any key ");
  fflush(stdin);
  ch=getch();
  //if escape key is pressed, return to file menu
  if(ch==ESC)
  {
    clear_mes();
    file();
  }
  //issue interrupt for printing the graphic screen
  int86(5,&i,&o);
  file();
}//end of function print

//*** FUNCTION : GETSTRING ***
int getstring(char *str,int option)
{
  int i=0;
  char ch,ch1[2],bch[2];
  //receive text
  while(1)
  {
    fflush(stdin);
    ch =getch();
    //if special key like arrow keys are hit,ignore them
    if(ch==0)
    {
      getch();
      continue;
    }
    if(ch==ENTER)
    {
      str[i]='\0';
      return(ENTER);
    }
    if(ch==ESC)
    return (ESC);
    //if back space key is hit
    if(ch=='\b'&& i>0)
    {
      i--;
      setcolor(getbkcolor());
      bch[0]=str[i];
      bch[1]='\0';
      if(option==0)
      {
        //erase the previously entered character
        outtextxy(175+(i*tn),ymax-40,bch);
      }
      else
      outtextxy(15+(i*tn),15,bch);
      setcolor(fcolor);
      continue;
    }//end of if
    //ignore control characters
    if(ch<32)
    continue;
    //if not, display it on the screen
    ch1[0] = ch;
    ch1[1] ='\0';
    if(option==0)
    outtextxy(175+(i*tn),ymax-40,ch1);
    else
    outtextxy(15+(i*tn),15,ch1);
    str[i]=ch;
    i++;
    //accept maximum of 50 characters
    if(i==50 && option==0)
    {
      str[i]='\0';
      break;
    }
    else if(option==1 && i==20)
    {
      str[i]='\0';
      break;
    }
  }//end of while(1)
  return(0);
}//end of function

//*** FUNCTION : ADD_FILE ***
int add_file(char name[])
{
  FILE *pf;
  pf=fopen("file.gra","a");
  int i=0,test=0;
  while(string[i][0]!='\0')
  {
    if(strcmp(name,string[i])==0)
    {
      test=1;
      break;
    }//end of if
    i++;
  } //end of while
  if (test==0)
  {
    fputs(name,pf);
    fputc('\n',pf);
  }
  fclose(pf);
  return 0;
} //end of function

//*** FUNCTION : LOAD_FILE ***
int load_file()
{
  FILE *pf;
  pf=fopen("file.gra","r");
  int i=0;
  while(!feof(pf))
  {
    fgets(string[i],20,pf);
    string[i][strlen(string[i])-1] = '\0';
    i++;
  }
  string[i][0]='\0';
  fclose(pf);
  return 0;
}

//*** FUNCTION : DISPLAYFILE ***
int displayfile()
{
  int i=0;
  settextstyle(DEFAULT_FONT,HORIZ_DIR,0);
  int sp =0,px=10,py=15;
  while(string[i][0]!='\0')
  {
    outtextxy(px,py+sp,string[i]);
    sp+=18;
    i++;
  }//end of while
  reversevedio(px,py,string[0],1);
  i=0;
  py=15;
  for(;;)
  {
    getkey();
    if(ascii==0)
    {
      reversevedio(px,py,string[i], 0);
      switch(scan)
      {
        case DW_ARW :if(i>=0 && i<9)
                     {
                       i++;
                       py+=18;
                     }
                     else
                     {
                       i=0;
                       py=15;
                     }
                     break;
        case UP_ARW : if(i<10 && i>0)
                     {
                       i--;
                       py-=18;
                     }
                     else
                     {
                       i=9;
                       py=15+9*18;
                     }
                     break;
      }//end of switch
      reversevedio(px,py,string[i],1);
    }//end of if
    if(ascii==ENTER)
    return(i);
    else
    if(ascii==ESC)
    return(ESC);
  } //end of infinite loop
}

//*** FUNCTION : SAVE_SCREEN / RESTORE_SCREEN ***
void save_screen(void)
{
  movedata(0xa000,0,0xa000,0x8000,0x7fff);
}//end of function

void restore_screen(void)
{
  movedata(0xa000,0x8000,0xa000,0,0x7fff);
}
