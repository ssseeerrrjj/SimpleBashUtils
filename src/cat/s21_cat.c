#include <stdio.h>
#include <string.h>

typedef struct flags {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} flags;

int b_flag(char *arg) {
  return (strcmp(arg, "-b") == 0) || (strcmp(arg, "--number-nonblank") == 0);
}
int e_flag(char *arg) { return (strcmp(arg, "-e") == 0); }
int E_flag(char *arg) { return strcmp(arg, "-E") == 0; }
int n_flag(char *arg) {
  return (strcmp(arg, "-n") == 0) || (strcmp(arg, "--number") == 0);
}
int s_flag(char *arg) {
  return (strcmp(arg, "-s") == 0) || (strcmp(arg, "--squeeze-blank)") == 0);
}
int t_flag(char *arg) { return strcmp(arg, "-t") == 0; }
int T_flag(char *arg) { return strcmp(arg, "-T") == 0; }
int v_flag(char *arg) { return (strcmp(arg, "-v") == 0); }

int skip_empty_str(FILE *file) {
  int c = '\n';
  while (c == '\n') {
    c = fgetc(file);
  }
  return c;
}
void print_char(flags flag, int *number_all_str, int *number_not_empty_str,
                int c, int prev_c) {
  int begin_str = (prev_c == EOF) || (prev_c == '\n');
  int empty = ((prev_c == '\n') || (prev_c == EOF)) && c == '\n';
  int need_put = 1;

  if (flag.b && begin_str) {
    if (empty) {
      if (flag.e) {
        printf("      \t$");
      }
      printf("\n");
      need_put = 0;
    } else {
      printf("%6d\t", *number_not_empty_str);
    }
  } else if (flag.n && begin_str) {
    printf("%6d\t", *number_all_str);
  }
  if (c == '\n') {
    (*number_all_str)++;
    (*number_not_empty_str) += !empty;
    if (need_put && flag.e) {
      printf("$\n");
      need_put = 0;
    }
  }
  if (flag.t && c == '\t') {
    printf("^I");
    need_put = 0;
  }
  if (flag.v) {
    if (c < 32 && c != 9 && c != 10) {
      printf("^%c", c + 64);
      need_put = 0;
    } else if (c == 127) {
      printf("^?");
      need_put = 0;
    }
  }
  if (need_put) {
    putchar(c);
  }
}

void cat(FILE *file, flags flag) {
  int c = 0;
  int number_all_str = 1;
  int number_not_empty_str = 1;
  char prev_c = EOF;
  while ((c = fgetc(file)) != EOF) {
    int empty = ((prev_c == '\n') || (prev_c == EOF)) && (c == '\n');
    if (empty && flag.s) {
      c = skip_empty_str(file);
      print_char(flag, &number_all_str, &number_not_empty_str, '\n', '\n');
      if (c != EOF) {
        print_char(flag, &number_all_str, &number_not_empty_str, c, '\n');
      }
      prev_c = c;
      continue;
    }
    print_char(flag, &number_all_str, &number_not_empty_str, c, prev_c);
    prev_c = c;
  }
}

int is_flag(char *arg, flags *flag) {
  int t = 0;
  if (b_flag(arg)) {
    flag->b = 1;
    t = 1;
  }
  if (e_flag(arg)) {
    flag->e = 1;
    flag->v = 1;
    t = 1;
  }
  if (n_flag(arg)) {
    flag->n = 1;
    t = 1;
  }
  if (s_flag(arg)) {
    flag->s = 1;
    t = 1;
  }
  if (t_flag(arg)) {
    flag->t = 1;
    flag->v = 1;
    t = 1;
  }
  if (v_flag(arg)) {
    flag->v = 1;
    t = 1;
  }
  if (E_flag(arg)) {
    flag->e = 1;
    t = 1;
  }
  if (T_flag(arg)) {
    flag->t = 1;
    t = 1;
  }
  return t;
}

int main(int argc, char **argv) {
  flags flag = {0, 0, 0, 0, 0, 0};
  int search_flag = 1;
  for (int i = 1; i < argc; i++) {
    if (!search_flag || !is_flag(argv[i], &flag)) {
      FILE *file = fopen(argv[i], "r");
      if (file) {
        cat(file, flag);
        fclose(file);
      } else {
        fprintf(stderr, "cat: %s: No such file or directory", argv[i]);
      }
    }
  }
}