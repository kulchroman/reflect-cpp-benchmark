#include "generated_types.hpp"
#include "propertiescontainer.h"

// Intentionally *no* reflect-cpp includes here.
// This TU is used to approximate "baseline" compile cost
// for the generated types + PropertiesContainer template expansion.

static MyContainer1 make_container1()
{
    MyContainer2{};
    MyContainer3{};
    MyContainer4{};
    return MyContainer1{};
}


// static MyContainer make_container2()
// {
//     return MyContainer{};
// }