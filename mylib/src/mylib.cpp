#include "utils.h"

// Just wrap the add in the dependency namespace "utils"
namespace mylib {

int add(int a, int b)
{
    int c = utils::add(1, 2);
    return c;
}

}

