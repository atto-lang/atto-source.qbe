/* attoc-qbe: fail-closed scaffold. Prints its version; refuses every compilation request. */
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
  if (argc == 2 && strcmp(argv[1], "--version") == 0) {
    printf("attoc-qbe %s\n", ATTO_VERSION);
    return 0;
  }
  fprintf(stderr, "ATTO-E-CAPABILITY-UNSUPPORTED: attoc-qbe is a scaffold; no Atto frontend or backend is implemented yet\n");
  return 2;
}
