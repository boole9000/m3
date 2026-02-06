#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "config.h"

//I hope you like Spaghetti.

void clrln(WINDOW *mainwin, int line, int limit);	//deletes all characters on a line.
int scrawl(WINDOW *mainwin, int range, int lnum, int fbuf, char *path); //draws part of the subject file until the screen is filled, range is the size of the window, lnum is the starting point in the file.
char *fline(int line, int fbuf, char *path);	//call this function everytime you wanna fetch a line from the file, line is the line num on screen, fbuf is the maximum string length according to screen size
//char *search(WINDOW *winput, int fbuf);	//handles searching items.
int search(WINDOW *winput, int fbuf, char *searchstr);	//handles searching items.
void vitrify(WINDOW *);

//path being path to a file, fbuf being the largest string allowed to be returned.
int menu(char *path, const int fbuf, char *rslt) {	//function returns an empty string as a quit or error.

	int maxy, maxx, oldx, oldy, sy, sx;	//sy and sx are maxy and maxx for stdscr
	int cursor = 1;	//the user cursor.
	unsigned int input;
	//char *rslt = (char *)malloc(fbuf);
	int pgnm = 0;	//when incrementing pages, add the maximum page size to this value
			//subtract when decrementing
	bool inCharge = false;	//Remembers if this program started ncurses or not.	
	if (!(stdscr)) {	//if ncurses has not begun, start it. 
		initscr();
		start_color();
		curs_set(0);
		cbreak();
		noecho();
		halfdelay(gfresh);
		inCharge = true;
	}
	getmaxyx(stdscr, sy, sx);
	init_pair(1, menuWinc, backgroundc);	//establish colour.
	attr_t colourSet;
	colourSet = A_NORMAL | COLOR_PAIR(1);		
	attr_t searchcol;	//search bar colour.
	searchcol = A_NORMAL | COLOR_PAIR(1);	
	
	WINDOW *mainwin;	//Holds the list
	mainwin = newwin(sy - 3, sx, 0, 0);
	keypad(mainwin, TRUE);

	WINDOW *searchwin;	//Has the search bar at the bottom.
	searchwin = newwin(3, sx, sy - 3, 0);
	keypad(searchwin, TRUE);

	wattr_on(mainwin, colourSet, NULL);
	wbkgd(mainwin, COLOR_PAIR(1));		//set mainwindow background.	
	box(mainwin, ACS_VLINE, ACS_HLINE);	
	scrawl(mainwin, sy, 0, fbuf, path);	//Draw main window
	clrln(mainwin, cursor, sx - 1);
	wattr_off(mainwin, colourSet, NULL);
	colourSet = A_STANDOUT | COLOR_PAIR(1);
	wattr_on(mainwin, colourSet, NULL);	
	mvwaddstr(mainwin, cursor, 1, fline(cursor, fbuf, path));
	wattr_off(mainwin, colourSet, NULL);
	wnoutrefresh(mainwin);

	wattr_on(searchwin, searchcol, NULL);
	wbkgd(searchwin, COLOR_PAIR(1));
	box(searchwin, ACS_VLINE, ACS_HLINE);	//searchwindow
	mvwprintw(searchwin, 1, 1, "/");	
	wnoutrefresh(searchwin);
	wattr_off(searchwin, searchcol, NULL);
	
	doupdate();

	MEVENT mevent;
	mmask_t ismouse = mousemask(ALL_MOUSE_EVENTS, NULL);
	getmaxyx(stdscr, oldy, oldx);

	while (1) { //User interaction loop.
		getmaxyx(mainwin, maxy, maxx);
		getmaxyx(stdscr, sy, sx); 
		if (sy != oldy || sx != oldx) {	//dynamic window resize
			erase();
			wnoutrefresh(stdscr);
			werase(mainwin);
			werase(searchwin);
			
			wresize(mainwin, sy - 3, sx);
			colourSet = A_NORMAL | COLOR_PAIR(1);
			wattr_on(mainwin, colourSet, NULL);	
			box(mainwin, ACS_VLINE, ACS_HLINE);	
			scrawl(mainwin, sy, 0, fbuf, path);	
			clrln(mainwin, cursor, maxx - 1);
			colourSet = A_STANDOUT | COLOR_PAIR(1);
			mvwaddstr(mainwin, cursor, 1, fline(cursor, fbuf, path));
			wattr_off(mainwin, colourSet, NULL);
			wnoutrefresh(mainwin);
		
			wresize(searchwin, 3, sx);	
			mvwin(searchwin, sy - 3, 0);
			colourSet = A_NORMAL | COLOR_PAIR(1);
			wattr_on(searchwin, colourSet, NULL);	
			box(searchwin, ACS_VLINE, ACS_HLINE);
			mvwprintw(searchwin, 1, 1, "/");	
			wattr_off(searchwin, colourSet, NULL);	
			wnoutrefresh(searchwin);
			cursor = 1;	
			oldy = sy;
			oldx = sx;
			
			doupdate();
		}
		input = wgetch(mainwin); 
		
		if (input == KEY_MOUSE) {
			getmouse(&mevent); //mouse inputs match equivalent keyboard inputs.
			if (mevent.bstate & BUTTON5_PRESSED) input = 106; 
			if (mevent.bstate & BUTTON4_PRESSED) input = 107;	
			if (mevent.bstate & BUTTON1_CLICKED) input = 10; 
			if (mevent.bstate & BUTTON3_CLICKED) input = 81; 
		} 
		if (input == KEY_DOWN || input == 106) {	//If scrolling down
			clrln(mainwin, cursor, maxx - 10);		//clear the line
			colourSet = A_NORMAL | COLOR_PAIR(1);	//establish colour
			wattr_on(mainwin, colourSet, NULL);	//apply colour
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path)); //add flat string
			box(mainwin, ACS_VLINE, ACS_HLINE);	//box
			wattr_off(mainwin, colourSet, NULL);	//disable colour.	
			cursor++;				//increment to next line
			if (cursor == maxy - 1) {	//if at bottom, draw new page
				pgnm += maxy - 2; //pgnm is the cursor value if it never reset
				clearok(mainwin, true);
				wclear(mainwin);
				wattr_on(mainwin, colourSet, NULL);
				scrawl(mainwin, sy, pgnm, fbuf, path);
				box(mainwin, ACS_VLINE, ACS_HLINE);
				wattr_off(mainwin, colourSet, NULL);
				cursor = 1;
			}
			clrln(mainwin, cursor, maxx - 1);		
			colourSet = A_STANDOUT | COLOR_PAIR(1);	//establish bold
			wattr_on(mainwin, colourSet, NULL);	//apply bold
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path));	//add bold string
			wattr_off(mainwin, colourSet, NULL);
		}			
		else if (input == KEY_NPAGE /* pagedown */) {
			clrln(mainwin, cursor, maxx - 10);		
			colourSet = A_NORMAL | COLOR_PAIR(1);	
			wattr_on(mainwin, colourSet, NULL);	
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path));	
			box(mainwin, ACS_VLINE, ACS_HLINE);
			wattr_off(mainwin, colourSet, NULL);	
			cursor += maxy / 2;				
			if (cursor >= maxy) {	
				pgnm += maxy - 2; //pgnm is the cursor value if it never reset
				clearok(mainwin, true);
				wclear(mainwin);
				wattr_on(mainwin, colourSet, NULL);
				scrawl(mainwin, sy, pgnm, fbuf, path);
				box(mainwin, ACS_VLINE, ACS_HLINE);
				wattr_off(mainwin, colourSet, NULL);
				cursor = 1;
			}
			clrln(mainwin, cursor, maxx - 1);		
			colourSet = A_STANDOUT | COLOR_PAIR(1);	
			wattr_on(mainwin, colourSet, NULL);	
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path));	
			wattr_off(mainwin, colourSet, NULL);
		}			
		else if ((input == KEY_UP || input == 107) && cursor > 0) {
			clrln(mainwin, cursor, maxx - 10);		
			colourSet = A_NORMAL | COLOR_PAIR(1);	
			wattr_on(mainwin, colourSet, NULL);	
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path));	
			box(mainwin, ACS_VLINE, ACS_HLINE);
			wattr_off(mainwin, colourSet, NULL);
			cursor--;				
			if (cursor == 0) {	//if at top, draw new page
				if (pgnm >= maxy - 2) {
					pgnm -= maxy - 2; //pgnm is the cursor value if it never reset
					clearok(mainwin, true);
					wclear(mainwin);
					wattr_on(mainwin, colourSet, NULL);
					scrawl(mainwin, sy, pgnm, fbuf, path);
					box(mainwin, ACS_VLINE, ACS_HLINE);
					wattr_off(mainwin, colourSet, NULL);
					cursor = maxy - 2;
				}
				else {	//handles scrolling up on the first line.
					cursor++;
				}
			}
			clrln(mainwin, cursor, maxx - 1);		
			colourSet = A_STANDOUT | COLOR_PAIR(1);	
			wattr_on(mainwin, colourSet, NULL);
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf,  path));	
			wattr_off(mainwin, colourSet, NULL);
		}	
		else if (input == KEY_PPAGE/*107*/) { 
			clrln(mainwin, cursor, maxx - 10);		
			colourSet = A_NORMAL | COLOR_PAIR(1);	
			wattr_on(mainwin, colourSet, NULL);
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path));	
			box(mainwin, ACS_VLINE, ACS_HLINE);
			wattr_off(mainwin, colourSet, NULL);
			cursor -= maxy / 2;				
			if (cursor <= 0) {	//if at top, draw new page
				cursor = 1;
				if (pgnm >= maxy - 2) {
					pgnm -= maxy - 2; 
					clearok(mainwin, true);
					wclear(mainwin);
					wattr_on(mainwin, colourSet, NULL);
					scrawl(mainwin, sy, pgnm, fbuf, path);
					box(mainwin, ACS_VLINE, ACS_HLINE);
					wattr_off(mainwin, colourSet, NULL);
					cursor = maxy - 2;
				}
			}
			clrln(mainwin, cursor, maxx - 1);		
			colourSet = A_STANDOUT | COLOR_PAIR(1);	
			wattr_on(mainwin, colourSet, NULL);
			mvwaddstr(mainwin, cursor, 1, fline(pgnm + cursor, fbuf, path));	
			wattr_off(mainwin, colourSet, NULL);
		}
		else if (input == 47 ) {				//handles searching with /
			char *sret = (char *)malloc(fbuf);
			int retype = search(searchwin, fbuf, sret);
			if (sret[0] == '\0' | sret[0] == ' ') {		//if string is empty, quit to menu.
				free(sret);
				continue;		
			}
			else {
				clearok(mainwin, true);
				werase(mainwin);
				(!(strcmp(sret, "boole1999"))) ? vitrify(mainwin):0; 
				delwin(mainwin);
				if (inCharge) {
					endwin();
				}
				strcpy(rslt, sret);
				free(sret);
				return retype;
			}
		}		
		else if (input == 10 | input == 9) {	//enter or tab 
			strcpy(rslt, fline(cursor + pgnm, fbuf, path));	//copy the current line to rslt.
			if (strlen(rslt) == 1 && rslt[0] == ' ') {	//if rslt is empty...
				rslt[0] = '\0';
				return -1;
			}	
			else {
			rslt[strcspn(rslt, "\n")] = 0;	//remove the newline only if it exists. A very powerful magic
			}
			clearok(mainwin, true);		//clear everything
			wclear(mainwin);		
			delwin(mainwin);		//delete the windows we used.
			delwin(searchwin);
			if (inCharge) {			//end curses if we started it.
				endwin();
			}
			if (input == 10) { 	
				return 0;
			}
			else {
				return 1;
			}	
		}	
		else if (input == 81 | input == 113 | input == 27) {	//Q, q, and ESC
			clearok(mainwin, true);
			wclear(mainwin);
			delwin(mainwin);
			delwin(searchwin);
			rslt[0] = '\0';		//return NULL, just in case.
			if (inCharge) {
				endwin();
			} 
			return -1;
		}	
		wrefresh(mainwin);
	}	
	
	clearok(mainwin, true);
	wclear(mainwin);
	return -1;		//this will likely never be called, but it's good practice to have here anyway. 
}
void clrln(WINDOW *mainwin, int line, int limit) {

	int pos = 0;	
	while (pos < limit) {	//iterate across the line, deleting every character.
		pos++;
		mvwdelch(mainwin, line, 1);		//They all seem to work, so who knows what's better?
	}
}

int scrawl(WINDOW *mainwin, int range, int lnum, int fbuf, char *path) {	
	
	char *line;
	char eof[2] = " "; //How did I go so wrong?
	int iter = 1;	//marks the current screen line

	while(iter < range - 1) {	//iterate down the page, printing lines as you go.	
	line = fline(++lnum, fbuf, path);		//TODO: the file should only need to be opened once per call. 
			
	if (strcmp(line, eof) == 0) {	//check for end of file.	
		break;
	}
	mvwaddstr(mainwin, iter, 1, line);
	iter++;
	}					
	box(mainwin, ACS_VLINE, ACS_HLINE); //TODO: Box is being called both here, and everytime scrawl is called elsewhere
	free(line);
	return 0;
}

char *fline(int line, int fbuf, char *path) {

	int end, loop;
	char *hold = (char *)malloc(fbuf);	
	hold[0] = '\0'; 
	FILE *plyst = fopen(path, "r");
	if (plyst == NULL) 
		return NULL;
	for (end = loop = 0; loop < line; loop++) { //section reads the line
		if (0 == fgets(hold, fbuf, plyst)) {
			end = 1;
			break;
		}
	}
	if (!end) {
		fclose(plyst);
		return hold;
	}
	if (end) {
		strcpy(hold, " ");
		fclose(plyst);
		return hold;
	}
}

//char *search(WINDOW *winput, int fbuf) {	
int search(WINDOW *winput, int fbuf, char *searchstr) {	
	curs_set(1);		//turn cursor on
	int cursx, cursy;	//cursor coordinates.
	int maxy, maxx, oldy, oldx;
	unsigned int mark = 0;		//acts as a sentinel for the searchstr
	wmove(winput, 1, 2);		//place the cursor
	unsigned int searchinput;	//user search input
	attr_t scol = A_NORMAL | COLOR_PAIR(1);
	wattr_on(winput, scol, NULL);
	getmaxyx(stdscr, maxy, maxx);
	oldx = maxx, oldy = maxy;
	while (1) {
		getyx(winput, cursy, cursx);
		getmaxyx(stdscr, maxy, maxx);
		if (maxx != oldx || maxy != oldy) {	//if screen resize, return to menu.	
			searchstr[0] = '\0';
			curs_set(0);
			wattr_off(winput, scol, NULL);
			return -1;
		}
		searchinput = wgetch(winput);		//receive input
		if (searchinput == 27) {	//if ESC, return to menu.
			werase(winput);
			box(winput, ACS_VLINE, ACS_HLINE);
			mvwprintw(winput, 1, 1, "/");
			curs_set(0);
			searchstr[0] = '\0';
			wattr_off(winput, scol, NULL);
			wrefresh(winput);
			return -1;
		}
		if (searchinput == 10 | searchinput == 9) {	//If ENTER
			wattr_off(winput, scol, NULL);
			curs_set(0);
			searchstr[mark] = '\0';
			if (searchinput == 10) {
				return 0;
			}	
			else {
				return 1;
			}
		}//Different ncurses implementations have different values for backspace, generally 8 or 127.
		if (searchinput == 263 || searchinput == 8 || searchinput == 127) {//If BACKSPACE OR DELETE 
				if (cursx > 2) {	//prevent user from deleting window structure
					
					mvwdelch(winput, cursy, maxx - 1);
					mvwdelch(winput, cursy, --cursx);//Method deletes characters from the window 
					//delete the ACS_VLINE at the end, delete a character, then replace the VLINE.	
					mvwaddch(winput, cursy, maxx - 1, ACS_VLINE);
					wmove(winput, cursy, cursx);
					
					(mark > 0) ? --mark:0;		//if mark is greater than zero, decrement.
					searchstr[mark] = '\0';
					wrefresh(winput);	
				}
		}
		else if (32 <= searchinput && searchinput <= 254) { //guards against special characters and overflow	
			(cursx < maxx - 1) ? waddch(winput, searchinput):0; //If not at end of window, add character.	
			searchstr[mark] = searchinput;	//add the input
			(mark < fbuf) ? mark++:0; //Ternary operator gang, if mark is below fbuf, continue incrementing.
			wrefresh(winput);	
		}
	}	
}

void vitrify(WINDOW *mainwin) {	//This doesn't work anymore, but whatever I guess.
	int maxy, maxx, centy, centx; getmaxyx(mainwin, maxy, maxx);
	centy = maxy / 2; centx = maxx / 2;
	mvwaddch(mainwin, centy - 2, centx - 2, 43);mvwaddch(mainwin, centy - 2, centx + 2, 43);
	mvwaddch(mainwin, centy + 1, centx - 4, ACS_LLCORNER);mvwaddch(mainwin, centy + 1, centx - 3, ACS_HLINE);
	mvwaddch(mainwin, centy + 1, centx - 2, ACS_HLINE);mvwaddch(mainwin, centy + 1, centx - 1, ACS_HLINE);
	mvwaddch(mainwin, centy + 1, centx, ACS_HLINE);mvwaddch(mainwin, centy + 1, centx + 1, ACS_HLINE);
	mvwaddch(mainwin, centy + 1, centx+2, ACS_HLINE);mvwaddch(mainwin, centy + 1, centx+3, ACS_HLINE);
	mvwaddch(mainwin, centy + 1, centx + 4, ACS_LRCORNER);
	wrefresh(mainwin);wgetch(mainwin);
	return;	
}
