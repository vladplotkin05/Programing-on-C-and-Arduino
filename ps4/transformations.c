#include <stdlib.h>
#include <string.h>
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

    for (uint32_t i = 0; i < image->header->height; i++) {
        for (uint32_t j = 0; j < image->header->width / 2; j++) {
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

    for (uint32_t i = 0; i < image->header->height / 2; i++) {
        for (uint32_t j = 0; j < image->header->width; j++) {
            struct pixel temp = strom[image->header->height - 1 - i][j];
            strom[image->header->height - 1 - i][j] = strom[i][j];
            strom[i][j] = temp;
        }
    }

    flip->data = convert_strom_to_data(strom, image->header->height, image->header->width);

    free_strom(strom, image->header->height);

    return flip;
}
// struct bmp_image* rotate_right(const struct bmp_image* image);
// struct bmp_image* rotate_left(const struct bmp_image* image);
// struct bmp_image* scale(const struct bmp_image* image, float factor);
// struct bmp_image* crop(const struct bmp_image* image, const uint32_t start_y, const uint32_t start_x, const uint32_t height, const uint32_t width);
// struct bmp_image* extract(const struct bmp_image* image, const char* colors_to_keep);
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


