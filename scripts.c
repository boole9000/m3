#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "scripts.h"

//These are the scripts used to interface with mpc.

//function returns 0 if playing, 1 if paused, 2 if stopped, -1 if output is not recognized, and -2 if the call fails. 
int misPlaying() {
	char pl[32];	//this is fine, because the return from mpc cannot exceed this value. 
	FILE *mpc;
	int statret = -2; //statret is what's returned.
	mpc = popen("mpc status %state%", "r");	//run command return output to file stream
	if (!mpc) {
		printf("mpc status isn't working :(\n");
		pclose(mpc);
		return statret;	//if mpc broke, return -2
	}
	fgets(pl, 31, mpc);			//transfer string from file.	
	pclose (mpc);
	if (strcmp(pl, "playing\n") == 0) {
		statret = 0;	
	}
	else if (strcmp(pl, "paused\n") == 0) {
		statret = 1;	
	}
	else if (strcmp(pl, "stopped\n") == 0) {
		statret = 2;	
	}
	else {	//if the above values aren't returned, mpd must not be running.
		statret = -1;	
	}
	return statret;
}
int mctime() {	//returns an integer that represents a percentage value. 
	char pl[11];	//good, don't replace with heap.
	FILE *mpc;
		mpc = popen("mpc status %percenttime%", "r");	//run command return output to file stream
		fgets(pl, 10, mpc);			//transfer string from file.	
		pclose (mpc);
		pl[strlen(pl) - 2] = '\0'; //cut the percent	
		int rt = atoi(pl);
		return rt;
}	
char *mgetInfo(int sel, int maxx) {	//Returns a character string, memory must be freed.
	int maxbuf = maxx + 2;	//Since we're only displaying characters, we only need to match screen width.
	char *pl = (char *)malloc(maxbuf+32);	//32 for extra characters sometimes added.
	char tmp[32];
	pl[0] = '\0';	//silly superstition
	FILE *mpc;
	switch (sel) {		//it's beautiful.
	case 0: mpc = popen("mpc current", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strlen(pl)] = '\0'; break; 
	case 1:	mpc = popen("mpc status %totaltime%", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strlen(pl)] = '\0'; break;
	case 2: mpc = popen("mpc queued", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strlen(pl)] = '\0'; break;	
	case 3: mpc = popen("mpc status %songpos%", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strlen(pl)] = '\0'; break; 
	case 4: mpc = popen("mpc status %length%", "r");fgets(pl,maxbuf,mpc);pclose(mpc);pl[strlen(pl)] = '\0'; break;	
	//case 5: mpc = popen("mpc status %single%", "r");/*strcat(pl += 8, "Repeat: ");*/fgets(pl, 16,mpc);pclose(mpc);pl[strlen(pl)]='\0';(strcmp(pl, "on\n") == 0) ? strcpy(pl, "Repeat: on"):strcpy(pl, "Repeat: off");break;
	case 5: mpc = popen("mpc status %repeat%", "r");/*strcat(pl += 6, "Loop: ");*/fgets(pl, 16, mpc);pclose(mpc);pl[strlen(pl)]='\0';(strcmp(pl, "on\n") == 0) ? strcpy(pl, "Loop: on"):strcpy(pl, "Loop: off");break;	
	case 6: mpc = popen("mpc status %kbitrate%", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strcspn(pl, "\n")]=0;strcat(pl, " kb/s");break; 
	case 7: mpc = popen("mpc status %samplerate%", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strcspn(pl, "\n")]=0;(!(strcmp(pl, "%samplerate%"))) ? strcpy(pl, " "):strcat(pl, " hz");break;//ALL ONE LINE BABY!
	case 8: mpc = popen("mpc version", "r");fgets(pl, maxbuf, mpc);pclose(mpc);pl[strlen(pl)] = '\0'; break;
	case 9: strcpy(pl, "m3 version: 1.0.0"); break; 
	}
	return pl;	
}
void mnext() {
	system("mpc -q next >/dev/null 2>&1");
	return;	
}
void mprev() {
	system("mpc -q prev >/dev/null 2>&1");
	return;	
}
void mpause() {
	system("mpc -q toggle >/dev/null 2>&1");
	return;	
}
void mque(char *plst) {	//TIGHT
	char *pl = (char *)malloc(strlen(plst)+32);	//Plus 32 because of command text.
	pl[0] = '\0';	//You never know.
	system("mpc -q clear >/dev/null 2>&1");
	strcat(pl, "mpc -q load ");
	strncat(pl, plst, strlen(plst));	//attach the playlist to the string (strlen redundant?)
	strcat(pl, " >/dev/null 2>&1");
	system(pl);		//run the command
	free(pl);
	system("mpc -q play >/dev/null 2>&1");
	return;	
}
void aque(char *plst) {	//For adding tracks to queue
	char *pl = (char *)malloc(strlen(plst)+32);	//Plus 32 because of command text.
	pl[0] = '\0';
	strcat(pl, "mpc -q load ");
	strncat(pl, plst, strlen(plst));	//attach the playlist to the string (strlen redundant?)
	strcat(pl, " >/dev/null 2>&1");
	system(pl);		//run the command
	free(pl);
	system("mpc -q play >/dev/null 2>&1");
	return;	
}
void mseek(unsigned int pos) {	//seeks a given percentage value in the song.
	char cmd[32] = "mpc -q seek ";
	char num[32];
	sprintf(num, "%d", pos);	
	strcat(cmd, num);
	strcat(cmd, "\%");			//append percent symbol
	strcat(cmd, " >/dev/null 2>&1");	//silence output
	system(cmd);
	return;
}
void mskip(unsigned int progint) {	//skips to selected track.
	char cmd[64];
	snprintf(cmd, 63, "mpc play %d >/dev/null 2>&1",  progint);
	system(cmd);
	return;	
}
void mshuffle() {	//shuffle!
	system("mpc -q shuffle >/dev/null 2>&1");
	return;
}
int echomgr(int mode){//handles echo toggling and status, mode=0 if checking status, 1 if turning on, 2 if turning off 
	//system("mpc -q repeat >/dev/null 2>&1");	
	//return 0;	
	if (mode == 1) {	//if mode is set to toggle, turn on 
		system("mpc -q repeat on >/dev/null 2>&1");
		return 0;		
	}
	else if (mode == 2) {	//if mode is set to toggle, turn off 
		system("mpc -q repeat off >/dev/null 2>&1");
		return 0;		
	}
	else if (!mode) {	//toggle loop
		system("mpc -q repeat >/dev/null 2>&1");
		return 0;
	}
	
	else if (mode == 3) {	//if mode is set to read state, return state. 1 for on, 0 for off.
	FILE *mpc;
	char stat[5];
	mpc = popen("mpc status %repeat%", "r");
	if (!mpc) {
		fprintf(stderr, "Cannot run: mpc status %repeat%");
		pclose(mpc);
		return -1;	
	}
	fgets(stat, 5, mpc);
	pclose(mpc);
	if (strcmp(stat, "on\n") == 0) {
		return 1;
	}
	else {
		return 0;
	}
	}
}
int repmgr(int mode) {//user chooses to repeat the current track, mode determines if active or not, returns status.
			//3 if checking status 1 for on, 2 for off.
	if (mode == 1) {
		system("mpc single on >/dev/null 2>&1");	//toggle single mode on
		return 0;
	}
	else if (mode == 2) {
		system("mpc single off >/dev/null 2>&1");	//toggle single mode off
		return 0;
	}
	else if (!mode) {
		system("mpc single >/dev/null 2>&1");	//toggle single mode
		return 0;
	}
	//echomgr(1);
	/*if (mode == 1) {
		system("mpc single on >/dev/null 2>&1");	//activate single mode
	}
	if (mode == 2) {
		system("mpc single off >/dev/null 2>&1");	//activate single mode
	}*/
	else if (mode == 3) {
		FILE *mpc;
		char stat[5];
		mpc = popen("mpc status %single%", "r");
		if (!mpc) {
			fprintf(stderr, "Cannot run: mpc status %single%");
			pclose(mpc);
			return -1;
		}
		fgets(stat, 5, mpc);
		if (strcmp(stat, "on\n") == 0) {
			return 1;
		}
		else {
			return 0;
		}
	}
	
	//in current playlist USE MPC SINGLE?!
}
