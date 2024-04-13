#include<stdio.h>
#include<stdlib.h>
#include "bmp.h"


struct bmp_image* read_bmp(FILE* stream) ;
bool write_bmp(FILE* stream, const struct bmp_image* image) ;
struct bmp_header* read_bmp_header(FILE* stream) ;
struct pixel* read_data(FILE* stream, const struct bmp_header* header) ;
void free_bmp_image(struct bmp_image* image) ;