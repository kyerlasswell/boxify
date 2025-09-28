/*
 * Boxify
 * Draw a box around an input string with unicode box-drawing characters.
 *
 */
#include <stdio.h>
#include <string.h>

#define BOX_H "─"
#define BOX_V "│"
#define BOX_DR "┌"
#define BOX_DL "┐"
#define BOX_UR "└"
#define BOX_UL "┘"

void boxify(const char *input_string, const int l_pad_length,
            const int r_pad_length) {
  // Initializing wth nothing means the arrays contain whatever garbage is in
  // its designated memory locations. strcat() works on null-terminated strings
  // (\0), which it will find at random and happily append to the garbage.
  char l_padding[l_pad_length];
  char r_padding[r_pad_length];

  // so, explicitly set the first char to be \0
  // The alternative would be to strcpy on the first iteration then strcat
  // or don't use strcat at all.
  l_padding[0] = '\0';
  r_padding[0] = '\0';

  const char *PAD_CHAR = " ";
  for (int i = 0; i < l_pad_length; i++) {
    strcat(l_padding, PAD_CHAR);
  }

  for (int i = 0; i < r_pad_length; i++) {
    strcat(r_padding, PAD_CHAR);
  }

  // Top line
  printf("%s", BOX_DR);

  int string_length = strlen(input_string);
  for (int i = 0; i < (string_length + l_pad_length + r_pad_length); i++) {
    printf("%s", BOX_H);
  }
  printf("%s\n", BOX_DL);

  // Content
  printf("%s%s%s%s%s\n", BOX_V, l_padding, input_string, r_padding, BOX_V);

  // Bottom line
  printf("%s", BOX_UR);
  for (int i = 0; i < (strlen(input_string) + l_pad_length + r_pad_length);
       i++) {
    printf("%s", BOX_H);
  }
  printf("%s\n", BOX_UL);
}

int main() {
  const int SCREEN_WIDTH = 80;
  const int PAD_LEFT = 2;
  const int PAD_RIGHT = PAD_LEFT;
  const int CONTENT_WIDTH = SCREEN_WIDTH - (PAD_LEFT + PAD_RIGHT);

  // char *string_in = "hello";
  char string_in[CONTENT_WIDTH + 1]; // + 1 accounts for \0

  printf("Input string:\n");
  if (fgets(string_in, CONTENT_WIDTH + 1, stdin)) { // +1 for \0
    string_in[strcspn(string_in, "\n")] = 0;
  }
  boxify(string_in, PAD_LEFT, PAD_RIGHT);
}
