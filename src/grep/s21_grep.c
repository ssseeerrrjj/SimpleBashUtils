#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct flags {
  int e, i, v, c, l, n;
} flags;

int is_e(char *arg) { return (strcmp(arg, "-e") == 0); }
int is_i(char *arg) { return (strcmp(arg, "-i") == 0); }
int is_v(char *arg) { return (strcmp(arg, "-v") == 0); }
int is_c(char *arg) { return (strcmp(arg, "-c") == 0); }
int is_l(char *arg) { return (strcmp(arg, "-l") == 0); }
int is_n(char *arg) { return (strcmp(arg, "-n") == 0); }

int is_flag(char *arg, flags *flag) {
  int is = 0;
  if (is_e(arg)) {
    flag->e = is = 1;
  } else if (is_i(arg)) {
    flag->i = is = 1;
  } else if (is_v(arg)) {
    flag->v = is = 1;
  } else if (is_c(arg)) {
    flag->c = is = 1;
  } else if (is_l(arg)) {
    flag->l = is = 1;
  } else if (is_n(arg)) {
    flag->n = is = 1;
  }
  return is;
}

int have_e_flag(int argc, char **argv) {
  int c = 0;
  for (int i = 0; i < argc && !c; i++) {
    c = is_e(argv[i]);
  }
  return c;
}

int parse_flags(int argc, char **argv, flags *flag, int *temp, int *file_name,
                int *count_temp, int *count_files) {
  (*count_temp) = 0;
  (*count_files) = 0;
  int have_e = have_e_flag(argc, argv);
  int wait_temp = 0;
  for (int i = 1; i < argc; i++) {
    if (is_flag(argv[i], flag)) {
      if (is_e(argv[i])) {
        wait_temp = 1;
      }
    } else {
      if (((!(*count_temp)) && (!have_e)) || wait_temp) {
        temp[*count_temp] = i;
        wait_temp = 0;
        (*count_temp)++;
      } else {
        file_name[*count_files] = i;
        (*count_files)++;
      }
    }
  }
  return (*count_temp) && (*count_files) && (!wait_temp);
}

int check_files(FILE **files, int count_files) {
  int status = 1;
  for (int i = 0; status && i < count_files; i++) {
    if (files[i] == NULL) {
      status = 0;
    }
  }
  return status;
}

void check_end_of_str(char *str) {
  int i = 0;
  while (str[i] != '\0') {
    i++;
  }
  if (i >= 1) {
    if (str[i - 1] != '\n') {
      printf("\n");
    }
  }
}

void grep(char **argv, FILE *file, flags *flag, regex_t *reg, int file_name,
          int count_files, int count_temp) {
  char *buffer = NULL;
  size_t len = 0;
  int row = 0;
  int count = 0;
  while (getline(&buffer, &len, file) != -1) {
    row++;
    int success = 0;
    for (int j = 0; j < count_temp; j++) {
      if (regexec(reg + j, buffer, 0, NULL, 0) == 0) {
        success = 1;
      }
    }
    if (success != flag->v) {
      count += 1;
      if (!flag->c && !flag->l) {
        if (count_files > 1) {
          printf("%s:", argv[file_name]);
        }
        if (flag->n) {
          printf("%d:", row);
        }
        printf("%s", buffer);
        check_end_of_str(buffer);
      }
    }
  }
  if (flag->c) {
    if (count_files > 1) {
      printf("%s:", argv[file_name]);
    }
    printf("%d\n", flag->l && count > 0 ? 1 : count);
  }
  if (flag->l && count > 0) {
    printf("%s\n", argv[file_name]);
  }
  free(buffer);
  buffer = NULL;
}

int main(int argc, char **argv) {
  if (argc <= 2) {
    fprintf(stderr, "ERROR");
    return 0;
  }
  flags flag = {0, 0, 0, 0, 0, 0};
  int *temp = malloc(sizeof(int) * argc);
  int *file_name = malloc(sizeof(int) * argc);
  int count_temp, count_files;
  if (parse_flags(argc, argv, &flag, temp, file_name, &count_temp,
                  &count_files)) {
    regex_t *reg = malloc(sizeof(regex_t) * count_temp);
    for (int i = 0; i < count_temp; i++) {
      regcomp(reg + i, argv[temp[i]], flag.i ? REG_ICASE : 0);
    }
    for (int i = 0; i < count_files; i++) {
      FILE *file = fopen(argv[file_name[i]], "r");
      if (file) {
        grep(argv, file, &flag, reg, file_name[i], count_files, count_temp);
      } else {
        fprintf(stderr, "grep: %s: No such file or directory",
                argv[file_name[i]]);
      }
      fclose(file);
    }

    for (int i = 0; i < count_temp; i++) {
      regfree(reg + i);
    }
    free(reg);
    reg = NULL;
  } else {
    fprintf(stderr, "ERROR");
  }

  free(file_name);
  free(temp);
  file_name = NULL;
  temp = NULL;
  return 1;
}
