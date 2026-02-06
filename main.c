#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "menu.h"
#include "scripts.h"
#include "alphs.h"
#include "config.h"




//m3 version 1.0.0 
WINDOW *minit(WINDOW *, int, bool, bool);//draws a window, takes that window pointer, the ID, bold flag, and misc flag. 
float proghandlr(WINDOW *, int);//draws progress in the progress bar, takes the window and the windows maxx. 
int getInfo(WINDOW *, int maxx);	//fills the info window with info.
int mhandlr(WINDOW *, int wnum, MEVENT mevent);	//handles events, takes the window, ID, and the mouse event.
int checkmpd();			//checks to see if mpd is running
int maxlength(char *path);	//takes a file path, determines the longest line in that file, returns the length.
void bide(clock_t);	//wait for a value of microseconds
int oldp;		//stores previous pause state.
uint32_t progint;	//stores numerical user inputs.
bool cRep = false;		//if the looping function was activated by the repeat function, it's true, false if user active. 

int main() {
	if (checkmpd()) {	//if mpd isn't running, start it.
		system("mpd > /dev/null 2>&1");
		printf(".");
		if (checkmpd()) {	//check again
			for (int c = 0; c <20; c++) {
			if (!checkmpd()) {
				break;
			}
			bide(500000);		//give mpd some time to launch.
			}
			if (checkmpd()) {	//check for mpd again, if failed to start, quit. 
			printf("\nCannot start mpd\n");
			return -1;
			}
		}
	}
	system("mpc -q update >/dev/null 2>&1");	//update track list.
	(dats < 1 || dats > 10) ? dats=10:0;	//if dats is greater than nine, set it to nine. 
	dats--;			//decrement the dats variable for use with getinfo()
	const int arz = 7;	//the amount of windows in the project, starting at zero.
	bool running = true;	//the state of the program
	float pos;		//the position within the track, supplied by proghandlr().
	unsigned int input;	//input received from wgetch
	int state;		//used for error catching.
	int pstate;		//stores if paused or not.
	progint = 0;
	int maxy, maxx, oldy, oldx;	//window size and old window size
	char *oldtrack = (char *)malloc(8);	//realloc later.
	MEVENT mevent;		//mouse event variable 
	WINDOW *windows[arz + 1];	//array of pointers to windows.
	
	initscr();		//initialise curses.
	start_color();
	init_pair(9, backgroundc, backgroundc);	//set the background of stdscr
	bkgd(COLOR_PAIR(9));
	curs_set(0);	//make cursor invisible.
	cbreak();
	noecho();
	halfdelay(gfresh);	//delay if getch is not answered.
	for (int count = 0; count <= arz; ++count) {
		windows[count] = newwin(1, 1, 0, 0);	//they all small.
		keypad(windows[count], TRUE);	//enable keypad for all windows
	}
	mousemask(BUTTON1_CLICKED | BUTTON3_CLICKED, NULL);		//enable mouse input detection.
	//The 222 horizontal mouse limit is fundamental to traditional terminal infrastructure.
	
while (1) {	//If you need to redraw Everything, loop here.	

	getmaxyx(stdscr, oldy, oldx);
	for (int count = 0; count <= arz; ++count) {
		windows[count] = minit(windows[count], count, false, false);	//initialize windows.
	}
	pos = proghandlr(windows[4], maxx);
	doupdate();			//keep this here, because it gives the program the appearance of loading quicker.
	char *oget = mgetInfo(0, oldx);
	oldtrack = realloc(oldtrack, strlen(oget)); //allocates x amount of memory according to requirements.
	strncpy(oldtrack, oget, strlen(oget));	
	free(oget);
	while (running) {	//main interaction loop, iterates automatically while waiting for input.
		getmaxyx(stdscr, maxy, maxx);
		if (maxy != oldy || maxx != oldx) {//if a difference in screensize is detected, erase everything and redraw
			erase();	//prevents screen artifacts.
			wnoutrefresh(stdscr);
			for (int count = 0; count <= arz; ++count) {	//erase and redraw everything.
				werase(windows[count]);
				windows[count] = minit(windows[count], count, false, false);
			}
		}
		pstate = misPlaying();
		if (oldp != pstate) {	//record the existing pause/play state.
			oldp = pstate;
			minit(windows[3], 3, false, pstate);
		}
		else if (pstate < 0) {	//if mpd is busted, quit program.
			goto quit;
		}
		doupdate();
		oldy = maxy;
		oldx = maxx;
		pos = proghandlr(windows[4], maxx);	//mark progress in the bar.
		char *ptrack = mgetInfo(0, maxx);	//run mgetInfo
		if (ptrack != oldtrack) {	//check to see if we've changed song.
			minit(windows[0], 0, false, true); //refresh info.
			doupdate();
			oldtrack = realloc(oldtrack, strlen(ptrack)+1);	//dynamically allocate memory according to song. 
			strcpy(oldtrack, ptrack);
		}
		free(ptrack);
	
		input = wgetch(windows[0]);	//assign first input received to integer
		(!(input > 47 && input < 58)) ? flushinp():0;	//flush the rest, unless input is a number.

		if (input == KEY_MOUSE) {	//handles mouse inputs 
			getmouse(&mevent);
			for (int count = 0; count <= arz; ++count) {	//check every window for interactions.
				if (wenclose(windows[count], mevent.y, mevent.x)) {	//test to see if the mouse was clicked within a window.
					state = mhandlr(windows[count], count, mevent);
					if (state == -1) {
						goto quit;
					}
					else if (count == 1 || count == 2) {
						minit(windows[3], 3, false, false);
					}
					else if (count == 5) {	
						minit(windows[0], 0, false, true);	//refresh info
					}
					else if (count == 7) {	//redraw the main interface if menu was used.
						running = false;
						continue;
					}
					break;
				}
			}
		}
		if (input > 47 && input < 58) {		//if input is a number...
			if (progint > 0) {
				progint *= 10;		//if previous number, concatenate the integer.
				progint += (input - 48);
			}
			else {
				progint=input - 48;
			}
			if (progint > 4294967294) {	//you don't have this many songs. 
				progint=0;
			}
			continue;
		}
		else if (input == 73 | input == 105) {	//I and i
			state = mhandlr(windows[0], 0, mevent);	
			if (state == -1) {
				goto quit;
			}
		}	
		else if (input == 263) {	//backspace 
			state = mhandlr(windows[1], 1, mevent);
			minit(windows[3], 3, false, false);
			if (state == -1) {
				goto quit;
			}
		}	
		else if (input == 10) {	//enter
			progint=0;
			state = mhandlr(windows[2], 2, mevent);
			minit(windows[3], 3, false, false);
			if (state == -1) {
				goto quit;
			}
		}	
		else if ((input == 103 | input == 71) && progint > 0) {	//G
			state = mhandlr(windows[2], 2, mevent);
			minit(windows[3], 3, false, false);
			if (state == -1) {
				goto quit;
			}
		}
		else if (input == 32 | input == 112 | input == 80) {	//space and p and P
			state = mhandlr(windows[3], 3, mevent);
			if (state == -1) {
				goto quit;
			}
		}	
		else if (input == 115 | input == 83) {		//s and S
			state = mhandlr(windows[5], 5, mevent);
			minit(windows[0], 0, false, true);	//refresh info	
			if (state == -1) {
				goto quit;
			}
		}	
		else if (input == 113 | input == 81 | input == 27) {	//Q, q, and ESC
			state = mhandlr(windows[6], 6, mevent);
			if (state == -1) {
				goto quit;
			}
		}	
		else if (input == 97 | input == 65) {		//a and A
			state = mhandlr(windows[7], 7, mevent);
			if (state == -1) {
				goto quit;
			}
			progint = 0;	
			break;	//forces everything to be redrawn.	
		}	
		else if (input == 101 | input == 69) {	//E and e
			state = mhandlr(windows[5], 8, mevent);
		}
		else if (input == 114 | input == 82) {	//R and r
			state = mhandlr(windows[5], 9, mevent);
		}
		else if (input == 108 | input == 76) {//L
			system("mpc -q seek +10 >/dev/null 2>&1");
		}
		else if (input == KEY_RIGHT) {
			system("mpc -q seek +5 >/dev/null 2>&1");
		}
		else if (input == 104 | input == 72) { //H
			system("mpc -q seek -10 >/dev/null 2>&1");
		}	
		else if (input == KEY_LEFT) { 
			system("mpc -q seek -5 >/dev/null 2>&1");
		}	
		else if (input == 75 | input == 107) {//k
			system("mpc -q seek -60 >/dev/null 2>&1");
		}
		else if (input == KEY_UP) {
			system("mpc -q seek +30 >/dev/null 2>&1");
		}
		else if (input == 106 | input == 74) { //j
			system("mpc -q seek +60 >/dev/null 2>&1");
		}	
		else if (input == KEY_DOWN) {
			system("mpc -q seek -30 >/dev/null 2>&1");
		}
		progint = 0;
	}
	running = true;
}
quit:
	endwin();
	free(oldtrack);
	return 0;
}
//function handles mouse and keyboard events 
int mhandlr(WINDOW *mwin, int wnum, MEVENT mevent) {
	if (gflash > 0) {	//if gflash is zero, do not flash
	minit(mwin, wnum, true, false);	//boldens the window.	
	doupdate();
	bide(gflash);	
	}
	minit(mwin, wnum, false, false);	
	doupdate();
	if (wnum == 0) {	//info box handler
		minit(mwin, 0, false, true);
	}
	
	else if (wnum == 1) {	//skip back handler
		mprev();
	}
	
	else if (wnum == 2) {	//skip next handler
		if (progint > 0) {	//if number modifier...
			mskip(progint); //skip to track number
		}
		else {	
			mnext();	//next track
		}
	}
	else if (wnum == 3) {
		mpause();
		if (oldp == 0) {	//compare to see if mpc returns playing or paused.
			minit(mwin, 3, false, false);
		}
		else {
			minit(mwin, 3, false, true);
		}
	}
	else if (wnum == 4) { //section handles seeking via mouse.
		int maxx, begx;//TODO: Optimize this section once you have a mouse.	
		maxx = getmaxx(mwin);
		begx = getbegx(mwin);
		float pos = mevent.x - begx;	//pos represents mouse x coordinate relative to the window.
		pos = pos / maxx;		//get a decimal value.
		int drop = pos * 100;		//get a real value	
		mseek(drop);
	
	}
	else if (wnum == 5) {	//shuffle mode
		mshuffle();
		minit(mwin, 5, false, true);
	}
	else if (wnum == 6) {	//quit the program
		return -1;
	}

	else if (wnum == 7) {	//Album selection.
		char *path = (char *)malloc(strlen(confdir)+8);	 //allocates memory according to pathsize to tmpdir.
		char *comm = (char *)malloc(strlen(confdir)+32); //above holds path, this holds command.
		strcpy(comm, "mpc lsplaylists > ");	
		strcpy(path, confdir);	//copy the user generated value into path
		strcat(path, "/m3lst");
		strcat(comm, path);
		system(comm);	//write list of playlists to tmp file
		int maxbuf = maxlength(path)+2;	
		char *que = (char *)malloc(maxbuf);	//return from menu.
		if (alphs(path, maxbuf)) { //check if file exists, if yes, sort file alphabetically.
			free(comm);
			fprintf(stderr, "Error: could not create file in %s\n", path);
			free(path);
			return -1;
		}
		free(comm);
		switch (menu(path, maxbuf, que)) {
			case -1:break;
			case 0: mque(que);break;
			case 1: aque(que);break;
		}
		remove(path);	//delete the tmpfile	
		free(que);
		free(path);
		
		erase();	//don't delete this
		refresh();	//otherwise menu artifacts can remain on screen.
	}
	else if (wnum == 8) {	//handles looping 
		echomgr(0);
		minit(mwin, 5, false, true);	
	}			
	else if (wnum == 9) {	//handles repeat	
		if (!repmgr(3) || !echomgr(3)) {		//if turning repeat on... 
			repmgr(1);		//turn on
			if (!echomgr(3)) {	//if loop is not set..
				echomgr(1);	//Set loop on
				cRep = true;	//Remember that we set loop on here.
			}
		}
		else {				//if turning repeat off...
			repmgr(2);		//turn off
			if (cRep == true) {	//If we turned on looping just for repeating...
				echomgr(2);	//turn off looping
			}
			cRep = false;		//return responsibility for looping.
		}	
		//repmgr();
		minit(mwin, 5, false, true);	
	}			
	doupdate();		
	return 0;
}

//Function retrieves mpd status and displays it.
int getInfo(WINDOW *info, int maxx) {	//Not Bad, would be better if it didn't use so much memory.
	char *intel[dats + 1];	//array of pointers
	for (int c = 0; c <= dats; c++) {	//collect info from script.
		intel[c] = mgetInfo(c, maxx);
		intel[c][strcspn(intel[c], "\n")] = 0;	//seek and destroy remaining newlines.
	}
	if (dats >= 4) {
		if (atoi(intel[3]) == atoi(intel[4])) {
			strcpy(intel[2], " ");	//if at last song in list, don't show next track.
		}
		if (atoi(intel[3]) == 0) {	//If iterates past end of playlist...
			strcpy(intel[0], " ");	//show no current track
			strcpy(intel[2], " ");	//show no queued track.
		}
	}
	for (int c = 0; c <= dats; c++) {	//print and free.
		mvwprintw(info, c + 1, 1, "%s", intel[c]);
		free(intel[c]); 
	}
	return 0;	
}

//function takes the progress bar and progresses it.
float proghandlr(WINDOW *pbar, int maxx) {
	werase(pbar);
	init_pair(5, progBarc, backgroundc);
	attr_t barcol = A_NORMAL | COLOR_PAIR(5);
	wattr_on(pbar, barcol, NULL); 
	float deci = mctime(); //get an integer that represents the percentage of song played	
	deci *= 0.01;	
	for (int count = 1; count <= deci * maxx; ++count) { //draws the resulting fractional value in the progress bar.
		mvwaddch(pbar, 1, count, ACS_BLOCK);//iterate across the window, placing a block until we reach the number
	}
	box(pbar, ACS_VLINE, ACS_HLINE);
	wnoutrefresh(pbar);
	return deci;
}
//Draws or redraws a window, applies a given colour scheme
WINDOW *minit(WINDOW *iterwin, int winret, bool isbold, bool flag) {
	
	werase(iterwin);
	int maxy, maxx;
	int cy = 0, cx = 0, sy =0, sx =0;		//transitory values, used temporarily to hold window dimensions.
	attr_t colourSet;	//holds the colours.
	switch (winret) {	
		case 0:	init_pair(1, infoWinc, backgroundc); break;
		case 1:	init_pair(2, prevWinc, backgroundc);break;
		case 2: init_pair(3, nextWinc, backgroundc);break;	
		case 3: init_pair(4, pauseWinc, backgroundc);break;		
		case 4: init_pair(5, progBarc, backgroundc);break;
		case 5: init_pair(6, shuffleWinc, backgroundc);break;
		case 6: init_pair(7, quitWinc, backgroundc);break;
		case 7: init_pair(8, albumWinc, backgroundc);break;
	}
	if (isbold) {
		colourSet = A_STANDOUT | COLOR_PAIR(winret+1);
	}
	else {
		colourSet = A_NORMAL | COLOR_PAIR(winret+1);
	}
	wbkgd(iterwin, backgroundc);	//set window background colour.	
	getmaxyx(stdscr, maxy, maxx);
	
	//Top Info Window, flag determines if full window redraw, or just getinfo().
	if (winret == 0) {
	wattr_on(iterwin, colourSet, NULL);	
	if (!flag) {
	sy = maxy / 2;	//y dimension
	cx = 0; 	//starting x coordinate
	sx = maxx;	//x dimension
	wresize(iterwin, sy, sx);	
	}
	(!isbold) ? getInfo(iterwin, maxx):0;	//there's no point fetching info if you're just flashing bold.
	}

	else if (winret == 1) { //Skip to previous song window
	cy = maxy / 2;
	sy = maxy / 4;
	cx = 0;
	sx = maxx / 3;
	wresize(iterwin, sy, sx);	
	mvwin(iterwin, cy, cx);
	wattr_on(iterwin, colourSet, NULL);
	mvwprintw(iterwin, sy / 2, sx / 2 - 3, "|<<");
	}

	else if (winret == 2) { //Skip to next song window
	cy = maxy / 2;
	sy = maxy / 4;
	cx = maxx / 3 * 2;
	sx = maxx / 3;
	while (cx + sx < maxx) {//corrects inaccuracies caused by integer division 
		sx++;
	}
	wresize(iterwin, sy, sx);	
	mvwin(iterwin, cy, cx);	
	wattr_on(iterwin, colourSet, NULL);	
	mvwprintw(iterwin, sy / 2, sx / 2 - 3, ">>|"); 
	}
	
	//Pause or play window
	else if (winret == 3) {
	cy = maxy / 2;
	sy = maxy / 4;
	cx = maxx / 3;
	sx = maxx / 3;
	wresize(iterwin, sy, sx);
	mvwin(iterwin, cy, cx);
	wattr_on(iterwin, colourSet, NULL);
	(!isbold) ? flag=oldp:0;	//set flag according to last known value.
	if (!flag) {	//if playing:
		mvwaddch(iterwin, sy / 2 - 1, sx / 2 - 2, ACS_BLOCK);		
		mvwaddch(iterwin, sy / 2, sx / 2 - 2, ACS_BLOCK);		
		mvwaddch(iterwin, sy / 2 - 1, sx / 2 + 1, ACS_BLOCK);		
		mvwaddch(iterwin, sy / 2, sx / 2 + 1, ACS_BLOCK);		
	}
	else {	//if paused:
		mvwaddch(iterwin, sy / 2 - 1, sx / 2 - 1, ACS_TTEE);	
		mvwaddch(iterwin, sy / 2 - 1, sx / 2, ACS_HLINE);
		mvwaddch(iterwin, sy / 2 - 1, sx / 2 + 1, ACS_TTEE);
		mvwaddch(iterwin, sy / 2, sx / 2 - 1, ACS_VLINE);
		mvwaddch(iterwin, sy / 2, sx / 2 + 1, ACS_VLINE);
	}
	}
	else if (winret == 4) {  //Progress window
	sy = maxy / 20;
	sy=1;	//the conditional couldn't assign on a fail state for some reason, which is why this is here.
	(sy < 3) ? sy=3:0;	//Always require a certain size for the progress bar.
	cy = maxy / 2 + maxy / 4;
	(cy < 5) ? cy=5:0;
	sx = maxx;
	cx = 0;
	wresize(iterwin, sy, sx);	
	mvwin(iterwin, cy, cx);
	wattr_on(iterwin, colourSet, NULL);	
	}
	
	else if (winret == 5) {  //Shuffle window
	if (maxy / 20 < 3)	
		cy = 3 + maxy / 2 + maxy / 4;
	else 
		cy = maxy / 20 + maxy / 2 + maxy / 4;
	
	sy = maxy - cy; ;
	cx = maxx / 3;
	sx = maxx / 3;
	if (sx < 9) {			//minimum width for shuffler.
		sx = 10;
	}
	wresize(iterwin, sy, sx);
	mvwin(iterwin, cy, cx);
	wattr_on(iterwin, colourSet, NULL);	
	mvwprintw(iterwin, sy / 2, (sx / 2) - 4, "<--Z-->");
	}

	else if (winret == 6) { //The quit window
	if (maxy / 20 < 3)	
		cy = 3 + maxy / 2 + maxy / 4; 
	else 
		cy = maxy / 20 + maxy / 2 + maxy / 4;
	sy = maxy - cy;
	cx = 0;
	sx = maxx / 6;
	wresize(iterwin, sy, sx);	
	mvwin(iterwin, cy, cx);
	wattr_on(iterwin, colourSet, NULL);
	mvwprintw(iterwin, sy / 2, sx / 2, "X");			
	}
	
	else if (winret == 7) {  //Album selection window
	if (maxy / 20 < 3)	
		cy = 3 + maxy / 2 + maxy / 4; 
	else 
		cy = maxy / 20 + maxy / 2 + maxy / 4;
	sy = maxy - cy;
	cx = (maxx / 3 * 2) + maxx / 6;
	sx = maxx / 6;
	while ((cx + sx) > maxx) {//prevent window from leaving the screen
		--sx;
	}
	while (cx + sx < maxx) {//corrects inaccuracies caused by integer division 
		sx++;
	}
	wresize(iterwin, sy, sx);	
	mvwin(iterwin, cy, cx);
	wattr_on(iterwin, colourSet, NULL);
	mvwprintw(iterwin, sy / 2, sx / 2 - 3, "Albums");
	}


	box(iterwin, ACS_VLINE, ACS_HLINE);
	wnoutrefresh(iterwin); 
	wattr_off(iterwin, colourSet, NULL);	//causes screen tearing if omitted.
	return iterwin;		//returns the window
}

void bide(clock_t moment) {//iterate until system clock equals the start clock plus moment
	clock_t start = clock();
	for (clock_t current = 0; current < start + moment; current = clock()); 
	return; 
}

int checkmpd() {//Checks if mpd is running.
	if (misPlaying() > -1) {
		return 0;
	}
	else {
		return 1;
	}
}
int maxlength(char *path) {	//Given a path to a file, determine the longest line in the file.
	int longest = 0, current = 0;
	int ch;		//holds ascii character.
	FILE *tc = fopen(path, "r");
	if (tc == NULL) {
		return -1;
	}
	if (tc) {	//fails if NULL.

	while ((ch = fgetc(tc)) != EOF) {	//while not at end of file
		if (ch == '\n') {		//if at end of line...
			if (current > longest) {	//if the character count is greater than longest recorderd...
				longest = current;	//set longest to current
			}
			current = 0;		//reset current.
		}
		else {
			current++;		//if not at end of line, continue incrementing.
		}
	}
	(current > longest) ? longest=current:0;	//once finished, one final check.	
	}
	fclose(tc);
	return longest;		//return the longest recorded line.
}
