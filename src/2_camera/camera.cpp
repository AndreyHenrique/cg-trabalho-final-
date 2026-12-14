#include "2_camera/camera.h"

namespace cg {

void Camera::base(Vec3& i, Vec3& j, Vec3& k) const {
    k = normalizar(eye - at);
    Vec3 vup = up - eye;
    i = produtoVetorial(vup, k);
    if (norma(i) < 1e-9)                       // vup paralelo à visada: escolhe outro
        i = produtoVetorial(Vec3(0, 0, 1), k);
    i = normalizar(i);
    j = produtoVetorial(k, i);
}

} // namespace cg
