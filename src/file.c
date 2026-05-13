#include "file.h"
#include <stdio.h>
#include <stdlib.h>

char* read_file(const char* path) {
	FILE* fptr = fopen(path, "rb");
	if(!fptr) {
		perror("Could not open file!");
		return NULL;
	}

	fseek(fptr, 0, SEEK_END);
	size_t length = ftell(fptr);
	fseek(fptr, 0, SEEK_SET);

	char* buffer = malloc(sizeof(char) * (length + 1));
	if(!buffer) {
		perror("Failed to mallocate memory for file contents!");
		fclose(fptr);
		return NULL;
	}

	size_t bytes_read = fread(buffer, sizeof(char), length, fptr);
	if(bytes_read != length) {
		perror("Failed to read file contents");
		free(buffer);
		fclose(fptr);
		return NULL;
	}

	fclose(fptr);
	buffer[length] = '\0';

	return buffer;
}


const char* fetch_jarvis_config_path() {
#ifdef _WIN32
#elif _WIN64
#elif __APPLE__
#else
	return "~/.config/jarvis/jarvis_config";
#endif
}
