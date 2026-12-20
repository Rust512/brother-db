#include <format>
#include <iostream>

int main(int argc, char *argv[]) {
    std::cout << std::format("{}", argc) << '\n';
    return 0;
}
