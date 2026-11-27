#include <cstring>
#include <cstdio>
void demo(const char* input) {
    char name[16];
    strcpy(name, input); // intentionally unsafe example for scanner testing
    char msg[40];
    sprintf(msg, "Hi %s", name); // intentionally unsafe example
}
int main() { demo("student"); return 0; }
