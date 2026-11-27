// Scanner practice sample. Do not compile or execute this intentionally unsafe code.
#include <iostream>
#include <cstring>

int main() {
    char buffer[10];

    gets(buffer);                  // HIGH: unbounded input
    strcpy(buffer, "Hello World"); // HIGH: destination may be too small

    std::cout << buffer << '\n';
    return 0;
}
