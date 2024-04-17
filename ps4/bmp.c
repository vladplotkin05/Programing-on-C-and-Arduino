#include<stdio.h>
#include<stdlib.h>
#include "bmp.h"

struct bmp_header *read_bmp_header(FILE *stream) {
  if (stream != NULL) {
    fseek(stream, 0, SEEK_SET);
    struct bmp_header *result = (struct bmp_header*)malloc( sizeof(struct bmp_header));
    if (result == NULL) {
      return NULL;
    }

    fread(result, sizeof(struct bmp_header), 1, stream);

    if (result->type != 19778) {
      free(result);
      return NULL;
    }

    return result;
  } else
    return NULL;
}
struct pixel *read_data(FILE *stream, const struct bmp_header *header) {
  if (header == NULL || stream == NULL) {
    return NULL;
  }
  unsigned int padd = (4 - (header->width * sizeof(struct pixel)) % 4) % 4;
  int width = header->width;
  int height = header->height;
  struct pixel *arr = (struct pixel*)malloc(width * height* sizeof(struct pixel));
  if (arr == NULL) {
    return NULL;
  }

  fseek(stream, header->offset, SEEK_SET);
  for (unsigned int i = 0; i < height; i++) {
    fread(&arr[width * i], sizeof(struct pixel), width, stream);
    fseek(stream, padd, SEEK_CUR);
  }

  return arr;
}
struct bmp_image *read_bmp(FILE *stream) {
  if (stream == NULL) {
    printf("Error: This is not a BMP file.\n");
    return NULL;
  }
}
struct bmp_image *result = (struct bmp_image)malloc(sizeof(struct bmp_image)) {
  if (result == NULL) {
    printf("Error: This is not a BMP file.\n");
    return NULL;
  }

  result->header = read_bmp_header(stream);
  if (result->header == NULL) {
    printf("Error: This is not a BMP file.\n");
    free_bmp_image(result);
    return NULL;
  }

  result->data = read_data(stream, result->header);
  if (result->data == NULL) {
    printf("Error: This is not a BMP file.\n");
    free_bmp_image(result);
    return NULL;
  }
  return result; 
}
bool write_bmp(FILE* stream, const struct bmp_image* image) {
    if(stream == NULL) {
        return false;
    }
    return true;

}
struct bmp_header *read_bmp_header(FILE *stream) {
  if (stream != NULL) {
    fseek(stream, 0, SEEK_SET);
    struct bmp_header *result = (struct bmp_header*)malloc( sizeof(struct bmp_header));
    if (result == NULL) {
      return NULL;
    }

    fread(result, sizeof(struct bmp_header), 1, stream);

    if (result->type != 19778) {
      free(result);
      return NULL;
    }

    return result;
  } else
    return NULL;
}
struct pixel *read_data(FILE *stream, const struct bmp_header *header) {
  if (header == NULL || stream == NULL) {
    return NULL;
  }
  unsigned int padding = (4 - (header->width * sizeof(struct pixel)) % 4) % 4;
  int width = header->width;
  int height = header->height;
  struct pixel *arr = (struct pixel*)malloc(width * height* sizeof(struct pixel));
  if (arr == NULL) {
    return NULL;
  }

  fseek(stream, header->offset, SEEK_SET);
  for (unsigned int i = 0; i < height; i++) {
    fread(&arr[width * i], sizeof(struct pixel), width, stream);
    fseek(stream, padding, SEEK_CUR);
  }

  return arr;
}
void free_bmp_image(struct bmp_image* image) {
    if(image == NULL) {
        return;
    }
    else {
        if(image->header != NULL) {
            free(image->header);
        }
        if(image->data != NULL) {
            free(image->data);
        }
        free(image);
    }
}