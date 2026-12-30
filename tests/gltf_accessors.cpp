#include "../common/gltf_accessors.hpp"
#include <json/json.h>
#include <iostream>

using nlohmann::json;

int main()
{
    using namespace tutorial::gltf;
    const json document = {{"bufferViews", json::array({
        {{"byteLength", 25}, {"buffer", 0}, {"byteStride", 12}}
    })}};
    const json accessor = {{"bufferView", 0}, {"byteOffset", 1},
                           {"count", 2}, {"type", "VEC2"}, {"componentType", 5126}};
    std::vector<unsigned char> data(25);
    const unsigned char encoded[] = {0, 0, 128, 63, 0, 0, 0, 192};
    std::copy(encoded, encoded + 8, data.begin() + 1);
    std::copy(encoded, encoded + 8, data.begin() + 13);
    if (attributes(document, accessor, data) != std::vector<float>{1, -2, 1, -2})
        return 1;

    const json index_document = {{"bufferViews", json::array({
        {{"byteOffset", 1}, {"byteLength", 4}}
    })}};
    const json index_accessor = {{"bufferView", 0}, {"count", 2},
                                 {"type", "SCALAR"}, {"componentType", 5123}};
    if (indices(index_document, index_accessor, {0, 2, 0, 0, 1}) !=
        std::vector<unsigned int>{2, 256})
        return 2;

    auto normalized = index_accessor;
    normalized["componentType"] = 5120;
    normalized["normalized"] = true;
    if (attributes(index_document, normalized, {0, 128, 127, 0, 0}) !=
        std::vector<float>{-1, 1})
        return 3;

    auto invalid = accessor;
    invalid["count"] = 3;
    try { attributes(document, invalid, data); }
    catch (const std::out_of_range&) { return 0; }
    std::cerr << "Invalid accessor was accepted\n";
    return 4;
}
