#include"main.h"
int main(int argc,char **argv)
{
	int virtualmemory,pagesize,physicalmemory,i,address,pagenumber;
	int loadcounter = 0;
	int memoryaccess = 0;
	int pagefault = 0;
	int diskwrite = 0;	
	char line[100],operation;
	if(argc!=6)
	{
		printf("Usage: ./prog04 <VirtualMemory> <PageSize> <PhysicalMemory> <Input-file> <Debug mode>\n");
		return 1;
	}

	virtualmemory=1<<(atoi(argv[1]));
	pagesize=1<<(atoi(argv[2]));
	physicalmemory=atoi(argv[3]);
	printf("vm:%d ps:%d pm:%d\n",virtualmemory,pagesize,physicalmemory);

	Frame *frames = malloc(physicalmemory * sizeof(Frame));
	if(frames==NULL)
	{
		printf("Memory allocation failed\n");
		return 1;
	}
	for(i=0;i<physicalmemory;i++)
	{
		frames[i].pagenumber = -1;
		frames[i].refcount = 0;
		frames[i].dirty = 0;
		frames[i].valid = 0;
		frames[i].loadorder = 0;
	}
	FILE *fp = fopen(argv[4], "r");
	if(fp==NULL)
	{
		free(frames);
		printf("Unable to open file\n");
		return 1;
	}
	printf("// Simulation Starts\n");

	while(fgets(line, sizeof(line), fp)!=NULL)
	{
		int found=0;
		if (sscanf(line, "%d %c", &address, &operation) != 2)
			continue;
		memoryaccess++;
		pagenumber = address / pagesize;
	
		printf("Address = %d  Operation = %c pagenumber = %d\n", address, operation, pagenumber);


		for(i = 0; i < physicalmemory; i++)
		{
			if(frames[i].valid==1 &&
					frames[i].pagenumber==pagenumber)
			{
				found = 1;
				printf("Page Hit\n");

				if(frames[i].refcount < 10)
				{
					frames[i].refcount++;
				}

				if(operation == 'w')
				{
					frames[i].dirty = 1;
				}

				break;
			}
		}

		if(found == 0)
		{
			int emptyframe = 0;
			for(i = 0; i < physicalmemory; i++)
			{
				if(frames[i].valid == 0)
				{
					emptyframe = 1;
					printf("Page NULL replaced by Page %d\n",pagenumber);
					frames[i].pagenumber = pagenumber;
					frames[i].refcount = 3;
					frames[i].dirty = (operation == 'w') ? 1 : 0;
					frames[i].valid = 1;
					frames[i].loadorder = loadcounter;
					loadcounter++;
					break;
				}
			}
			if(emptyframe == 0)
			{
			pagefault++;
				int victim = -1;

				for(i = 0; i < physicalmemory; i++)
				{
					if(frames[i].valid == 1 && frames[i].refcount == 0)
					{
						if(victim == -1)
						{
							victim = i;
						}
						else if(frames[i].loadorder < frames[victim].loadorder)
						{
							victim = i;
						}
					}
				}
				while(victim == -1)
				{
					for(i=0;i<physicalmemory;i++)
					{
						if(frames[i].valid == 1 && frames[i].refcount > 0)
						{
							frames[i].refcount--;
						}
					}

					for(i=0;i<physicalmemory;i++)
					{
						if(frames[i].valid == 1 && frames[i].refcount == 0)
						{
							if(victim==-1 ||
									frames[i].loadorder<frames[victim].loadorder)
							{
								victim=i;
							}
						}
					}
				}

				if(victim != -1)
				{
					printf("Page %d replaced by Page %d\n",
							frames[victim].pagenumber,
							pagenumber);
					if(frames[victim].dirty == 1)
					{
						printf("Page %d was dirty\n",
								frames[victim].pagenumber);

						diskwrite++;
					}
					else
					{
						printf("Page %d was not dirty\n",
								frames[victim].pagenumber);
					}
					frames[victim].pagenumber = pagenumber;
					frames[victim].refcount = 3;
					frames[victim].dirty = (operation == 'w') ? 1 : 0;
					frames[victim].valid = 1;
					frames[victim].loadorder = loadcounter;
					loadcounter++;
				}

			}
		}
		if(memoryaccess % 4 == 0)
		{
			for(i=0;i<physicalmemory;i++)
			{
				if(frames[i].valid==1 &&
						frames[i].refcount>0)
				{
					frames[i].refcount--;
				}
			}
		}
		if(argv[5][0]=='d')
		{
			printf("\nFrame Table:\n");

			for(i = 0; i < physicalmemory; i++)
			{
				printf("Frame %d : Page=%d Ref=%d Dirty=%d Valid=%d Load=%d\n",
						i,
						frames[i].pagenumber,
						frames[i].refcount,
						frames[i].dirty,
						frames[i].valid,
						frames[i].loadorder);
			}
			printf("-------------------------------------\n");
		}
	}
	printf("// Simulation Ends\n");
	fclose(fp);
	printf("\n// Display Statistics\n");
	printf("Number of memory accesses = %d\n",memoryaccess);
	printf("Number of memory accesses that resulted in page faults = %d\n",pagefault);
	printf("Number of pages written to disk = %d\n",diskwrite);
	free(frames);
}
