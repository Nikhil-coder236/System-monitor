#include<stdio.h>				
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
int main()
{
	FILE *cpu=fopen("/proc/cpuinfo","r");
	FILE *ram=fopen("/proc/meminfo","r");
	char *c=malloc(122);
	char *r=malloc(800);
	if(c==NULL||cpu==NULL||ram==NULL||r==NULL)
	{
		printf("fopen or malloc failed\n");
		return 1;
	}
	fread(c,1,121,cpu);
	fread(r,1,800,ram);//83 for m3
	char* q=strstr(c,"model name");
	if(q==NULL)
	{
		printf("strstr failed sorry\n");
		return 2;
	}
	printf("Cpu Name: ");
	for(int i=11;i<54;i++)
	{
		if(q[i]=='s'&& q[i+1]=='t')
		{
			break;
		}
		else
		{	
			printf("%c",q[i]);
		}
	}
	printf("\n");
	int arr[]={0,0,0,0,0,0};//this will have m0-m4 till 
	int j=0;
	for(int i=0,N=135;i<N;i++)//add buffer and cache 185 char after that strstr sreclaimable 
	{
	    if(isdigit(r[i]))
	    {
	        arr[j]=arr[j]*10 + r[i] -48;
	    }
	    else
	    {
	        if(r[i]==' '&&r[i+1]=='k')
	        {
	            j++;
	        }
	    }
	}
	char* SR=strstr(r,"SReclaimable:");
	for(int i=0,S=strlen(SR);i<S;i++)
	{
		if(isdigit(SR[i]))
		{
			arr[j+1]=arr[j+1]*10 + SR[i] -48;
		}
		else
		{
			if(SR[i]==' '&& SR[i+1]=='k')
			{
				break;
			}
		}
	}
	//for(int i=0;i<3;i++)
	//{
	//	printf("m%i %i\n",i+1,arr[i]);
	//}
	float p=((arr[0]-arr[2])/(float)arr[0])*100;
	//float p=((arr[0]-arr[1]-arr[3]-arr[4]-arr[5])/(float)arr[0])*100;//used = MemTotal - MemFree - Cached - SReclaimable - Buffers
	//printf("Memory usage: %d kb/%dkb (%.2f %c)\n",arr[0]-arr[1]-arr[3]-arr[4]-arr[5],arr[0],p,'%');
	printf("Memory usage: %.2f GB/%.2f GB (%.2f %c)\n",(float)(arr[0]-arr[2])/(1024*1024),(float)arr[0]/(1024*1024),p,'%');
	free(c);
	free(r);
	fclose(cpu);
	fclose(ram);
	return 0;
}
