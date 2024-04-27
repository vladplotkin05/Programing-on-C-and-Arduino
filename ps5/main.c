#include <stdio.h>
#include <stdlib.h>
#include "item.h"


int main () {
struct item* key = create_item("ZLATY KLUC",
    "Zlaty kluc pravdepodobne od zlatej zamky. Su na nom viditelne vyryte pismena AB",
    MOVABLE | USABLE );
    key = destroy_item(key);
    return 0;
}