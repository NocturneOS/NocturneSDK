#include <stdio.h>

FILE __stdin = { .__fd = 0, .__mode = 0, .__last_read_end = false,
                 .__error = false, .__ungetc = -1 };
FILE __stdout = { .__fd = 1, .__mode = 0, .__last_read_end = false,
                  .__error = false, .__ungetc = -1 };
FILE __stderr = { .__fd = 2, .__mode = 0, .__last_read_end = false,
                  .__error = false, .__ungetc = -1 };

FILE* stdin = &__stdin;
FILE* stdout = &__stdout;
FILE* stderr = &__stderr;