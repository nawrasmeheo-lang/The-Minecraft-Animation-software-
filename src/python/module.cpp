#include <pybind11/pybind11.h>

namespace py = pybind11;

PYBIND11_MODULE(mca_python, module) {
    module.doc() = "Optional scripting bridge for Minecraft Animation Studio";
    module.def("version", [] { return "0.1.0"; });
}
