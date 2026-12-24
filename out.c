#include <stdio.h>
#include <stddef.h>
typedef struct {char *start; size_t len; } str_t;
int main(void) {
    int i = 0;
    int sum = 0;
    while ((i < 5)) {
        sum = (sum + i);
        i = (i + 1);
    }
    printf("%d\n", sum);
    float half = sum;
    half = (half / 4);
    printf("%g\n", half);
    int big = (sum > 5);
    if (big) {
        str_t msg = {.start="BIG", .len=3};
        str_t foo = msg;
        printf("%s\n", foo);
    } else {
        printf("%s\n", {.start[5]="small", .len=5});
    }
    return 0;
}
