#include "generated_types.hpp"
#include "reflectors.h"

#include "rfl/json/write.hpp"

static std::string serialize_once0()
{
    MyContainer1 c1;
    // MyContainer2 c2;
    // MyContainer3 c3;
    // MyContainer4 c4;

    rfl::json::write<rfl::NoFieldNames>(c1);
    // rfl::json::write<rfl::NoFieldNames>(c3);
    // rfl::json::write<rfl::NoFieldNames>(c2);
    // rfl::json::write<rfl::NoFieldNames>(c4);
    // return rfl::json::write<rfl::NoFieldNames>(c1);
}
