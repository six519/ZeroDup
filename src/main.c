#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define APP_NAME "deduplikado"

void help()
{
	printf("usage: %s [path]\n", APP_NAME);
}

void scan_files(const char *path)
{
	
}

int main(int argc, char *argv[])
{

	if (argc <= 1)
	{
		help();
		return EXIT_FAILURE;
	}

	scan_files(argv[1]);

	return EXIT_SUCCESS;
}