#include <stdio.h>
void glFrustum(double, double, double, double, double, double);
int main(void) {
    glFrustum(-1, 1, -1, 1, 1, 10);
    printf("called glFrustum\n");
    return 0;
}
