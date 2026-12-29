#include <string.h>

// We don't have locale support, so no LC_COLLATE, so just strcmp
int strcoll(const char *s1, const char *s2) { return strcmp(s1, s2); }
