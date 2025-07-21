#include "vec.hpp"
#include "camera.hpp"

int main() {
    Camera camera(640, 480);
    camera.print();

    camera.screen2world(*new Vec3()).print();

    return 0;
}
