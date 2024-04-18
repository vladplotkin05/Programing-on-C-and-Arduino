
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"bmp.h"
#include"transformations.h"

int main(){
    FILE *pl= fopen("assets/dora.bmp","rb");
    struct bmp_image* state = read_bmp(pl);
    fclose(pl));
    struct bmp_image* flip = flip_vertically(state);
   
    FILE *vlad= fopen("assets/iasdai.bmp","wb");
    write_bmp(vlad, flip);
    fclose(vlad);
    

    
    free_bmp_image(flipped_horizontal_image);
   
    struct bmp_image* flipped_vertical_image = rotate_right(original_image);
    free_bmp_image(flipped_vertical_image);
    struct bmp_image* rotated_right_image = flip_vertically(original_image);
    free_bmp_image(rotated_right_image);
    struct bmp_image* rotated_left_image = rotate_left(original_image);
    free_bmp_image(rotated_left_image);
    struct bmp_image* cropped_image = crop(original_image, 3, 4, 30, 51); 
    free_bmp_image(cropped_image);
    struct bmp_image* scaled_image = scale(original_image, 5.0f); 
    free_bmp_image(scaled_image);
    struct bmp_image* extracted_image = extract(original_image, "red"); 
    free_bmp_image(extracted_image);

    free_bmp_image(state);
    return 0;

}
