#include "mylib.h"
#include <iostream>

int main (int argc, char *argv[]) {
    using namespace std;
    int c = mylib::add(1, 2);

    cout << "c = " << c << endl;
    return 0;
}
