#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int alphs(char *fname, const int fbuf)
{
	FILE *fp;
	int i=0,size,j;
	char ch; 
	fp=fopen(fname,"r");
	if(fp==NULL)
	{ 
		printf("\n Cannot open the file \n");
		return -1;
	}
	int maxbuf = 42069;	//hehe
	char buf[maxbuf];
	int lines = 0;
	while (1) {
		int res = fread(buf, 1, maxbuf, fp);
		if (ferror(fp)) {
			return -1;	
		}
		for (int i = 0; i < res; i++) {
			if (buf[i] == '\n') {
				lines++;
			}
		}
		if (feof(fp)) {
			break;
		}	
	}
	fclose(fp);
struct tracklist 	//TODO: why is this a struct?
{
	char name[fbuf];	//TODO: move to heap 
 
}track[lines];

	struct tracklist temp;
	fp=fopen(fname,"r");
	while(ch!=EOF) {
		fscanf(fp, "%s", track[i].name); 
		ch=fgetc(fp); 
		i++;  
	} 
	size=i-1;
	for(i=1;i<size;++i)
		for(j=0;j<size-i;j++)
			if(strcmp(track[j+1].name,track[j].name)<0)
			{
				temp=track[j];
				track[j]=track[j+1];
				track[j+1]=temp;
			}
	fclose(fp);//TODO: Youre not allowed to edit a file that you're reading.
	fp=fopen(fname,"w");
	for(i=0;i<size;i++) {
		fprintf(fp, "%s\n", track[i].name);
	}
	fclose(fp);	
	return 0;
}
