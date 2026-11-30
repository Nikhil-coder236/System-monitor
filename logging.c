#include<stdio.h>				
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
int main()
{
	FILE *log=fopen("/home/user1/TestBench/system_mon/log.md","r+");
	if(log==NULL)
	{
		return 0;
	}
	char* pro=malloc(100);
	for(int i=0;i<2;i++)
	{
		FILE *cpu=fopen("/proc/stat","r");
		if(cpu==NULL)
		{
			return 1;
		}
		fread(pro,1,49,cpu);
		fprintf(log,"%s\n",pro);
		fclose(cpu);

	}
	//fclose(log);
	fclose(log);
	free(pro);
	return 0;
}
