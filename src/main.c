#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <zlib.h>
#include <uthash.h>

#define APP_NAME "deduplikado"
#define PATH_BUFFER 4096
#define FILE_CHUNK 16384

typedef struct
{
	uLong checksum;
	long long file_size;
	UT_hash_handle hh;
} FileInfo;

int duplicate_files_count = 0;
FileInfo *file_infos = NULL;

void help()
{
	printf("usage: %s [path]\n", APP_NAME);
}


void add_file_info(uLong checksum, long long file_size)
{
	FileInfo *file_info;
	file_info = malloc(sizeof(FileInfo));
	file_info->checksum = checksum;
	file_info->file_size = file_size;
	HASH_ADD(hh, file_infos, checksum, sizeof(uLong), file_info);
}

void delete_file(char full_path[])
{
	printf("Deleting file: %s\n", full_path);
	if (remove(full_path) != EXIT_SUCCESS)
	{
		perror("remove");
	}
}

void delete_file_or_add_file_info(char full_path[], uLong checksum, long long file_size)
{
	FileInfo *found;
	HASH_FIND(hh, file_infos, &checksum, sizeof(uLong), found);

	if (found)
	{
		duplicate_files_count += 1; // increment counter
		// delete file
		delete_file(full_path);
		return;
	}
	// add to lookup data
	add_file_info(checksum, file_size);
}

void cleanup_file_infos()
{
	FileInfo *cur, *tmp;
	HASH_ITER(hh, file_infos, cur, tmp)
	{
		HASH_DEL(file_infos, cur);
		free(cur);
	}
}

uLong crc32_checksum(const char *filename)
{
	FILE *file_pointer = fopen(filename, "rb");
	if (!file_pointer)
	{
		// can't open file
		perror("fopen");
		return EXIT_SUCCESS;
	}

	uLong crc = crc32(0L, Z_NULL, 0);
	unsigned char file_buffer[FILE_CHUNK];
	size_t bytes_read;

	while ((bytes_read = fread(file_buffer, 1, FILE_CHUNK, file_pointer)) > 0)
	{
		// compute crc
		crc = crc32(crc, file_buffer, bytes_read);
	}

	fclose(file_pointer);
	return crc;
}

void scan_files(const char *path)
{
	DIR *dir = opendir(path);
	struct dirent *dir_entry;
	char full_path[PATH_BUFFER];
	struct stat file_stat;
	if (!dir)
	{
		// unable to open directory
		perror("opendir");
		return;
	}

	printf("Scanning: %s\n", path);
	
	while((dir_entry = readdir(dir)) != NULL)
	{
		if (strcmp(dir_entry->d_name, ".") == 0 || strcmp(dir_entry->d_name, "..") == 0)
			// ignore .. or .
			continue;

		// generate full path
		snprintf(full_path, sizeof(full_path), "%s/%s", path, dir_entry->d_name);

		if (stat(full_path, &file_stat) == -1)
		{
			perror("stat");
			continue;
		}

		if (S_ISDIR(file_stat.st_mode))
		{
			scan_files(full_path); //scan another directory
		}
		else if (S_ISREG(file_stat.st_mode))
		{
			// check crc32 checksum
			uLong checksum = crc32_checksum(full_path);
			if (checksum != EXIT_FAILURE)
			{
				// check if existing in our lookup data
				// delete if exists
				delete_file_or_add_file_info(full_path, checksum, (long long)file_stat.st_size);
			}
		}
	}

	closedir(dir);
}

int main(int argc, char *argv[])
{

	if (argc <= 1)
	{
		// show usage if no parameter
		help();
		return EXIT_FAILURE;
	}

	scan_files(argv[1]);

	printf("Duplicate file/s found: %d\n", duplicate_files_count);

	// cleanup lookup data
	cleanup_file_infos();
	return EXIT_SUCCESS;
}