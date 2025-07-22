#include "vec.hpp"
#include "camera.hpp"

int main() {
    Camera camera(640, 480);
    camera.print();

    Vec3 t = Vec3(10, 30);
    t.print();
    camera.world2screen(camera.screen2world(t)).print();

    return 0;
}
