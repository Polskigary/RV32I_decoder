#include "../include/R32I_decoder.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int result = EXIT_FAILURE;
  FILE *file = NULL;
  FILE *decode = NULL;
  int c = 0;             // char for reading file
  int i = 0;             // index
  int tab[NUM_OF_BYTES]; // table with 32 bits, 4 bytes

  if (argc != 3) {
    fprintf(stderr, "Wrong number of arguments\n");
    fprintf(stderr, "Proper: ./program input.bin output.txt\n");
    return EXIT_FAILURE;
  }

  file = fopen(argv[1], "rb");
  if (file == NULL) {
    perror("fopen failed 1");
    goto cleanup;
  }

  decode = fopen(argv[2], "w");
  if (decode == NULL) {
    perror("fopen failed 2");
    goto cleanup;
  }

  while ((c = fgetc(file)) != EOF) {
    tab[i] = c;
    i++;
    if (i == NUM_OF_BYTES) {
      i = 0;
      decoded_instr instr = dc_instr(tab);

      char *hex = bin_to_hex(tab);
      if (hex == NULL) {
        fprintf(stderr, "malloc failed\n");
        goto cleanup;
      }
      fprintf(decode, "%s %s\n", hex, instr_to_str(instr));
      free(hex);
    }
  }

  if (ferror(file) != 0) {
    perror("read failed");
    goto cleanup;
  }

  if (i != 0) {
    fprintf(stderr, "Unaligned bytes: %d\n", i);
    goto cleanup;
  }

  result = EXIT_SUCCESS;

cleanup:
  if (file != NULL) {
    fclose(file);
  }
  if (decode != NULL) {
    if (fclose(decode) == EOF) {
      perror("fclose failed");
      result = EXIT_FAILURE;
    }
  }

  return result;
}
