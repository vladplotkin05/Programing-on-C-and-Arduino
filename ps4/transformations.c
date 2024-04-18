#include<stdlib.h>
#include "bmp.h"
#include "transformations.h"

struct bmp_image *flip_horizontally(const struct bmp_image *image) {
  if (image == NULL) {
    return NULL;
  }
  if (image->data == NULL || image->header == NULL) {
    return NULL;
  }

  struct bmp_image *flip = (struct bmp_image*)malloc(sizeof(struct bmp_image));
  if (flip == NULL) {
    return NULL;
  }

  flip->header = (struct bmp_image)malloc(sizeof(struct bmp_header));
  copy_header(flip->header, image->header);

  struct pixel **strom = convert_data_to_grid(image);
  if (strom == NULL) {
    free(flip);
    return NULL;
  }

  for (int i = 0; i < image->header->height; i++) {
    for (int j = 0; j < image->header->width / 2; j++) {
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
  if (image == NULL) {
    return NULL;
  }
  if (image->data == NULL || image->header == NULL) {
    return NULL;
  }

  struct bmp_image *flip = (struct bmp_image*)malloc(sizeof(struct bmp_image));
  if (flip == NULL) {
    return NULL;
  }

  flip->header = (struct bmp_image*)malloc(sizeof(struct bmp_header));
  copy_header(flip->header, image->header);

  struct pixel **strom = convert_data_to_strom(image);
  if (strom == NULL) {
    free(flip);
    return NULL;
  }

  for (int i = 0; i < image->header->height / 2; i++) {
    for (int j = 0; j < image->header->width; j++) {
      struct pixel temp = strom[image->header->height - 1 - i][j];
      strom[image->header->height - 1 - i][j] = strom[i][j];
      strom[i][j] = temp;
    }
  }

  flip->data = convert_strom_to_data(strom, image->header->height, image->header->width);

  free_strom(strom, image->header->height);

  return flipped_image;
}
struct bmp_image* rotate_right(const struct bmp_image* image);
struct bmp_image* rotate_left(const struct bmp_image* image);
struct bmp_image* scale(const struct bmp_image* image, float factor);
struct bmp_image* crop(const struct bmp_image* image, const uint32_t start_y, const uint32_t start_x, const uint32_t height, const uint32_t width);
struct bmp_image* extract(const struct bmp_image* image, const char* colors_to_keep);


