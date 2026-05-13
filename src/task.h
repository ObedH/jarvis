#ifndef TASK_H
#define TASK_H

typedef enum {
	TASK_NEW_PROJECT,
	TASK_BUILD,
	TASK_RUN
} TaskType;
typedef struct {
	TaskType task_type;
	union {
		struct {
			char* name;
		} new_project;
		struct {
			bool is_release;
			Architecture arch;
		} build;
	}
} Task;
#endif
