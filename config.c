#include <ncurses.h>
#include "config.h"
/*
  There are 8 curses defined colours, and 8 windows.
  Here they are:
	COLOR_RED
	COLOR_GREEN
	COLOR_BLUE
	COLOR_CYAN
	COLOR_YELLOW
	COLOR_MAGENTA
	COLOR_WHITE
	COLOR_BLACK 
  However, 1 colour needs to be the background.
  So you have 7 options for window colours.
  If you try to invent a colour, the program won't compile
  The actual appearance of these colours are machine dependent.
*/

//These are the default window colours.
//You can change any of these to a compatible value according to your preference.
const int infoWinc = COLOR_RED;			//Info window, default is red 
const int prevWinc = COLOR_GREEN;		//previous track, default is green 
const int nextWinc = COLOR_BLUE;		//next track, default is blue
const int pauseWinc = COLOR_CYAN;		//pause and play, default is cyan
const int progBarc = COLOR_YELLOW;		//progress bar, default is yellow
const int shuffleWinc = COLOR_MAGENTA;		//shuffle, default is magenta
const int quitWinc = COLOR_WHITE;		//quit, default is white
const int albumWinc = COLOR_WHITE;		//Album selection, default is white
const int menuWinc = COLOR_CYAN;		//Album selection menu, default is cyan
const int backgroundc = COLOR_BLACK;		//Background - Black is recommended.



//Value determines the rate at which certain screen elements are refreshed, such as the progress bar.
//default is 15, maximum is 255
//If value is zero, system will only update when it receives input.
const unsigned int gfresh = 15;		//As this number increases, the load decreases. 


//This value determines how long a button will flash after it was pressed, in microseconds.
//default is 80000, comfortable values range from 20000 to 100000
//If value is zero, flash is disabled
const unsigned int gflash = 40000;	//It's a good idea to keep this smaller on slower systems 


//This value determines how many data points are shown in the data window.
//The default is 7, the maximum is 10 
unsigned int dats = 7;	//If you have a slow hard drive, decreasing this number can help speed up the program.


//This is the path to the directory that will hold any temporary files created by the program.
//Default is "/tmp"
//ensure that the directory you specify has write permissions, and the path is absolute.
char tmpdir[] = "/tmp";

//Don't change this one, it's for internal purposes.
char *confdir = tmpdir; 

