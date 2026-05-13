#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>

void usage_print(int argc, char** argv) {
	(void)argc;
	(void)argv;
	printf("-----Usage-----\n");
	printf("jarvis [project|build|run|task]\n");
	printf("---------------\n");
	return;
}

int main(int argc, char** argv) {
	if(argc < 2) {
		usage_print(argc, argv);
		return 1;
	}

	unsigned char current_arg = 1;
	
	if(argc > current_arg && strcmp(argv[current_arg], "project") == 0) {
		printf("-----New Project-----\n");
		printf("Project name?\n");
		char project_name[16];
		scanf("%15s", project_name);
		printf("\nCreating project %s\n", project_name);
		
		char project_path[256];
		char src_path[256];
		char build_path[256];
		char test_path[256];
		char main_path[256];
		char jarvisfile_path[256];

		snprintf(project_path, sizeof(project_path), "/home/obed/projects/c/%s", project_name);
		snprintf(src_path, sizeof(src_path), "/home/obed/projects/c/%s/src", project_name);
		snprintf(build_path, sizeof(build_path), "/home/obed/projects/c/%s/build", project_name);
		snprintf(test_path, sizeof(test_path), "/home/obed/projects/c/%s/test", project_name);
		snprintf(main_path, sizeof(main_path), "/home/obed/projects/c/%s/src/main.c", project_name);
		snprintf(jarvisfile_path, sizeof(jarvisfile_path), "/home/obed/projects/c/%s/jarvisfile", project_name);

		// Initialize folder
		if(mkdir(project_path, 0774) != 0) {
			perror("mkdir failed!\n");
			return 1;
		}
		if(mkdir(src_path, 0774) != 0) {
			perror("mkdir src failed!\n");
			return 1;
		}
		if(mkdir(build_path, 0774) != 0) {
			perror("mkdir build failed!\n");
			return 1;
		}
		if(mkdir(test_path, 0774) != 0) {
			perror("mkdir test failed!\n");
			return 1;
		}

		// Initialize startup files
		FILE* main_fptr = fopen(main_path, "w");
		if(!main_fptr) {
			perror("Creating startup main.c file failed!\n");
			return 1;
		}
		fprintf(main_fptr, "#include <stdio.h>\n");
		fprintf(main_fptr, "\n\n");
		fprintf(main_fptr, "int main(int argc, char** argv) {\n");
		fprintf(main_fptr, "\t(void)argc;\n");
		fprintf(main_fptr, "\t(void)argv;\n");
		fprintf(main_fptr, "\t\n");
		fprintf(main_fptr, "\tprintf(\"Hello, world!\\n\");\n");
		fprintf(main_fptr, "\t\n");
		fprintf(main_fptr, "\treturn 0;\n");
		fprintf(main_fptr, "}");
		fclose(main_fptr);

		FILE* jarvisfile_fptr = fopen(jarvisfile_path, "w");
		if(!jarvisfile_fptr) {
			perror("Creating jarvisfile failed!\n");
			return 1;
		}
		fprintf(jarvisfile_fptr, "task build:\n");
		fprintf(jarvisfile_fptr, "gcc -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -g -o ./build/%s src/*.c\n", project_name);
		fprintf(jarvisfile_fptr, "\n");
		fprintf(jarvisfile_fptr, "task run:\n");
		fprintf(jarvisfile_fptr, "./build/%s\n", project_name);
		fclose(jarvisfile_fptr);

		printf("---------------------\n");
		current_arg ++;
	}

	if(argc >= current_arg) {
		if(strcmp(argv[current_arg], "task") == 0) {
			current_arg ++;
		}
		else if(argc > current_arg + 1 && strcmp(argv[current_arg], "nav") == 0) {
			current_arg ++;
			char nav_path[256];
			snprintf(nav_path, sizeof(nav_path), "/home/obed/projects/c/%s", argv[current_arg]);

			if(chdir(nav_path) != 0 ) {
				perror("Trying to navigate to a directory that does not exist");
			}
			return 0;
		}
	}
	else {
		return 0;
	}

	while(argc > current_arg) {

		FILE* jarvisfile_fptr = fopen("jarvisfile", "r");
		if(!jarvisfile_fptr) {
			perror("Error opening jarvisfile!\n");
			return 1;
		}

		char line[4096];
		bool found_task = false;
		char* task_name;

		while(fgets(line, sizeof(line), jarvisfile_fptr)) {
			line[strcspn(line, "\n")] = 0;
			if(strncmp(line, "task ", 5) == 0 && line[strlen(line)-1] == ':') {
				task_name = line + 5;
				char* colon = strchr(task_name, ':');
				if(colon) {
					*colon = 0;
				}
				if(strcmp(task_name, argv[current_arg]) == 0) {
					found_task = true;
					continue;
				}
			}

			if(found_task) {
				if(strlen(line) == 0) {
					continue;
				}

				printf("-----Task-----\n");
				printf("%s\n", line);
				int ret = system(line);
				
				if(ret == -1) {
					perror("System something something\n");
					printf("\nTask failed!\n");
				}
				else {
					if(WIFEXITED(ret)) {
						int exit_code = WEXITSTATUS(ret);
						if(exit_code == 0) {
							printf("\nTask successful!\n");
						}
						else {
							printf("\nTask failed!\n");
						}
					}
				}
				printf("--------------\n");
				break;
			}
		}

		if(!found_task) {
			printf("Couldn't find task '%s'!\n", argv[current_arg]);
		}

		fclose(jarvisfile_fptr);
		current_arg ++;
	}

	return 0;
}
