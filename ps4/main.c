#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"bmp.h"
#include"transformations.h"

int main(){
FILE *pl = fopen("assets/dora.bmp","rb");
    if (pl == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    struct bmp_image* state = read_bmp(pl);
    fclose(pl);
    if (state == NULL) {
        fprintf(stderr, "Error reading input BMP file\n");
        return EXIT_FAILURE;
    }

    struct bmp_image* flip = flip_vertically(state);
    if (flip == NULL) {
        fprintf(stderr, "Error flipping image vertically\n");
        free_bmp_image(state);
        return EXIT_FAILURE;
    }

    FILE *vlad = fopen("assets/cj.bmp","wb");
    if (vlad == NULL) {
        perror("Error opening output file");
        free_bmp_image(state);
        free_bmp_image(flip);
        return EXIT_FAILURE;
    }

    write_bmp(vlad, flip);
    fclose(vlad);
    free_bmp_image(flip);
   
    struct bmp_image* flipped_vertical_image = rotate_right(state);
    free_bmp_image(flipped_vertical_image);
    struct bmp_image* rotated_right_image = flip_vertically(state);
    free_bmp_image(rotated_right_image);
    struct bmp_image* rotated_left_image = rotate_left(state);
    free_bmp_image(rotated_left_image);
    struct bmp_image* cropped_image = crop(state, 3, 4, 30, 51); 
    free_bmp_image(cropped_image);
    struct bmp_image* scaled_image = scale(state, 5.0f); 
    free_bmp_image(scaled_image);
    struct bmp_image* extracted_image = extract(state, "red"); 
    free_bmp_image(extracted_image);

    free_bmp_image(state);
    return 0;

}
