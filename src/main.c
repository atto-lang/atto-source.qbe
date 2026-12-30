#include <stdio.h>
#include <string.h>

#if defined(ATTO_SESSION_V1) && defined(__linux__) && defined(__x86_64__) && !defined(ATTO_TENANT_ONLY)
#define HOST_SESSION
extern int atto_check_session_v1(int, const char *const *, char *, size_t);
#endif

int main(int argc, char **argv) {
#ifdef HOST_SESSION
  if (argc > 1 && strcmp(argv[1], "--native-session-v1") == 0) {
    char plan[196];
    const char *args[7];
    if (argc != 7) return 1;
    for (int i = 0; i < 7; ++i) args[i] = argv[i];
    if (atto_check_session_v1(argc, args, plan, sizeof plan)) {
      fprintf(stderr, "ATTO-E-BACKEND-SESSION: rejected native session\n");
      return 1;
    }
    int n = printf(
      "data $pkg = { b \"archive_store\", b 0 }\n"
      "data $sym = { b \"session_blocking\", b 0 }\n"
      "data $hash = { b \"%s\", b 0 }\n"
      "data $plan = { b \"%s\", b 0 }\n"
      "export function w $main(w %%argc, l %%argv) {\n"
      "@start\n"
      "    %%rc =w call $atto_native_launch_session(w %%argc, l %%argv, l $pkg, l $sym, l $hash, l $plan)\n"
      "    ret %%rc\n}\n", argv[5], plan);
    return n < 0 || fflush(stdout) != 0;
  }
#endif
  if (argc == 2 && strcmp(argv[1], "--version") == 0) {
    printf("attoc-qbe %s\n", ATTO_VERSION);
    return 0;
  }
  fprintf(stderr, "ATTO-E-CAPABILITY-UNSUPPORTED: attoc-qbe does not support this request\n");
  return 2;
}
