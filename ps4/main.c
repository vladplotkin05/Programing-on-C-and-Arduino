#include <stdio.h>
#include "todo.c"
void print_task(struct task* task) {
        if(print_task == NULL) {
            printf("\n");
            return;
        }
        else {
            printf("%s\n", task->description);
            printf("due: %s is active: %d\n", task->task->due_date, task->active);
            printf("\n");
        }
}


int main() {
    printf("Todolist\n");
    struct task* task1("ist volit", "6.4.2024");
    struct task* task2("doconcit PS3", "6.4.2024");
    struct task* task3("zacat PS4", NULL);
    printf(NULL);
    printf(task1);
    printf(task2);
    printf(task3);
}