#include "container.h"
#include <stddef.h>

struct container* create_container(struct container* first, enum container_type type, void* entry);


struct container* destroy_containers(struct container* first);
//     while (first != NULL){
//         return 0;
//     }
// }

void* get_from_container_by_name(struct container *first, const char *name);

struct container* remove_container(struct container *first, void *entry);
