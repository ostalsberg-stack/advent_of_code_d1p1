#include "hash.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // printf("Hello\n");

  FILE *fp = fopen("input.txt", "r");
  if (fp == NULL) {
    printf("Error");
    return 1;
  }

  int count = 0;
  int num;
  while (fscanf(fp, "%d", &num) == 1) {
    count++;
  }
  fclose(fp);
  printf("%d\n", count);

  typedef struct {
    uint8_t count;
    uint32_t hash;
    int number;
  } table_t;

  table_t **arr = calloc(count, sizeof(*arr));

  FILE *fp2 = fopen("input.txt", "r");
  if (fp2 == NULL) {
    printf("Error");
    return 1;
  }


  while (fscanf(fp2, "%d", &num) == 1) {
    size_t key = hash_int(num) % count;
    if (arr[key] == NULL) {
      table_t *t = malloc(sizeof(*t));
      t->count = 1;
      t->hash = key;
      t->number = num;
      arr[key] = t;
    }
    else if (arr[key]->number == num) {
      arr[key]->count++;
    }
    else if(arr[key]->number != num) {
      for (int i = num + 1; i < count; i++) {
        size_t new_key = hash_int(i) % count;
        if (arr[new_key] == NULL) {
          table_t *t = malloc(sizeof(*t));
          t->count = 1;
          t->hash = new_key;
          t->number = num;
          arr[new_key] = t;
          break;
        }
        else if (arr[new_key]->number == num) {
          arr[new_key]->count++;
          break;
        }
      }
    }
  }

  fclose(fp2);



  typedef struct {
    int maxcount;
    int num;
  } max;

  max num_1 = {.maxcount = 0, .num = 0};

  max num_2 = {.maxcount = 0, .num = 0};

  max num_3 = {.maxcount = 0, .num = 0};

  for (int i = 0; i < count; i++) {
    if (arr[i] != NULL) {
      if (arr[i]->count >= num_1.maxcount) {
        num_3.maxcount = num_2.maxcount;
        num_3.num = num_2.num;

        num_2.maxcount = num_1.maxcount;
        num_2.num = num_1.num;

        num_1.maxcount = arr[i]->count;
        num_1.num = arr[i]->number;

      } else if (arr[i]->count < num_1.maxcount &&
                 arr[i]->count > num_2.maxcount) {
        num_3.maxcount = num_2.maxcount;
        num_3.num = num_2.num;

        num_2.maxcount = arr[i]->count;
        num_2.num = arr[i]->number;
      } else if (arr[i]->count < num_2.maxcount &&
                 arr[i]->count > num_3.maxcount) {
        num_3.maxcount = arr[i]->count;
        num_3.num = arr[i]->number;
      } else {
        continue;
      }
    }
  }
  printf("%d\n", num_1.maxcount);
  printf("%d\n", num_1.num);
  printf("%d\n", num_2.maxcount);
  printf("%d\n", num_2.num);
  printf("%d\n", num_3.maxcount);
  printf("%d\n", num_3.num);

  for (int i = 0; i < count; i++) {
    free(arr[i]);
  }

  free(arr);

  int mynum = num_1.num * num_2.num * num_3.num;
  printf("%d\n", mynum);
  return 0;
}
