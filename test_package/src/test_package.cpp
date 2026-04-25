#include <ne/II2c.h>

template <typename T>
void ignore(const T&) {}   // suppresses "unused variable" warning

int main() {
    ne::II2c* p = nullptr;
    ignore(p);

    return 0;
}