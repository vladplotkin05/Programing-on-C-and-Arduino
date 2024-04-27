#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "bmp.h"

// struct pixel **convert_data_to_strom(const struct bmp_image *image);
// struct pixel *convert_strom_to_data(struct pixel **strom, unsigned int height, unsigned int width);
// void free_strom(struct pixel **strom, uint32_t height);
struct pixel **convert_data_to_strom(const struct bmp_image *image) {
  struct pixel **arr =
      calloc(image->header->height, sizeof(struct pixel *));
  if (arr == NULL) {
    return NULL;
  }
  int count = 0;
  for (int i = 0; i < image->header->height; i++) {
    arr[i] = calloc(image->header->width, sizeof(struct pixel));
    if (arr[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(arr[j]);
      }
      free(arr);
      return NULL;
    }

    for (int j = 0; j < image->header->width; j++) {
      arr[i][j] = image->data[count];
      count++;
    }
  }

  return arr;
}

void free_strom(struct pixel **strom, unsigned int height) {
  for (int i = 0; i < height; i++) {
    if (strom[i] != NULL) {
      free(strom[i]);
      strom[i] = NULL;
    }
  }
  if (strom != NULL) {
    free(strom);
  }
}

struct pixel *convert_strom_to_data(struct pixel **strom, unsigned int height, unsigned int width) {
  struct pixel *arr =
      (struct pixel *)malloc(height * width * sizeof(struct pixel));
  if (arr == NULL) {
    return NULL;
  }

  int count = 0;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      arr[count] = strom[i][j];
      count++;
    }
  }

  return arr;
}
struct bmp_image *flip_horizontally(const struct bmp_image *image) {
    if (image == NULL || image->data == NULL || image->header == NULL) {
        return NULL;
    }

    struct bmp_image *flip = (struct bmp_image *)malloc(sizeof(struct bmp_image));
    if (flip == NULL) {
        return NULL;
    }

    flip->header = (struct bmp_header *)malloc(sizeof(struct bmp_header));
    memcpy(flip->header, image->header, sizeof(struct bmp_header));

    struct pixel **strom = convert_data_to_strom(image);
    if (strom == NULL) {
        free(flip->header);
        free(flip);
        return NULL;
    }

    for (unsigned int i = 0; i < image->header->height; i++) {
        for (unsigned int j = 0; j < image->header->width / 2; j++) {
            struct pixel temp = strom[i][j];
            strom[i][j] = strom[i][image->header->width - 1 - j];
            strom[i][image->header->width - 1 - j] = temp;
        }
    }

    flip->data = convert_strom_to_data(strom, image->header->height, image->header->width);

    free_strom(strom, image->header->height);

    return flip;
}

struct bmp_image *flip_vertically(const struct bmp_image *image) {
    if (image == NULL || image->data == NULL || image->header == NULL) {
        return NULL;
    }

    struct bmp_image *flip = (struct bmp_image *)malloc(sizeof(struct bmp_image));
    if (flip == NULL) {
        return NULL;
    }

    flip->header = (struct bmp_header *)malloc(sizeof(struct bmp_header));
    memcpy(flip->header, image->header, sizeof(struct bmp_header));

    struct pixel **strom = convert_data_to_strom(image);
    if (strom == NULL) {
        free(flip->header);
        free(flip);
        return NULL;
    }

    for (unsigned int i = 0; i < image->header->height / 2; i++) {
        for (unsigned int j = 0; j < image->header->width; j++) {
            struct pixel temp = strom[image->header->height - 1 - i][j];
            strom[image->header->height - 1 - i][j] = strom[i][j];
            strom[i][j] = temp;
        }
    }

    flip->data = convert_strom_to_data(strom, image->header->height, image->header->width);

    free_strom(strom, image->header->height);

    return flip;
}

struct bmp_image* rotate_right(const struct bmp_image* image) {
    if (image == NULL || image->data == NULL || image->header == NULL) {
        return NULL;
    }

    struct bmp_image* memory = (struct bmp_image*) malloc(sizeof(struct bmp_image));
    if (memory == NULL) {
      return NULL;
    }

    memory->header = (struct bmp_header *)malloc(sizeof(struct bmp_header));
    memcpy(memory->header, image->header, sizeof(struct bmp_header));
    memory->header->width = image->header->height;
    memory->header->height = image->header->width;

    unsigned int pad = (4 - (memory->header->width * sizeof(struct pixel)) % 4) % 4;
    memory->header->image_size = (memory->header->width * sizeof(struct pixel) + pad) * memory->header->height;
    memory->header->size = sizeof(struct bmp_header) + memory->header->image_size;
    struct pixel **strom = convert_data_to_strom(image);
    struct pixel **strom1 = calloc(image->header->width, sizeof(struct pixel *));
    for (int i = 0; i < image->header->width; i++) {
      strom1[i] = calloc(image->header->height, sizeof(struct pixel));
    }

   for (int i = 0; i < image->header->height; i++) {
        for (int j = 0; j < image->header->width; j++) {
              strom1[image->header->width - 1 - j][i] = strom[i][j];
        }
    }

    memory->data = convert_strom_to_data(strom1, memory->header->height, memory->header->width);

    free_strom(strom, image->header->height);
    free_strom(strom1, image->header->width);
    return memory;
}


struct bmp_image* rotate_left(const struct bmp_image* image) {
    if (image == NULL || image->data == NULL || image->header == NULL) {
        return NULL;
    }

    struct bmp_image* memory = (struct bmp_image*) malloc(sizeof(struct bmp_image));
    if (memory == NULL) {
      return NULL;
    }

    memory->header = (struct bmp_header *)malloc(sizeof(struct bmp_header));
    memcpy(memory->header, image->header, sizeof(struct bmp_header));
    memory->header->width = image->header->height;
    memory->header->height = image->header->width;

     unsigned int pad = (4 - (memory->header->width * sizeof(struct pixel)) % 4) % 4;
    memory->header->image_size = memory->header->height * (memory->header->width * sizeof(struct pixel) + pad);
    memory->header->size = sizeof(struct bmp_header) + memory->header->image_size;
    struct pixel **strom = convert_data_to_strom(image);
    struct pixel **strom1 = calloc(image->header->width, sizeof(struct pixel *));
    for (int i = 0; i < image->header->width; i++) {
      strom1[i] = calloc(image->header->height, sizeof(struct pixel));
    }

   int new_width = memory->header->width;
   for (int i = 0; i < image->header->height; i++) {
        for (int j = 0; j < image->header->width; j++) {
              strom1[j][new_width - 1] = strom[i][j];
        }
        new_width--;
    }

    memory->data = convert_strom_to_data(strom1, memory->header->height, memory->header->width);

    free_strom(strom, image->header->height);
    free_strom(strom1, image->header->width);
    return memory;
}

 


struct bmp_image* crop(const struct bmp_image* image, const uint32_t start_y, const uint32_t start_x, const uint32_t height, const uint32_t width) {
    if (image == NULL || image->data == NULL || image->header == NULL) {
        return NULL;
    }
    if (start_x < 0 || start_x >= image->header->width || start_y < 0 || start_y >= image->header->height ||
        start_y + height > image->header->height || height <= 0 || width <= 0 || start_x + width > image->header->width) {
        return NULL;
    }
    struct bmp_image* memory = (struct bmp_image*)malloc(sizeof(struct bmp_image));
    if (memory == NULL) {
        return NULL;
    }

    memory->header = (struct bmp_header*)malloc(sizeof(struct bmp_header));
    if (memory->header == NULL) {
        free(memory);
        return NULL;
    }
    memcpy(memory->header, image->header, sizeof(struct bmp_header));

    memory->header->width = width;
    memory->header->height = height;
    memory->header->image_size = (memory->header->width * sizeof(struct pixel)) * memory->header->height;
    memory->header->size = sizeof(struct bmp_header) + memory->header->image_size;


    unsigned int pad = (4 - (memory->header->width * sizeof(struct pixel)) % 4) % 4;
    memory->header->image_size = (memory->header->width * sizeof(struct pixel) + pad) * memory->header->height;
    memory->header->size = sizeof(struct bmp_header) + memory->header->image_size;
    memory->data = (struct pixel*)malloc(memory->header->image_size);
    if (memory->data == NULL) {
        free(memory->header);
        free(memory);
        return NULL;
    }

    int count = 0;
    for (uint32_t i = start_y; i < start_y + height; i++) {
        for (uint32_t j = start_x; j < start_x + width; j++) {
            memory->data[count] = image->data[i * image->header->width + j];
            count++;
        }
    }

    return memory;

}
<<<<<<< HEAD
=======


struct bmp_image* crop(const struct bmp_image* image, const uint32_t start_y, const uint32_t start_x, const uint32_t height, const uint32_t width) {
    if (image == NULL || image->data == NULL || image->header == NULL) {
        return NULL;
    }
    if (start_x < 0 || start_x >= image->header->width || start_y < 0 || start_y >= image->header->height ||
        start_y + height > image->header->height || height <= 0 || width <= 0 || start_x + width > image->header->width) {
        return NULL;
    }
    struct bmp_image* cropped_image = (struct bmp_image*)malloc(sizeof(struct bmp_image));
    if (cropped_image == NULL) {
        return NULL;
    }

    return cropped_image;

}
>>>>>>> 0c5ce3cb7dbedef151c03e44034b4ec20c65c530
struct bmp_image *extract(const struct bmp_image *image, const char *colors_to_keep) {
    if (image == NULL) {
        return NULL;
    }
    if (image->data == NULL) {
        return NULL;
    }
    if (image->header == NULL) {
        return NULL;
    }
    if (colors_to_keep == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < strlen(colors_to_keep); i++) {
        if (colors_to_keep[i] != 'r' && colors_to_keep[i] != 'g' && colors_to_keep[i] != 'b') {
            return NULL; 
        }
    }

    struct bmp_image *extracted_image = (struct bmp_image *)malloc(sizeof(struct bmp_image));
    if (extracted_image == NULL) {
        return NULL;
    }

    extracted_image->header = (struct bmp_header *)malloc(sizeof(struct bmp_header));
    if (extracted_image->header == NULL) {
        free(extracted_image);
        return NULL;
    }

    memcpy(extracted_image->header, image->header, sizeof(struct bmp_header));

    struct pixel **strom = convert_data_to_strom(image);
    if (strom == NULL) {
        free(extracted_image->header);
        free(extracted_image);
        return NULL;
    }
    int r = 0;
    int g = 0;
    int b = 0;
    for (int i = 0; i < strlen(colors_to_keep); i++) {
        if (colors_to_keep[i] == 'r') {
          r = 1;
        }
        if (colors_to_keep[i] == 'g') {
          g = 1;
        }
        if (colors_to_keep[i] == 'b') {
          b = 1;
        }
    }

    for (unsigned int i = 0; i < image->header->height; i++) {
        for (unsigned int j = 0; j < image->header->width; j++) {
            if (r == 0) {
                strom[i][j].red = 0;
            }
            if (g == 0) {
                strom[i][j].green = 0;
            }
            if (b == 0) {
                strom[i][j].blue = 0;
            }
        }
    }

    extracted_image->data = convert_strom_to_data(strom, image->header->height, image->header->width);

    free_strom(strom, image->header->height);

    return extracted_image;
}


