#include "vec.hpp"

int main() {
    Vec3 vec(1, 1, 1);
    vec.print();

    (3 * vec).print();
    ((vec + vec) * vec).print();
    vec.normalized().print();
    cross(vec, vec).print();

    return 0;
}
